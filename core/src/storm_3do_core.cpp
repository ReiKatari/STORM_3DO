#include "storm_internal.hpp"
#include "storm_multiplayer.hpp"
#include "storm_netplay_transport.hpp"
#include "libretro.h"

#include <algorithm>
#include <array>
#include <chrono>
#include <cmath>
#include <cstdarg>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#if defined(ANDROID)
#include <android/log.h>
#endif
#if defined(__ARM_NEON) || defined(__aarch64__)
#include <arm_neon.h>
#elif defined(__SSE2__) || defined(_M_X64) || defined(__x86_64__)
#include <emmintrin.h>
#endif
#include <fstream>
#include <mutex>
#include <string>
#include <vector>

namespace fs = std::filesystem;

struct Storm3doContext {
    mutable std::recursive_mutex mutex;
    Storm3doConfig config{};
    Storm3doAudioConfig audio_config{};
    Storm3doRomInfo rom_info{};
    storm::AudioDsp audio_dsp;
    storm::VideoPostProcessor video_pp;
    storm::RewindRingBuffer rewind;
    storm::MemSearchSession mem_search;
    storm::MultiplayerManager multiplayer;
    storm::StormNetplayTransport netplay;
    storm::StormRaState* ra_state = nullptr;

    bool opera_inited = false;
    bool rom_loaded = false;
    bool sram_dirty = false;
    bool hardcore_mode = false;
    bool compiler_enabled = true;
    int compiler_mode = STORM_COMPILER_AUTO;
    int opt_profile = STORM_OPT_BALANCED;
    int upscale_scale = 1;
    int upscale_mode = STORM_UPSCALE_NONE;
    int cpu_overclock_pct = 100;
    int frame_skip = 0;
    float fast_forward_mult = 1.0f;
    float rewind_accum = 0.0f;
    uint32_t pad_masks[2] = {0, 0};
    unsigned cheat_next_index = 0;

    std::vector<std::string> disc_paths;
    int disc_index = 0;
    bool lightgun_enabled = false;
    float lightgun_x = 0.5f;
    float lightgun_y = 0.5f;
    int lightgun_trigger = 0;
    int lightgun_offscreen = 1;

    std::string loaded_path;
    std::string rom_dir;
    std::string system_dir;
    std::string save_dir;
    std::string active_bios_name;
    std::vector<uint8_t> temp_rom_buf;
    std::vector<uint32_t> frame_rgba;
    std::vector<uint32_t> upscale_scratch;
    std::vector<uint8_t> rewind_scratch;
    int frame_w = 320;
    int frame_h = 240;
    float target_fps = 60.0f;
    double source_sample_rate = 44100.0;
    int pixel_format = RETRO_PIXEL_FORMAT_XRGB8888;
    std::string last_error;
    std::string loaded_ra_hash;

    double avg_frame_time_us = 0.0;
    uint64_t zero_copy_frames = 0;
    uint64_t simd_frames = 0;
    uint64_t simd_rewind_blocks = 0;
};

namespace {

std::mutex g_opera_host_mutex;
Storm3doContext* g_active_ctx = nullptr;

std::string to_lower_copy(const std::string& s) {
    std::string out = s;
    for (char& ch : out) {
        if (ch >= 'A' && ch <= 'Z') ch = static_cast<char>(ch - 'A' + 'a');
    }
    return out;
}

bool is_m2_or_proto_path(const std::string& path) {
    const std::string low = to_lower_copy(path);
    return low.find("panasonic m2") != std::string::npos ||
           low.find("konami m2") != std::string::npos ||
           low.find("atari 3do proto") != std::string::npos ||
           low.find(".m2") != std::string::npos;
}

bool is_supported_3do_ext(const char* path) {
    if (!path || path[0] == '\0') return false;
    const std::string ext = to_lower_copy(fs::path(path).extension().string());
    return ext == ".cue" || ext == ".bin" || ext == ".iso" || ext == ".chd" ||
           ext == ".ccd" || ext == ".img" || ext == ".mds" || ext == ".mdf" ||
           ext == ".nrg" || ext == ".m3u" || ext == ".m2";
}

uint32_t crc32_update(uint32_t crc, const uint8_t* data, size_t len) {
    for (size_t i = 0; i < len; ++i) {
        crc ^= data[i];
        for (int b = 0; b < 8; ++b) {
            crc = (crc & 1u) ? ((crc >> 1) ^ 0xEDB88320u) : (crc >> 1);
        }
    }
    return crc;
}

uint32_t compute_fast_crc32_buffer(const uint8_t* data, size_t size, const char* path) {
    uint32_t crc = 0xFFFFFFFFu;
    if (data && size > 0) {
        const size_t head = std::min<size_t>(size, 65536u);
        crc = crc32_update(crc, data, head);
        if (size > head) {
            const size_t tail = std::min<size_t>(size - head, 65536u);
            crc = crc32_update(crc, data + (size - tail), tail);
        }
    }
    if (path && path[0] != '\0') {
        std::string name = fs::path(path).filename().string();
        crc = crc32_update(crc, reinterpret_cast<const uint8_t*>(name.data()), name.size());
    }
    uint32_t sz = static_cast<uint32_t>(size);
    crc = crc32_update(crc, reinterpret_cast<const uint8_t*>(&sz), sizeof(sz));
    const uint32_t out = ~crc;
    return out != 0u ? out : 0x3D000001u;
}

uint32_t compute_fast_crc32_file(const char* path, uint32_t size) {
    uint32_t crc = 0xFFFFFFFFu;
    std::ifstream ifs(path, std::ios::binary);
    if (ifs) {
        std::vector<uint8_t> buf(65536u);
        ifs.read(reinterpret_cast<char*>(buf.data()), static_cast<std::streamsize>(buf.size()));
        const auto got = static_cast<size_t>(ifs.gcount());
        if (got > 0) crc = crc32_update(crc, buf.data(), got);
        if (size > 65536u) {
            ifs.clear();
            ifs.seekg(static_cast<std::streamoff>(size - 65536u), std::ios::beg);
            ifs.read(reinterpret_cast<char*>(buf.data()), static_cast<std::streamsize>(buf.size()));
            const auto tgot = static_cast<size_t>(ifs.gcount());
            if (tgot > 0) crc = crc32_update(crc, buf.data(), tgot);
        }
    }
    std::string name = fs::path(path).filename().string();
    crc = crc32_update(crc, reinterpret_cast<const uint8_t*>(name.data()), name.size());
    crc = crc32_update(crc, reinterpret_cast<const uint8_t*>(&size), sizeof(size));
    const uint32_t out = ~crc;
    return out != 0u ? out : 0x3D000001u;
}

void opera_log_cb(enum retro_log_level level, const char* fmt, ...) {
#if defined(ANDROID)
    if (!fmt) return;
    char buf[512];
    va_list ap;
    va_start(ap, fmt);
    std::vsnprintf(buf, sizeof(buf), fmt, ap);
    va_end(ap);
    const int prio = (level == RETRO_LOG_ERROR) ? ANDROID_LOG_ERROR
        : (level == RETRO_LOG_WARN) ? ANDROID_LOG_WARN
        : ANDROID_LOG_INFO;
    __android_log_print(prio, "Storm3doOpera", "%s", buf);
#else
    (void)level;
    (void)fmt;
#endif
}

bool opera_env_cb(unsigned cmd, void* data) {
    Storm3doContext* ctx = g_active_ctx;
    switch (cmd) {
        case RETRO_ENVIRONMENT_SET_PIXEL_FORMAT: {
            if (!data) return false;
            const auto fmt = *static_cast<const enum retro_pixel_format*>(data);
            if (fmt == RETRO_PIXEL_FORMAT_XRGB8888 ||
                fmt == RETRO_PIXEL_FORMAT_RGB565 ||
                fmt == RETRO_PIXEL_FORMAT_0RGB1555) {
                if (ctx) ctx->pixel_format = static_cast<int>(fmt);
                return true;
            }
            return false;
        }
        case RETRO_ENVIRONMENT_GET_SYSTEM_DIRECTORY: {
            if (!data) return false;
            static thread_local std::string sys_cache;
            sys_cache = ctx ? ctx->system_dir : ".";
            *static_cast<const char**>(data) = sys_cache.c_str();
            return true;
        }
        case RETRO_ENVIRONMENT_GET_SAVE_DIRECTORY: {
            if (!data) return false;
            static thread_local std::string sav_cache;
            sav_cache = ctx ? ctx->save_dir : ".";
            *static_cast<const char**>(data) = sav_cache.c_str();
            return true;
        }
        case RETRO_ENVIRONMENT_GET_LOG_INTERFACE: {
            if (!data) return false;
            static_cast<struct retro_log_callback*>(data)->log = opera_log_cb;
            return true;
        }
        case RETRO_ENVIRONMENT_GET_VARIABLE: {
            if (!data) return false;
            auto* var = static_cast<struct retro_variable*>(data);
            if (!var->key) return false;
            if (std::strcmp(var->key, "opera_bios") == 0) {
                static thread_local std::string bios_cache;
                bios_cache = (ctx && !ctx->active_bios_name.empty()) ? ctx->active_bios_name : "opera-boot-internal";
                var->value = bios_cache.c_str();
                return true;
            }
            if (std::strcmp(var->key, "opera_region") == 0) {
                var->value = "ntsc";
                return true;
            }
            if (std::strcmp(var->key, "opera_high_resolution") == 0) {
                var->value = "disabled";
                return true;
            }
            if (std::strcmp(var->key, "opera_dsp_threaded") == 0) {
                var->value = "enabled";
                return true;
            }
            if (std::strcmp(var->key, "opera_swi_hle") == 0) {
                var->value = "disabled";
                return true;
            }
            if (std::strcmp(var->key, "opera_active_devices") == 0) {
                var->value = "2";
                return true;
            }
            return false;
        }
        case RETRO_ENVIRONMENT_GET_VARIABLE_UPDATE: {
            if (data) *static_cast<bool*>(data) = false;
            return true;
        }
        case RETRO_ENVIRONMENT_GET_CAN_DUPE: {
            if (data) *static_cast<bool*>(data) = true;
            return true;
        }
        case RETRO_ENVIRONMENT_SET_INPUT_DESCRIPTORS:
        case RETRO_ENVIRONMENT_SET_CONTROLLER_INFO:
        case RETRO_ENVIRONMENT_SET_SUPPORT_NO_GAME:
        case RETRO_ENVIRONMENT_SET_VARIABLES:
        case RETRO_ENVIRONMENT_SET_CORE_OPTIONS:
        case RETRO_ENVIRONMENT_SET_CORE_OPTIONS_INTL:
        case RETRO_ENVIRONMENT_SET_CORE_OPTIONS_V2:
        case RETRO_ENVIRONMENT_SET_CORE_OPTIONS_V2_INTL:
        case RETRO_ENVIRONMENT_SET_CORE_OPTIONS_DISPLAY:
        case RETRO_ENVIRONMENT_SET_MEMORY_MAPS:
        case RETRO_ENVIRONMENT_SET_GEOMETRY:
        case RETRO_ENVIRONMENT_SET_SYSTEM_AV_INFO:
            return true;
        case RETRO_ENVIRONMENT_GET_CORE_OPTIONS_VERSION: {
            if (data) *static_cast<unsigned*>(data) = 0;
            return true;
        }
        case RETRO_ENVIRONMENT_GET_LANGUAGE: {
            if (data) *static_cast<unsigned*>(data) = RETRO_LANGUAGE_ENGLISH;
            return true;
        }
        default:
            return false;
    }
}

void opera_video_cb(const void* data, unsigned width, unsigned height, size_t pitch) {
    Storm3doContext* ctx = g_active_ctx;
    if (!ctx || !data || width == 0 || height == 0) return;

    const size_t total = static_cast<size_t>(width) * static_cast<size_t>(height);
    if (ctx->frame_rgba.size() != total) {
        ctx->frame_rgba.assign(total, 0xFF000000u);
    }
    ctx->frame_w = static_cast<int>(width);
    ctx->frame_h = static_cast<int>(height);

    const auto* src_bytes = static_cast<const uint8_t*>(data);
    if (ctx->pixel_format == RETRO_PIXEL_FORMAT_XRGB8888) {
        const int iw = static_cast<int>(width);
        const int ih = static_cast<int>(height);
        for (int y = 0; y < ih; ++y) {
            const auto* src = reinterpret_cast<const uint32_t*>(src_bytes + static_cast<size_t>(y) * pitch);
            uint32_t* dst = ctx->frame_rgba.data() + static_cast<size_t>(y) * iw;
            int x = 0;
#if defined(__ARM_NEON) || defined(__aarch64__)
            const uint8x16_t opaque = vdupq_n_u8(0xFFu);
            for (; x + 16 <= iw; x += 16) {
                uint8x16x4_t px = vld4q_u8(reinterpret_cast<const uint8_t*>(src + x));
                const uint8x16_t tmp = px.val[0];
                px.val[0] = px.val[2];
                px.val[2] = tmp;
                px.val[3] = opaque;
                vst4q_u8(reinterpret_cast<uint8_t*>(dst + x), px);
            }
#elif defined(__SSE2__) || defined(_M_X64) || defined(__x86_64__)
            const __m128i mask_r = _mm_set1_epi32(0x000000FF);
            const __m128i mask_g = _mm_set1_epi32(0x0000FF00);
            const __m128i mask_b = _mm_set1_epi32(0x00FF0000);
            const __m128i mask_a = _mm_set1_epi32(static_cast<int>(0xFF000000u));
            for (; x + 4 <= iw; x += 4) {
                const __m128i v = _mm_loadu_si128(reinterpret_cast<const __m128i*>(src + x));
                const __m128i r_to_b = _mm_slli_epi32(_mm_and_si128(v, mask_r), 16);
                const __m128i b_to_r = _mm_srli_epi32(_mm_and_si128(v, mask_b), 16);
                const __m128i g_keep = _mm_and_si128(v, mask_g);
                _mm_storeu_si128(reinterpret_cast<__m128i*>(dst + x),
                                 _mm_or_si128(_mm_or_si128(mask_a, g_keep), _mm_or_si128(r_to_b, b_to_r)));
            }
#endif
            for (; x < iw; ++x) {
                const uint32_t p = src[x];
                dst[x] = 0xFF000000u | ((p & 0xFFu) << 16) | (p & 0x0000FF00u) | ((p >> 16) & 0xFFu);
            }
        }
    } else if (ctx->pixel_format == RETRO_PIXEL_FORMAT_RGB565) {
        for (unsigned y = 0; y < height; ++y) {
            uint32_t* dst = ctx->frame_rgba.data() + static_cast<size_t>(y) * width;
            const auto* src = reinterpret_cast<const uint16_t*>(src_bytes + y * pitch);
            for (unsigned x = 0; x < width; ++x) {
                const uint16_t p = src[x];
                const uint32_t r5 = (p >> 11) & 0x1Fu;
                const uint32_t g6 = (p >> 5) & 0x3Fu;
                const uint32_t b5 = p & 0x1Fu;
                const uint32_t r = (r5 << 3) | (r5 >> 2);
                const uint32_t g = (g6 << 2) | (g6 >> 4);
                const uint32_t b = (b5 << 3) | (b5 >> 2);
                dst[x] = 0xFF000000u | (b << 16) | (g << 8) | r;
            }
        }
    } else {
        for (unsigned y = 0; y < height; ++y) {
            uint32_t* dst = ctx->frame_rgba.data() + static_cast<size_t>(y) * width;
            const auto* src = reinterpret_cast<const uint16_t*>(src_bytes + y * pitch);
            for (unsigned x = 0; x < width; ++x) {
                const uint16_t p = src[x];
                const uint32_t r5 = (p >> 10) & 0x1Fu;
                const uint32_t g5 = (p >> 5) & 0x1Fu;
                const uint32_t b5 = p & 0x1Fu;
                const uint32_t r = (r5 << 3) | (r5 >> 2);
                const uint32_t g = (g5 << 3) | (g5 >> 2);
                const uint32_t b = (b5 << 3) | (b5 >> 2);
                dst[x] = 0xFF000000u | (b << 16) | (g << 8) | r;
            }
        }
    }
    ctx->zero_copy_frames++;
}

void opera_audio_sample_cb(int16_t left, int16_t right) {
    Storm3doContext* ctx = g_active_ctx;
    if (!ctx) return;
    int16_t pair[2] = {left, right};
    ctx->audio_dsp.push_source_frames(pair, 1, ctx->source_sample_rate, ctx->audio_config);
}

size_t opera_audio_batch_cb(const int16_t* data, size_t frames) {
    Storm3doContext* ctx = g_active_ctx;
    if (!ctx || !data || frames == 0) return frames;
    ctx->audio_dsp.push_source_frames(data, static_cast<int>(frames), ctx->source_sample_rate, ctx->audio_config);
    return frames;
}

void opera_input_poll_cb(void) {}

int16_t opera_input_state_cb(unsigned port, unsigned device, unsigned, unsigned id) {
    Storm3doContext* ctx = g_active_ctx;
    if (!ctx || port > 1) return 0;
    if (device == RETRO_DEVICE_LIGHTGUN) {
        if (port != 0) return 0;
        switch (id) {
            case RETRO_DEVICE_ID_LIGHTGUN_SCREEN_X: {
                const float clamped = std::clamp(ctx->lightgun_x, 0.0f, 1.0f);
                return static_cast<int16_t>(std::lround((clamped * 2.0f - 1.0f) * 32767.0f));
            }
            case RETRO_DEVICE_ID_LIGHTGUN_SCREEN_Y: {
                const float clamped = std::clamp(ctx->lightgun_y, 0.0f, 1.0f);
                return static_cast<int16_t>(std::lround((clamped * 2.0f - 1.0f) * 32767.0f));
            }
            case RETRO_DEVICE_ID_LIGHTGUN_TRIGGER:
                return (ctx->lightgun_trigger != 0 && ctx->lightgun_offscreen == 0) ? 1 : 0;
            case RETRO_DEVICE_ID_LIGHTGUN_IS_OFFSCREEN:
                return ctx->lightgun_offscreen != 0 ? 1 : 0;
            case RETRO_DEVICE_ID_LIGHTGUN_RELOAD:
                return (ctx->lightgun_trigger != 0 && ctx->lightgun_offscreen != 0) ? 1 : 0;
            case RETRO_DEVICE_ID_LIGHTGUN_START:
                return (ctx->pad_masks[0] & STORM_KEY_START) ? 1 : 0;
            case RETRO_DEVICE_ID_LIGHTGUN_SELECT:
                return (ctx->pad_masks[0] & STORM_KEY_SELECT) ? 1 : 0;
            default:
                return 0;
        }
    }
    if (device != RETRO_DEVICE_JOYPAD) return 0;
    const uint32_t m = ctx->pad_masks[port];
    if (id == RETRO_DEVICE_ID_JOYPAD_MASK) {
        int16_t bits = 0;
        if (m & STORM_KEY_UP)     bits |= (1 << RETRO_DEVICE_ID_JOYPAD_UP);
        if (m & STORM_KEY_DOWN)   bits |= (1 << RETRO_DEVICE_ID_JOYPAD_DOWN);
        if (m & STORM_KEY_LEFT)   bits |= (1 << RETRO_DEVICE_ID_JOYPAD_LEFT);
        if (m & STORM_KEY_RIGHT)  bits |= (1 << RETRO_DEVICE_ID_JOYPAD_RIGHT);
        if (m & STORM_KEY_A)      bits |= (1 << RETRO_DEVICE_ID_JOYPAD_Y);      /* Opera jp.a */
        if (m & STORM_KEY_B)      bits |= (1 << RETRO_DEVICE_ID_JOYPAD_B);      /* Opera jp.b */
        if (m & STORM_KEY_C)      bits |= (1 << RETRO_DEVICE_ID_JOYPAD_A);      /* Opera jp.c */
        if (m & STORM_KEY_L)      bits |= (1 << RETRO_DEVICE_ID_JOYPAD_L);
        if (m & STORM_KEY_R)      bits |= (1 << RETRO_DEVICE_ID_JOYPAD_R);
        if (m & STORM_KEY_START)  bits |= (1 << RETRO_DEVICE_ID_JOYPAD_START);  /* Opera jp.p (Play/Pause) */
        if (m & STORM_KEY_SELECT) bits |= (1 << RETRO_DEVICE_ID_JOYPAD_SELECT); /* Opera jp.x (Stop) */
        return bits;
    }
    switch (id) {
        case RETRO_DEVICE_ID_JOYPAD_UP:     return (m & STORM_KEY_UP) ? 1 : 0;
        case RETRO_DEVICE_ID_JOYPAD_DOWN:   return (m & STORM_KEY_DOWN) ? 1 : 0;
        case RETRO_DEVICE_ID_JOYPAD_LEFT:   return (m & STORM_KEY_LEFT) ? 1 : 0;
        case RETRO_DEVICE_ID_JOYPAD_RIGHT:  return (m & STORM_KEY_RIGHT) ? 1 : 0;
        case RETRO_DEVICE_ID_JOYPAD_Y:      return (m & STORM_KEY_A) ? 1 : 0;      /* Opera jp.a */
        case RETRO_DEVICE_ID_JOYPAD_B:      return (m & STORM_KEY_B) ? 1 : 0;      /* Opera jp.b */
        case RETRO_DEVICE_ID_JOYPAD_A:      return (m & STORM_KEY_C) ? 1 : 0;      /* Opera jp.c */
        case RETRO_DEVICE_ID_JOYPAD_X:      return 0;                              /* Opera ORs X into jp.p */
        case RETRO_DEVICE_ID_JOYPAD_L:      return (m & STORM_KEY_L) ? 1 : 0;
        case RETRO_DEVICE_ID_JOYPAD_R:      return (m & STORM_KEY_R) ? 1 : 0;
        case RETRO_DEVICE_ID_JOYPAD_START:  return (m & STORM_KEY_START) ? 1 : 0;  /* Opera jp.p (Play/Pause) */
        case RETRO_DEVICE_ID_JOYPAD_SELECT: return (m & STORM_KEY_SELECT) ? 1 : 0; /* Opera jp.x (Stop) */
        default: return 0;
    }
}

void ensure_opera_callbacks(Storm3doContext* ctx) {
    g_active_ctx = ctx;
    if (!ctx->opera_inited) {
        retro_set_environment(opera_env_cb);
        retro_set_video_refresh(opera_video_cb);
        retro_set_audio_sample(opera_audio_sample_cb);
        retro_set_audio_sample_batch(opera_audio_batch_cb);
        retro_set_input_poll(opera_input_poll_cb);
        retro_set_input_state(opera_input_state_cb);
        retro_init();
        retro_set_controller_port_device(0, RETRO_DEVICE_JOYPAD);
        retro_set_controller_port_device(1, RETRO_DEVICE_JOYPAD);
        ctx->opera_inited = true;
    }
}

void sync_av_info(Storm3doContext* ctx) {
    struct retro_system_av_info av{};
    retro_get_system_av_info(&av);
    if (av.geometry.base_width > 0 && av.geometry.base_height > 0) {
        ctx->frame_w = static_cast<int>(av.geometry.base_width);
        ctx->frame_h = static_cast<int>(av.geometry.base_height);
    }
    if (av.timing.fps > 10.0) ctx->target_fps = static_cast<float>(av.timing.fps);
    if (av.timing.sample_rate > 8000.0) ctx->source_sample_rate = av.timing.sample_rate;
}

void resolve_opera_bios(Storm3doContext* ctx) {
    static constexpr const char* kBiosCandidates[] = {
        "panafz10.bin",
        "panafz10-norsa.bin",
        "panafz1.bin",
        "panafz10e-anvil.bin",
        "panafz10e-anvil-norsa.bin",
        "goldstar.bin",
        "sanyotry.bin",
        "panafz1j.bin",
        "panafz1j-norsa.bin",
        "3do_arcade_saot.bin",
    };
    std::vector<std::string> search_dirs;
    if (!ctx->system_dir.empty()) search_dirs.push_back(ctx->system_dir);
    if (!ctx->rom_dir.empty() && ctx->rom_dir != ctx->system_dir) search_dirs.push_back(ctx->rom_dir);
    search_dirs.push_back("/storage/emulated/0/STORM 3DO/bios");
    for (const auto& dir : search_dirs) {
        std::error_code ec;
        if (!fs::is_directory(dir, ec)) continue;
        for (const char* name : kBiosCandidates) {
            fs::path cand = fs::path(dir) / name;
            std::error_code fec;
            if (fs::is_regular_file(cand, fec) && fs::file_size(cand, fec) >= 512u * 1024u) {
                ctx->system_dir = dir;
                ctx->active_bios_name = name;
                return;
            }
        }
    }
    ctx->active_bios_name = "opera-boot-internal";
}

void derive_dirs_from_config(Storm3doContext* ctx, const char* rom_path) {
    if (rom_path && rom_path[0] != '\0') {
        ctx->rom_dir = fs::path(rom_path).parent_path().string();
    }
    if (ctx->config.bios_gba_path[0] != '\0') {
        fs::path bp(ctx->config.bios_gba_path);
        ctx->system_dir = fs::is_directory(bp) ? bp.string() : bp.parent_path().string();
    } else if (ctx->config.bios_gb_path[0] != '\0') {
        fs::path bp(ctx->config.bios_gb_path);
        ctx->system_dir = fs::is_directory(bp) ? bp.string() : bp.parent_path().string();
    } else if (ctx->config.bios_gbc_path[0] != '\0') {
        fs::path bp(ctx->config.bios_gbc_path);
        ctx->system_dir = fs::is_directory(bp) ? bp.string() : bp.parent_path().string();
    } else if (ctx->config.bios_sgb_path[0] != '\0') {
        fs::path bp(ctx->config.bios_sgb_path);
        ctx->system_dir = fs::is_directory(bp) ? bp.string() : bp.parent_path().string();
    } else if (!ctx->rom_dir.empty()) {
        ctx->system_dir = ctx->rom_dir;
    }
    resolve_opera_bios(ctx);
    if (ctx->system_dir.empty()) ctx->system_dir = ".";
    if (ctx->save_dir.empty()) ctx->save_dir = ctx->system_dir;
}

void fill_rom_info(Storm3doRomInfo* out, const char* path, uint32_t size_bytes, uint32_t crc32_val = 0u) {
    std::memset(out, 0, sizeof(*out));
    const std::string low = path ? to_lower_copy(path) : std::string();
    if (low.find("konami m2") != std::string::npos) {
        out->platform = STORM_PLATFORM_GBA;
    } else if (low.find("panasonic m2") != std::string::npos || low.find(".m2") != std::string::npos) {
        out->platform = STORM_PLATFORM_GBC;
    } else if (low.find("atari 3do proto") != std::string::npos) {
        out->platform = STORM_PLATFORM_POKEMON_MINI;
    } else {
        out->platform = STORM_PLATFORM_GB;
    }
    out->rom_size = size_bytes;
    out->crc32 = crc32_val;
    std::strncpy(out->active_core, "opera", sizeof(out->active_core) - 1);
    std::strncpy(out->region, "WW", sizeof(out->region) - 1);
    if (path) {
        std::string stem = fs::path(path).stem().string();
        std::strncpy(out->title, stem.c_str(), sizeof(out->title) - 1);
    }
}

} // namespace

namespace storm {
StormRaState* ra_state_from_ctx(const Storm3doContext* ctx) { return ctx ? ctx->ra_state : nullptr; }
std::recursive_mutex& core_mutex_from_ctx(const Storm3doContext* ctx) {
    static std::recursive_mutex fallback;
    return ctx ? const_cast<Storm3doContext*>(ctx)->mutex : fallback;
}
bool is_hardcore_from_ctx(const Storm3doContext* ctx) { return ctx && ctx->hardcore_mode; }
uint32_t ra_peek_core_memory(const Storm3doContext* ctx, uint32_t address, uint8_t* buffer, uint32_t num_bytes) {
    if (!ctx || !buffer || num_bytes == 0 || !ctx->rom_loaded) return 0;
    const size_t avail = retro_get_memory_size(RETRO_MEMORY_SYSTEM_RAM);
    const auto* ram = static_cast<const uint8_t*>(retro_get_memory_data(RETRO_MEMORY_SYSTEM_RAM));
    if (!ram || address >= avail) return 0;
    const size_t copy_n = std::min(static_cast<size_t>(num_bytes), avail - address);
    std::memcpy(buffer, ram + address, copy_n);
    return static_cast<uint32_t>(copy_n);
}
} // namespace storm

extern "C" {

const char* storm_3do_version(void) { return STORM_3DO_VERSION_STRING; }

Storm3doContext* storm_3do_create(void) {
    auto* ctx = new Storm3doContext();
    storm_3do_get_default_config(&ctx->config);
    ctx->audio_config.master_volume = 1.0f;
    ctx->audio_config.target_sample_rate = 48000;
    ctx->audio_config.audio_latency_ms = 48;
    for (int i = 0; i < 6; ++i) ctx->audio_config.channel_volumes[i] = 1.0f;
    ctx->frame_rgba.assign(320 * 240, 0xFF000000u);
    ctx->ra_state = storm::ra_create();
    return ctx;
}

void storm_3do_destroy(Storm3doContext* ctx) {
    if (!ctx) return;
    storm_3do_unload_rom(ctx);
    std::lock_guard<std::mutex> host_lock(g_opera_host_mutex);
    if (ctx->opera_inited) {
        g_active_ctx = ctx;
        retro_deinit();
        ctx->opera_inited = false;
    }
    if (g_active_ctx == ctx) g_active_ctx = nullptr;
    if (ctx->ra_state) storm::ra_destroy(ctx->ra_state);
    delete ctx;
}

void storm_3do_reset(Storm3doContext* ctx) {
    if (!ctx || !ctx->rom_loaded) return;
    std::lock_guard<std::recursive_mutex> lock(ctx->mutex);
    std::lock_guard<std::mutex> host_lock(g_opera_host_mutex);
    g_active_ctx = ctx;
    retro_reset();
    ctx->audio_dsp.clear_ring();
    ctx->video_pp.reset();
    ctx->rewind.reset();
}

void storm_3do_get_default_config(Storm3doConfig* out_cfg) {
    if (!out_cfg) return;
    std::memset(out_cfg, 0, sizeof(*out_cfg));
    out_cfg->master_volume = 1.0f;
    for (int i = 0; i < 6; ++i) out_cfg->channel_volumes[i] = 1.0f;
    out_cfg->dynamic_rate_control = 1;
    out_cfg->drc_max_skew = 0.005f;
    out_cfg->rewind_enabled = 1;
    out_cfg->rewind_buffer_mb = 16;
    out_cfg->rewind_interval = 2;
    out_cfg->audio_latency_ms = 48;
    out_cfg->audio_stereo_panorama = 0;
}

int storm_3do_set_config(Storm3doContext* ctx, const Storm3doConfig* cfg) {
    if (!ctx || !cfg) return -1;
    std::lock_guard<std::recursive_mutex> lock(ctx->mutex);
    ctx->config = *cfg;
    ctx->audio_config.master_volume = cfg->master_volume;
    ctx->audio_config.highpass_mode = cfg->audio_highpass_mode;
    ctx->audio_config.interp_mode = cfg->audio_interp_mode;
    ctx->audio_config.dynamic_rate_control = cfg->dynamic_rate_control;
    ctx->audio_config.drc_max_skew = cfg->drc_max_skew;
    ctx->audio_config.audio_latency_ms = cfg->audio_latency_ms > 0 ? cfg->audio_latency_ms : 48;
    ctx->audio_config.audio_stereo_panorama = std::clamp(cfg->audio_stereo_panorama, 0, 12);
    for (int i = 0; i < 6; ++i) ctx->audio_config.channel_volumes[i] = cfg->channel_volumes[i];
    ctx->audio_dsp.set_audio_latency_ms(ctx->audio_config.audio_latency_ms);
    ctx->audio_dsp.set_stereo_panorama(ctx->audio_config.audio_stereo_panorama);
    ctx->rewind.configure(cfg->rewind_enabled != 0 && !ctx->hardcore_mode, cfg->rewind_buffer_mb, std::max(1, cfg->rewind_interval));
    derive_dirs_from_config(ctx, ctx->loaded_path.c_str());
    return 0;
}

int storm_3do_set_pokemini_config(Storm3doContext*, const char*, int) { return 0; }

int storm_3do_set_audio_config(Storm3doContext* ctx, const Storm3doAudioConfig* cfg) {
    if (!ctx || !cfg) return -1;
    std::lock_guard<std::recursive_mutex> lock(ctx->mutex);
    ctx->audio_config = *cfg;
    ctx->audio_dsp.set_audio_latency_ms(cfg->audio_latency_ms > 0 ? cfg->audio_latency_ms : 48);
    ctx->audio_dsp.set_stereo_panorama(std::clamp(cfg->audio_stereo_panorama, 0, 12));
    return 0;
}

extern "C" int opera_lr_swap_disc(const char* path_, int soft_reset_);

static std::vector<std::string> parse_m3u_discs(const char* m3u_path) {
    std::vector<std::string> out;
    if (!m3u_path || m3u_path[0] == '\0') return out;
    std::ifstream ifs(m3u_path);
    if (!ifs) return out;
    const fs::path base_dir = fs::path(m3u_path).parent_path();
    std::string line;
    while (std::getline(ifs, line)) {
        while (!line.empty() && (line.back() == '\r' || line.back() == '\n' || line.back() == ' ' || line.back() == '\t')) {
            line.pop_back();
        }
        size_t lead = 0;
        while (lead < line.size() && (line[lead] == ' ' || line[lead] == '\t')) ++lead;
        if (lead > 0) line.erase(0, lead);
        if (line.empty() || line[0] == '#') continue;
        fs::path entry(line);
        if (entry.is_relative()) entry = base_dir / entry;
        out.push_back(entry.string());
    }
    return out;
}

int storm_3do_load_rom_file(Storm3doContext* ctx, const char* rom_path) {
    if (!ctx || !rom_path || rom_path[0] == '\0') return -1;
    if (is_m2_or_proto_path(rom_path)) {
        ctx->last_error = "M2 / Atari 3DO Prototype hardware slot is experimental and not yet runnable.";
        return -2;
    }
    std::lock_guard<std::recursive_mutex> lock(ctx->mutex);
    storm_3do_unload_rom(ctx);

    std::vector<std::string> discs;
    std::string target_path = rom_path;
    const std::string ext = to_lower_copy(fs::path(rom_path).extension().string());
    if (ext == ".m3u") {
        discs = parse_m3u_discs(rom_path);
        if (discs.empty()) {
            ctx->last_error = "M3U playlist contains no disc entries.";
            return -1;
        }
        target_path = discs[0];
    } else {
        discs.push_back(target_path);
    }

    derive_dirs_from_config(ctx, target_path.c_str());

    std::lock_guard<std::mutex> host_lock(g_opera_host_mutex);
    ensure_opera_callbacks(ctx);
    struct retro_game_info info{};
    info.path = target_path.c_str();
    if (!retro_load_game(&info)) {
        ctx->last_error = "Opera failed to load 3DO image (verify panafz10.bin/panafz1.bin BIOS and disc format).";
        return -1;
    }
    retro_set_controller_port_device(0, ctx->lightgun_enabled ? RETRO_DEVICE_LIGHTGUN : RETRO_DEVICE_JOYPAD);
    retro_set_controller_port_device(1, RETRO_DEVICE_JOYPAD);
    ctx->disc_paths = std::move(discs);
    ctx->disc_index = 0;
    ctx->rom_loaded = true;
    ctx->loaded_path = target_path;
    std::error_code ec;
    const uint32_t fsz = static_cast<uint32_t>(fs::file_size(target_path, ec));
    fill_rom_info(&ctx->rom_info, target_path.c_str(), ec ? 0u : fsz);
    sync_av_info(ctx);
    ctx->audio_dsp.reset();
    ctx->video_pp.reset();
    ctx->rewind.reset();
    ctx->sram_dirty = false;
    return 0;
}

int storm_3do_load_rom_buffer(Storm3doContext* ctx, const void* data, size_t size, const char* virtual_name) {
    if (!ctx || !data || size == 0) return -1;
    if (virtual_name && is_m2_or_proto_path(virtual_name)) {
        ctx->last_error = "M2 / Atari 3DO Prototype hardware slot is experimental and not yet runnable.";
        return -2;
    }
    std::lock_guard<std::recursive_mutex> lock(ctx->mutex);
    storm_3do_unload_rom(ctx);
    ctx->temp_rom_buf.assign(static_cast<const uint8_t*>(data), static_cast<const uint8_t*>(data) + size);
    derive_dirs_from_config(ctx, virtual_name ? virtual_name : "");

    std::lock_guard<std::mutex> host_lock(g_opera_host_mutex);
    ensure_opera_callbacks(ctx);
    struct retro_game_info info{};
    info.path = virtual_name ? virtual_name : "disc.iso";
    info.data = ctx->temp_rom_buf.data();
    info.size = ctx->temp_rom_buf.size();
    if (!retro_load_game(&info)) {
        ctx->temp_rom_buf.clear();
        return -1;
    }
    retro_set_controller_port_device(0, RETRO_DEVICE_JOYPAD);
    retro_set_controller_port_device(1, RETRO_DEVICE_JOYPAD);
    ctx->rom_loaded = true;
    ctx->loaded_path = info.path;
    fill_rom_info(&ctx->rom_info, info.path, static_cast<uint32_t>(size));
    sync_av_info(ctx);
    return 0;
}

void storm_3do_unload_rom(Storm3doContext* ctx) {
    if (!ctx) return;
    std::lock_guard<std::recursive_mutex> lock(ctx->mutex);
    if (ctx->rom_loaded) {
        std::lock_guard<std::mutex> host_lock(g_opera_host_mutex);
        g_active_ctx = ctx;
        retro_unload_game();
    }
    ctx->rom_loaded = false;
    ctx->loaded_path.clear();
    ctx->disc_paths.clear();
    ctx->disc_index = 0;
    ctx->lightgun_enabled = false;
    ctx->temp_rom_buf.clear();
    ctx->loaded_ra_hash.clear();
    ctx->cheat_next_index = 0;
    ctx->audio_dsp.clear_ring();
    ctx->rewind.reset();
    std::memset(&ctx->rom_info, 0, sizeof(ctx->rom_info));
}

int storm_3do_inspect_rom_file(const char* rom_path, Storm3doRomInfo* out_info) {
    if (!rom_path || !out_info || !is_supported_3do_ext(rom_path)) return -1;
    std::error_code ec;
    const uint32_t fsz = static_cast<uint32_t>(fs::file_size(rom_path, ec));
    if (ec) return -1;
    fill_rom_info(out_info, rom_path, fsz, compute_fast_crc32_file(rom_path, fsz));
    return 0;
}

int storm_3do_inspect_rom_buffer(const void* data, size_t size, const char* virtual_name, Storm3doRomInfo* out_info) {
    if (!out_info || size == 0 || !is_supported_3do_ext(virtual_name)) return -1;
    fill_rom_info(out_info, virtual_name, static_cast<uint32_t>(size),
                  compute_fast_crc32_buffer(static_cast<const uint8_t*>(data), size, virtual_name));
    return 0;
}

int storm_3do_get_rom_info(const Storm3doContext* ctx, Storm3doRomInfo* out_info) {
    if (!ctx || !out_info || !ctx->rom_loaded) return -1;
    *out_info = ctx->rom_info;
    return 0;
}

int storm_3do_apply_patch_file(Storm3doContext*, const char*) { return -1; }
int storm_3do_apply_patch_buffer(const void* rom_data, size_t rom_size, const void* patch_data, size_t patch_size, uint8_t** out_patched, size_t* out_size) {
    if (!rom_data || !patch_data || !out_patched || !out_size) return -1;
    std::vector<uint8_t> out;
    if (!storm::apply_soft_patch(static_cast<const uint8_t*>(rom_data), rom_size,
                                 static_cast<const uint8_t*>(patch_data), patch_size, out)) {
        return -1;
    }
    auto* buf = static_cast<uint8_t*>(std::malloc(out.size()));
    if (!buf) return -1;
    std::memcpy(buf, out.data(), out.size());
    *out_patched = buf;
    *out_size = out.size();
    return 0;
}
void storm_3do_free_buffer(void* ptr) { std::free(ptr); }

void storm_3do_set_keys(Storm3doContext* ctx, uint32_t mask) {
    if (ctx) ctx->pad_masks[0] = mask;
}
void storm_3do_set_player_keys(Storm3doContext* ctx, int port, uint32_t mask) {
    if (ctx && port >= 0 && port < 2) ctx->pad_masks[port] = mask;
}

int storm_3do_run_frame(Storm3doContext* ctx) {
    if (!ctx || !ctx->rom_loaded) return -1;
    std::lock_guard<std::recursive_mutex> lock(ctx->mutex);
    const auto t0 = std::chrono::steady_clock::now();
    {
        std::lock_guard<std::mutex> host_lock(g_opera_host_mutex);
        g_active_ctx = ctx;
        retro_run();
    }
    const auto t1 = std::chrono::steady_clock::now();
    const double us = std::chrono::duration<double, std::micro>(t1 - t0).count();
    ctx->avg_frame_time_us = (ctx->avg_frame_time_us == 0.0) ? us : (ctx->avg_frame_time_us * 0.9 + us * 0.1);
    ctx->sram_dirty = true;
    if (ctx->ra_state) storm::ra_do_frame(ctx->ra_state, ctx);
    if (ctx->rewind.enabled() && ctx->rewind.should_capture_frame()) {
        std::lock_guard<std::mutex> host_lock(g_opera_host_mutex);
        const size_t sz = retro_serialize_size();
        if (sz > 0) {
            if (ctx->rewind_scratch.size() != sz) ctx->rewind_scratch.resize(sz);
            if (retro_serialize(ctx->rewind_scratch.data(), sz)) {
                ctx->rewind.push_state(ctx->rewind_scratch.data(), sz, true, &ctx->simd_rewind_blocks);
            }
        }
    }
    return 0;
}

void storm_3do_set_fast_forward(Storm3doContext* ctx, float mult) {
    if (!ctx) return;
    ctx->fast_forward_mult = (mult <= 0.0f) ? 16.0f : std::clamp(mult, 0.25f, 16.0f);
    ctx->audio_dsp.set_fast_forward_mult(ctx->fast_forward_mult);
}

int storm_3do_get_video_info(const Storm3doContext* ctx, int* out_w, int* out_h, float* out_fps) {
    if (!ctx) return -1;
    if (out_w) *out_w = ctx->frame_w;
    if (out_h) *out_h = ctx->frame_h;
    if (out_fps) *out_fps = ctx->target_fps;
    return 0;
}

int storm_3do_copy_frame(Storm3doContext* ctx, uint32_t* dst, int dst_stride_px, int pixel_format) {
    if (!ctx || !dst || ctx->frame_rgba.empty() || dst_stride_px < ctx->frame_w) return -1;
    std::lock_guard<std::recursive_mutex> lock(ctx->mutex);
    ctx->video_pp.process_frame(ctx->frame_rgba.data(), ctx->frame_w, ctx->frame_h,
                                ctx->config.color_correction_mode, ctx->config.lcd_ghosting,
                                ctx->config.video_filter, true, dst, dst_stride_px, pixel_format, true);
    ctx->simd_frames++;
    return 0;
}

int storm_3do_get_raw_frame_rgba(const Storm3doContext* ctx, const uint32_t** out_ptr, int* out_w, int* out_h) {
    if (!ctx || !out_ptr || ctx->frame_rgba.empty()) return -1;
    *out_ptr = ctx->frame_rgba.data();
    if (out_w) *out_w = ctx->frame_w;
    if (out_h) *out_h = ctx->frame_h;
    return 0;
}

int storm_3do_copy_raw_frame_rgba(const Storm3doContext* ctx, uint32_t* dst, int max_pixels, int* out_w, int* out_h) {
    if (!ctx || !dst || ctx->frame_rgba.empty()) return -1;
    std::lock_guard<std::recursive_mutex> lock(ctx->mutex);
    const int n = ctx->frame_w * ctx->frame_h;
    if (max_pixels < n) return -1;
    std::memcpy(dst, ctx->frame_rgba.data(), static_cast<size_t>(n) * sizeof(uint32_t));
    if (out_w) *out_w = ctx->frame_w;
    if (out_h) *out_h = ctx->frame_h;
    return 0;
}

int storm_3do_read_audio(Storm3doContext* ctx, int16_t* dst_interleaved, int max_frames) {
    if (!ctx || !dst_interleaved || max_frames <= 0) return 0;
    return ctx->audio_dsp.read_frames(dst_interleaved, max_frames);
}
void storm_3do_set_audio_buffer_level(Storm3doContext* ctx, float fill_ratio) {
    if (ctx) ctx->audio_dsp.set_external_fill_ratio(fill_ratio);
}
void storm_3do_set_audio_latency_ms(Storm3doContext* ctx, int latency_ms) {
    if (ctx) ctx->audio_dsp.set_audio_latency_ms(latency_ms);
}
void storm_3do_set_audio_stereo_panorama(Storm3doContext* ctx, int level) {
    if (ctx) ctx->audio_dsp.set_stereo_panorama(std::clamp(level, 0, 12));
}
void storm_3do_set_rewind_active(Storm3doContext* ctx, int active) {
    if (ctx) ctx->audio_dsp.set_rewind_active(active != 0);
}
void storm_3do_flush_rewind_audio(Storm3doContext* ctx) {
    if (ctx) ctx->audio_dsp.flush_rewind_audio();
}

int storm_3do_save_state_file(Storm3doContext* ctx, const char* path) {
    if (!ctx || !path || !ctx->rom_loaded) return -1;
    if (ctx->hardcore_mode) return STORM_ERR_HARDCORE_BLOCKED;
    size_t sz = 0;
    {
        std::lock_guard<std::mutex> host_lock(g_opera_host_mutex);
        sz = retro_serialize_size();
    }
    if (sz == 0) return -1;
    std::vector<uint8_t> buf(sz);
    size_t out_sz = 0;
    if (storm_3do_save_state_buffer(ctx, buf.data(), buf.size(), &out_sz) != 0) return -1;
    std::ofstream ofs(path, std::ios::binary | std::ios::trunc);
    if (!ofs) return -1;
    ofs.write(reinterpret_cast<const char*>(buf.data()), static_cast<std::streamsize>(out_sz));
    return ofs.good() ? 0 : -1;
}

int storm_3do_load_state_file(Storm3doContext* ctx, const char* path) {
    if (!ctx || !path || !ctx->rom_loaded) return -1;
    if (ctx->hardcore_mode) return STORM_ERR_HARDCORE_BLOCKED;
    std::ifstream ifs(path, std::ios::binary | std::ios::ate);
    if (!ifs) return -1;
    const auto end = ifs.tellg();
    if (end <= 0) return -1;
    std::vector<uint8_t> buf(static_cast<size_t>(end));
    ifs.seekg(0, std::ios::beg);
    ifs.read(reinterpret_cast<char*>(buf.data()), end);
    return storm_3do_load_state_buffer(ctx, buf.data(), buf.size());
}

int storm_3do_save_state_buffer(Storm3doContext* ctx, void* dst, size_t capacity, size_t* out_size) {
    if (!ctx || !dst || !ctx->rom_loaded) return -1;
    if (ctx->hardcore_mode) return STORM_ERR_HARDCORE_BLOCKED;
    std::lock_guard<std::recursive_mutex> lock(ctx->mutex);
    std::lock_guard<std::mutex> host_lock(g_opera_host_mutex);
    const size_t sz = retro_serialize_size();
    if (sz == 0 || capacity < sz) return -1;
    g_active_ctx = ctx;
    if (!retro_serialize(dst, sz)) return -1;
    if (out_size) *out_size = sz;
    return 0;
}

int storm_3do_load_state_buffer(Storm3doContext* ctx, const void* src, size_t size) {
    if (!ctx || !src || size == 0 || !ctx->rom_loaded) return -1;
    if (ctx->hardcore_mode) return STORM_ERR_HARDCORE_BLOCKED;
    std::lock_guard<std::recursive_mutex> lock(ctx->mutex);
    std::lock_guard<std::mutex> host_lock(g_opera_host_mutex);
    g_active_ctx = ctx;
    return retro_unserialize(src, size) ? 0 : -1;
}

int storm_3do_save_sram_file(Storm3doContext* ctx, const char* path) {
    if (!ctx || !path || !ctx->rom_loaded) return -1;
    std::lock_guard<std::mutex> host_lock(g_opera_host_mutex);
    const size_t sz = retro_get_memory_size(RETRO_MEMORY_SAVE_RAM);
    const void* ptr = retro_get_memory_data(RETRO_MEMORY_SAVE_RAM);
    if (!ptr || sz == 0) return 0;
    std::ofstream ofs(path, std::ios::binary | std::ios::trunc);
    if (!ofs) return -1;
    ofs.write(static_cast<const char*>(ptr), static_cast<std::streamsize>(sz));
    ctx->sram_dirty = false;
    return ofs.good() ? 0 : -1;
}

int storm_3do_load_sram_file(Storm3doContext* ctx, const char* path) {
    if (!ctx || !path || !ctx->rom_loaded) return -1;
    std::lock_guard<std::mutex> host_lock(g_opera_host_mutex);
    const size_t sz = retro_get_memory_size(RETRO_MEMORY_SAVE_RAM);
    void* ptr = retro_get_memory_data(RETRO_MEMORY_SAVE_RAM);
    if (!ptr || sz == 0) return 0;
    std::ifstream ifs(path, std::ios::binary);
    if (!ifs) return 0;
    ifs.read(static_cast<char*>(ptr), static_cast<std::streamsize>(sz));
    return 0;
}

int storm_3do_is_sram_dirty(const Storm3doContext* ctx) { return (ctx && ctx->sram_dirty) ? 1 : 0; }

int storm_3do_rewind_step(Storm3doContext* ctx) { return storm_3do_rewind_step_speed(ctx, 1.0f); }
int storm_3do_rewind_step_speed(Storm3doContext* ctx, float speed_mult) {
    if (!ctx || !ctx->rom_loaded) return -1;
    if (ctx->hardcore_mode) return STORM_ERR_HARDCORE_BLOCKED;
    std::lock_guard<std::recursive_mutex> lock(ctx->mutex);
    if (!std::isfinite(speed_mult) || speed_mult <= 0.0f) speed_mult = 1.0f;
    const float clamped = std::clamp(speed_mult, 0.25f, 8.0f);
    ctx->rewind_accum += clamped;
    const int steps = static_cast<int>(ctx->rewind_accum);
    if (steps <= 0) {
        return ctx->rewind.available_frames() > 0 ? 0 : -1;
    }
    ctx->rewind_accum -= static_cast<float>(steps);
    std::vector<uint8_t> st;
    bool got = false;
    for (int i = 0; i < steps; ++i) {
        if (!ctx->rewind.pop_state(st, true)) break;
        got = true;
    }
    if (!got || st.empty()) return -1;
    std::lock_guard<std::mutex> host_lock(g_opera_host_mutex);
    g_active_ctx = ctx;
    return retro_unserialize(st.data(), st.size()) ? 0 : -1;
}
int storm_3do_rewind_available_frames(const Storm3doContext* ctx) {
    return ctx ? ctx->rewind.available_frames() : 0;
}

void storm_3do_set_solar_lux(Storm3doContext*, int) {}
void storm_3do_set_tilt(Storm3doContext*, float, float) {}
void storm_3do_set_gyro(Storm3doContext*, float) {}
float storm_3do_get_rumble(const Storm3doContext*) { return 0.0f; }
void storm_3do_set_rtc(Storm3doContext*, int, int64_t) {}

int storm_3do_swap_disc(Storm3doContext* ctx, const char* disc_path) {
    if (!ctx || !disc_path || disc_path[0] == '\0') return -1;
    std::error_code ec;
    if (!fs::is_regular_file(disc_path, ec)) return -1;
    std::lock_guard<std::recursive_mutex> lock(ctx->mutex);
    if (!ctx->rom_loaded) return -1;
    {
        std::lock_guard<std::mutex> host_lock(g_opera_host_mutex);
        g_active_ctx = ctx;
        if (opera_lr_swap_disc(disc_path, 0) != 0) return -1;
    }
    ctx->loaded_path = disc_path;
    const uint32_t fsz = static_cast<uint32_t>(fs::file_size(disc_path, ec));
    fill_rom_info(&ctx->rom_info, disc_path, ec ? 0u : fsz);
    auto it = std::find(ctx->disc_paths.begin(), ctx->disc_paths.end(), std::string(disc_path));
    if (it != ctx->disc_paths.end()) {
        ctx->disc_index = static_cast<int>(it - ctx->disc_paths.begin());
    } else {
        ctx->disc_paths.emplace_back(disc_path);
        ctx->disc_index = static_cast<int>(ctx->disc_paths.size()) - 1;
    }
    return 0;
}

int storm_3do_get_disc_count(const Storm3doContext* ctx) {
    if (!ctx) return 0;
    std::lock_guard<std::recursive_mutex> lock(ctx->mutex);
    if (!ctx->disc_paths.empty()) return static_cast<int>(ctx->disc_paths.size());
    return ctx->rom_loaded ? 1 : 0;
}

int storm_3do_set_disc_index(Storm3doContext* ctx, int index) {
    if (!ctx) return -1;
    std::lock_guard<std::recursive_mutex> lock(ctx->mutex);
    if (!ctx->rom_loaded || index < 0 || index >= static_cast<int>(ctx->disc_paths.size())) return -1;
    const std::string target = ctx->disc_paths[static_cast<size_t>(index)];
    {
        std::lock_guard<std::mutex> host_lock(g_opera_host_mutex);
        g_active_ctx = ctx;
        if (opera_lr_swap_disc(target.c_str(), 0) != 0) return -1;
    }
    ctx->disc_index = index;
    ctx->loaded_path = target;
    std::error_code ec;
    const uint32_t fsz = static_cast<uint32_t>(fs::file_size(target, ec));
    fill_rom_info(&ctx->rom_info, target.c_str(), ec ? 0u : fsz);
    return 0;
}

void storm_3do_set_lightgun(Storm3doContext* ctx, float norm_x, float norm_y, int trigger, int offscreen) {
    if (!ctx) return;
    std::lock_guard<std::recursive_mutex> lock(ctx->mutex);
    ctx->lightgun_x = std::clamp(norm_x, 0.0f, 1.0f);
    ctx->lightgun_y = std::clamp(norm_y, 0.0f, 1.0f);
    ctx->lightgun_trigger = trigger != 0 ? 1 : 0;
    ctx->lightgun_offscreen = offscreen != 0 ? 1 : 0;
    if (!ctx->lightgun_enabled) {
        ctx->lightgun_enabled = true;
        if (ctx->opera_inited) {
            std::lock_guard<std::mutex> host_lock(g_opera_host_mutex);
            g_active_ctx = ctx;
            retro_set_controller_port_device(0, RETRO_DEVICE_LIGHTGUN);
        }
    }
}

void storm_3do_cheats_clear(Storm3doContext* ctx) {
    if (!ctx) return;
    std::lock_guard<std::mutex> host_lock(g_opera_host_mutex);
    ctx->cheat_next_index = 0;
    retro_cheat_reset();
}
int storm_3do_cheat_add(Storm3doContext* ctx, const char*, const char* code, int enabled) {
    if (!ctx || !code) return -1;
    if (ctx->hardcore_mode) return STORM_ERR_HARDCORE_BLOCKED;
    std::lock_guard<std::mutex> host_lock(g_opera_host_mutex);
    int added = 0;
    const std::string raw(code);
    size_t pos = 0;
    while (pos <= raw.size()) {
        const size_t nl = raw.find('\n', pos);
        std::string line = (nl == std::string::npos) ? raw.substr(pos) : raw.substr(pos, nl - pos);
        while (!line.empty() && (line.back() == '\r' || line.back() == ' ' || line.back() == '\t')) line.pop_back();
        size_t lead = 0;
        while (lead < line.size() && (line[lead] == ' ' || line[lead] == '\t')) ++lead;
        if (lead > 0) line.erase(0, lead);
        if (!line.empty()) {
            retro_cheat_set(ctx->cheat_next_index++, enabled != 0, line.c_str());
            ++added;
        }
        if (nl == std::string::npos) break;
        pos = nl + 1;
    }
    return added > 0 ? 0 : -1;
}

size_t storm_3do_read_memory(const Storm3doContext* ctx, int, uint32_t addr, uint8_t* dst, size_t len) {
    return storm::ra_peek_core_memory(ctx, addr, dst, static_cast<uint32_t>(len));
}
int storm_3do_write_memory(Storm3doContext* ctx, int, uint32_t addr, const uint8_t* src, size_t len) {
    if (!ctx || !src || len == 0 || !ctx->rom_loaded) return -1;
    if (ctx->hardcore_mode) return STORM_ERR_HARDCORE_BLOCKED;
    std::lock_guard<std::mutex> host_lock(g_opera_host_mutex);
    const size_t avail = retro_get_memory_size(RETRO_MEMORY_SYSTEM_RAM);
    auto* ram = static_cast<uint8_t*>(retro_get_memory_data(RETRO_MEMORY_SYSTEM_RAM));
    if (!ram || addr >= avail) return -1;
    const size_t n = std::min(len, avail - addr);
    std::memcpy(ram + addr, src, n);
    return static_cast<int>(n);
}

int storm_3do_compute_ra_hash(const char*, int, char* out_hash_33) {
    if (out_hash_33) out_hash_33[0] = '\0';
    return -1;
}
int storm_3do_compute_ra_hash_buffer(const void*, size_t, int, char* out_hash_33) {
    if (out_hash_33) out_hash_33[0] = '\0';
    return -1;
}
int storm_3do_get_loaded_ra_hash(const Storm3doContext* ctx, char* out_hash_33) {
    if (!ctx || !out_hash_33) return -1;
    std::strncpy(out_hash_33, ctx->loaded_ra_hash.c_str(), 32);
    out_hash_33[32] = '\0';
    return ctx->loaded_ra_hash.empty() ? -1 : 0;
}

void storm_3do_set_upscale(Storm3doContext* ctx, int scale_1_to_4, int upscale_mode) {
    if (!ctx) return;
    ctx->upscale_scale = std::clamp(scale_1_to_4, 1, 4);
    ctx->upscale_mode = upscale_mode;
}
int storm_3do_get_upscaled_size(const Storm3doContext* ctx, int* out_w, int* out_h) {
    if (!ctx) return -1;
    if (out_w) *out_w = ctx->frame_w * ctx->upscale_scale;
    if (out_h) *out_h = ctx->frame_h * ctx->upscale_scale;
    return 0;
}
int storm_3do_copy_upscaled_frame(Storm3doContext* ctx, uint32_t* dst, int dst_stride_px, int pixel_format, int* out_w, int* out_h) {
    if (!ctx || !dst || ctx->frame_rgba.empty()) return -1;
    std::lock_guard<std::recursive_mutex> lock(ctx->mutex);
    const int sc = ctx->upscale_scale;
    if (out_w) *out_w = ctx->frame_w * sc;
    if (out_h) *out_h = ctx->frame_h * sc;
    storm::upscale_rgba_frame_to(ctx->frame_rgba.data(), ctx->frame_w, ctx->frame_h,
                                 sc, ctx->upscale_mode, dst, dst_stride_px, pixel_format, true, ctx->upscale_scratch);
    return 0;
}
void storm_3do_set_performance(Storm3doContext* ctx, int cpu_overclock_pct, int frame_skip) {
    if (!ctx) return;
    ctx->cpu_overclock_pct = std::clamp(cpu_overclock_pct, 50, 400);
    ctx->frame_skip = std::clamp(frame_skip, 0, 4);
}

int storm_3do_mem_search_reset(Storm3doContext* ctx, int region, int value_size_bytes) {
    if (!ctx || !ctx->rom_loaded) return 0;
    const size_t avail = retro_get_memory_size(RETRO_MEMORY_SYSTEM_RAM);
    const auto* ram = static_cast<const uint8_t*>(retro_get_memory_data(RETRO_MEMORY_SYSTEM_RAM));
    ctx->mem_search.reset(region, value_size_bytes, ram, avail);
    return ctx->mem_search.count();
}
int storm_3do_mem_search_filter(Storm3doContext* ctx, int cmp_op, uint32_t target_value) {
    if (!ctx || !ctx->rom_loaded) return 0;
    const size_t avail = retro_get_memory_size(RETRO_MEMORY_SYSTEM_RAM);
    const auto* ram = static_cast<const uint8_t*>(retro_get_memory_data(RETRO_MEMORY_SYSTEM_RAM));
    return ctx->mem_search.filter(cmp_op, target_value, ram, avail);
}
int storm_3do_mem_search_get_results(const Storm3doContext* ctx, uint32_t* out_addrs, uint32_t* out_vals, int max_count) {
    if (!ctx || !ctx->rom_loaded) return 0;
    const size_t avail = retro_get_memory_size(RETRO_MEMORY_SYSTEM_RAM);
    const auto* ram = static_cast<const uint8_t*>(retro_get_memory_data(RETRO_MEMORY_SYSTEM_RAM));
    return ctx->mem_search.get_results(out_addrs, out_vals, max_count, ram, avail);
}

void storm_3do_set_optimization_profile(Storm3doContext* ctx, int profile) { if (ctx) ctx->opt_profile = profile; }
void storm_3do_set_compiler_config(Storm3doContext* ctx, int enabled, int mode) {
    if (!ctx) return;
    ctx->compiler_enabled = enabled != 0;
    ctx->compiler_mode = mode;
}
int storm_3do_get_compiler_stats(const Storm3doContext* ctx, Storm3doCompilerStats* out_stats) {
    if (!ctx || !out_stats) return -1;
    std::memset(out_stats, 0, sizeof(*out_stats));
    out_stats->enabled = ctx->compiler_enabled ? 1 : 0;
    out_stats->mode = storm_3do_resolve_compiler_mode(ctx->compiler_mode);
    out_stats->simd_enabled = 1;
    out_stats->simd_frames_processed = ctx->simd_frames;
    out_stats->simd_rewind_blocks_scanned = ctx->simd_rewind_blocks;
    out_stats->zero_copy_frames = ctx->zero_copy_frames;
    out_stats->avg_frame_time_us = ctx->avg_frame_time_us;
    std::strncpy(out_stats->compiler_name, STORM_COMPILER_BRAND_NAME, sizeof(out_stats->compiler_name) - 1);
    std::strncpy(out_stats->core_name, "Opera 3DO", sizeof(out_stats->core_name) - 1);
    int hw = 0;
    std::strncpy(out_stats->simd_backend, storm_3do_b2_detect_simd(&hw), sizeof(out_stats->simd_backend) - 1);
    return 0;
}
int storm_3do_resolve_compiler_mode(int mode) {
    return (mode == STORM_COMPILER_AUTO)
        ? static_cast<int>(STORM_COMPILER_PERFORMANCE)
        : std::clamp(mode, 0, static_cast<int>(STORM_COMPILER_ULTRA));
}

int storm_3do_link_start(Storm3doContext* ctx, int mode, const char* host_ip, int port, int clock_port, const char* room_name) {
    return ctx ? ctx->multiplayer.start(nullptr, 0, ctx->rom_info.title, mode, host_ip, port, clock_port, room_name) : -1;
}
void storm_3do_link_stop(Storm3doContext* ctx) { if (ctx) ctx->multiplayer.stop(nullptr); }
int storm_3do_link_get_status(const Storm3doContext* ctx, Storm3doLinkStatus* out_status) {
    if (!ctx || !out_status) return -1;
    ctx->multiplayer.get_status(out_status);
    return 0;
}
int storm_3do_lan_discover(Storm3doLanRoom* out_rooms, int max_rooms, int timeout_ms) {
    return storm::MultiplayerManager::discover_lan(out_rooms, max_rooms, timeout_ms);
}
int storm_3do_printer_poll_image(Storm3doContext* ctx, uint32_t* dst, int max_px, int* out_w, int* out_h) {
    return ctx ? ctx->multiplayer.poll_printer_image(dst, max_px, out_w, out_h) : 0;
}

int storm_3do_set_hardcore_mode(Storm3doContext* ctx, int enabled) {
    if (!ctx) return -1;
    ctx->hardcore_mode = enabled != 0;
    if (ctx->hardcore_mode) ctx->rewind.reset();
    return 0;
}
int storm_3do_get_hardcore_mode(const Storm3doContext* ctx) { return (ctx && ctx->hardcore_mode) ? 1 : 0; }

int storm_3do_netplay_start_local(Storm3doContext* ctx, const char* game_title) {
    return (ctx && ctx->netplay.start_local_loopback("STORM 3DO", game_title ? game_title : "")) ? 0 : -1;
}
int storm_3do_netplay_start_lan_host(Storm3doContext* ctx, const char* game_title, const char* room_name, uint16_t tcp_port) {
    return (ctx && ctx->netplay.start_lan_host("STORM 3DO", game_title ? game_title : "", room_name ? room_name : "", tcp_port)) ? 0 : -1;
}
int storm_3do_netplay_start_lan_client(Storm3doContext* ctx, const char* host_ip, uint16_t tcp_port) {
    return (ctx && ctx->netplay.start_lan_client(host_ip ? host_ip : "127.0.0.1", tcp_port)) ? 0 : -1;
}
int storm_3do_netplay_start_internet(Storm3doContext* ctx, int mode, const char* room_code, int player_slot,
                                     const char* game_title, StormNetplayRelaySendCallback relay_cb, void* user_data) {
    if (!ctx) return -1;
    storm::StormNetplayTransport::RelaySendFn fn;
    if (relay_cb) {
        fn = [relay_cb, user_data](const std::string& rc, const storm::StormMpPacket& pkt) -> bool {
            return relay_cb(rc.c_str(), pkt.frame, pkt.channel, pkt.player_slot, pkt.flags,
                            pkt.payload.data(), static_cast<uint16_t>(pkt.payload.size()), user_data) == 0;
        };
    }
    return ctx->netplay.start_internet_room(mode, room_code ? room_code : "", player_slot, "STORM 3DO",
                                            game_title ? game_title : "", std::move(fn)) ? 0 : -1;
}
int storm_3do_netplay_discover_lan(StormNetplayLanRoom* out_rooms, int max_rooms, int timeout_ms) {
    if (!out_rooms || max_rooms <= 0) return 0;
    const auto rooms = storm::StormNetplayTransport::discover_lan_rooms(timeout_ms);
    const int n = std::min(max_rooms, static_cast<int>(rooms.size()));
    for (int i = 0; i < n; ++i) {
        std::memset(&out_rooms[i], 0, sizeof(StormNetplayLanRoom));
        std::strncpy(out_rooms[i].host_ip, rooms[i].host_ip.c_str(), sizeof(out_rooms[i].host_ip) - 1);
        out_rooms[i].port = rooms[i].port;
        std::strncpy(out_rooms[i].room_name, rooms[i].room_name.c_str(), sizeof(out_rooms[i].room_name) - 1);
        std::strncpy(out_rooms[i].emulator, rooms[i].emulator.c_str(), sizeof(out_rooms[i].emulator) - 1);
        std::strncpy(out_rooms[i].game_title, rooms[i].game_title.c_str(), sizeof(out_rooms[i].game_title) - 1);
        out_rooms[i].player_count = rooms[i].player_count;
    }
    return n;
}
int storm_3do_netplay_push_relay_packet(Storm3doContext* ctx, uint32_t frame, uint16_t channel, uint8_t player_slot,
                                        uint8_t flags, const uint8_t* payload, uint16_t payload_len) {
    if (!ctx) return -1;
    storm::StormMpPacket pkt;
    pkt.frame = frame;
    pkt.channel = channel;
    pkt.player_slot = player_slot;
    pkt.flags = flags;
    if (payload && payload_len > 0) pkt.payload.assign(payload, payload + payload_len);
    ctx->netplay.push_incoming_relay_packet(pkt);
    return 0;
}
int storm_3do_netplay_get_status(const Storm3doContext* ctx, StormNetplayStatus* out_status) {
    if (!ctx || !out_status) return -1;
    const storm::StormMpStatus st = ctx->netplay.get_status();
    std::memset(out_status, 0, sizeof(*out_status));
    out_status->mode = st.mode;
    out_status->active = st.active ? 1 : 0;
    out_status->connected = st.connected ? 1 : 0;
    out_status->player_slot = st.player_slot;
    out_status->player_count = st.player_count;
    out_status->ping_ms = st.ping_ms;
    out_status->tx_packets = st.tx_packets;
    out_status->rx_packets = st.rx_packets;
    std::strncpy(out_status->room_code, st.room_code.c_str(), sizeof(out_status->room_code) - 1);
    std::strncpy(out_status->status_text, st.status_text.c_str(), sizeof(out_status->status_text) - 1);
    return 0;
}
void storm_3do_netplay_stop(Storm3doContext* ctx) { if (ctx) ctx->netplay.stop(); }
int storm_3do_netplay_send_input(Storm3doContext* ctx, uint32_t frame, uint8_t player_slot, uint32_t pad_mask) {
    return (ctx && ctx->netplay.send_input_state(frame, player_slot, pad_mask)) ? 0 : -1;
}
int storm_3do_netplay_poll_input(Storm3doContext* ctx, uint32_t* out_frame, uint8_t* out_player_slot, uint32_t* out_pad_mask) {
    if (!ctx || !out_frame || !out_player_slot || !out_pad_mask) return 0;
    return ctx->netplay.poll_remote_input(*out_frame, *out_player_slot, *out_pad_mask) ? 1 : 0;
}
int storm_3do_netplay_pop_outbound_packet(Storm3doContext* ctx, uint32_t* out_frame, uint16_t* out_channel,
                                          uint8_t* out_player_slot, uint8_t* out_flags,
                                          uint8_t* out_payload, int max_payload_len) {
    if (!ctx) return 0;
    storm::StormMpPacket pkt;
    if (!ctx->netplay.pop_outbound_packet(pkt)) return 0;
    if (out_frame) *out_frame = pkt.frame;
    if (out_channel) *out_channel = pkt.channel;
    if (out_player_slot) *out_player_slot = pkt.player_slot;
    if (out_flags) *out_flags = pkt.flags;
    if (out_payload && max_payload_len > 0 && !pkt.payload.empty()) {
        const int n = std::min(max_payload_len, static_cast<int>(pkt.payload.size()));
        std::memcpy(out_payload, pkt.payload.data(), static_cast<size_t>(n));
        return n;
    }
    return 0;
}
int storm_3do_netplay_set_relay_info(Storm3doContext* ctx, int player_count, int ping_ms) {
    if (!ctx) return -1;
    ctx->netplay.set_relay_player_count(player_count, ping_ms);
    return 0;
}

const char* storm_3do_b2_detect_simd(int* out_hw_simd) {
    bool hw = false;
    const char* name = storm::StormCompiler::detect_simd_backend(&hw);
    if (out_hw_simd) *out_hw_simd = hw ? 1 : 0;
    return name;
}

void storm_3do_b2_swizzle_rgba_to_bgra(const uint32_t* src, uint32_t* dst, int count, int use_simd) {
    if (!src || !dst || count <= 0) return;
    storm::StormCompiler::swizzle_rgba_to_bgra(src, dst, count, use_simd != 0);
}

void storm_3do_b2_upscale_nearest(const uint32_t* src, int sw, int sh, int scale, uint32_t* dst, int dst_stride_px, int use_simd) {
    if (!src || !dst || sw <= 0 || sh <= 0 || scale <= 0) return;
    std::vector<uint32_t> scratch;
    storm::upscale_rgba_frame_to(src, sw, sh, scale, STORM_UPSCALE_NONE, dst, dst_stride_px, STORM_PIXEL_FORMAT_RGBA8888, use_simd != 0, scratch);
}

} // extern "C"
