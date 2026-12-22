#include "StormAudioStereoPanorama.hpp"
#include "storm_3do_core.h"
#include <cmath>
#include <cstdio>
#include <vector>
#include <cstring>

static bool test_stereo_panorama_e319_dsp() {
    const int levels[] = {0, 1, 3, 6, 12};
    double seps[5] = {};
    constexpr size_t kFrames = 512;
    std::vector<int16_t> base(kFrames * 2, 0);
    for (size_t i = 0; i < kFrames; ++i) {
        const double s = 12000.0 * std::sin(2.0 * 3.14159265358979323846 * 880.0 * static_cast<double>(i) / 48000.0);
        const int16_t v = static_cast<int16_t>(s);
        base[i * 2] = v;
        base[i * 2 + 1] = v;
    }
    for (int li = 0; li < 5; ++li) {
        std::vector<int16_t> buf = base;
        storm::audio::StormStereoPanoramaState st;
        storm::audio::storm_apply_stereo_panorama_s16(buf.data(), kFrames, levels[li], st, 48000.0f, true);
        if (levels[li] == 0 && buf != base) {
            std::fprintf(stderr, "FAIL: E319 stereo panorama L0 not bit-exact\n");
            return false;
        }
        double acc = 0.0;
        for (size_t i = 0; i < kFrames; ++i) {
            const double d = static_cast<double>(buf[i * 2]) - static_cast<double>(buf[i * 2 + 1]);
            acc += std::fabs(d);
        }
        seps[li] = acc / static_cast<double>(kFrames);
    }
    if (!(seps[0] == 0.0 && seps[1] > 0.0 && seps[1] < seps[2] && seps[2] < seps[3] && seps[3] < seps[4])) {
        std::fprintf(stderr, "FAIL: E319 separation not monotonic: %.1f %.1f %.1f %.1f %.1f\n",
                     seps[0], seps[1], seps[2], seps[3], seps[4]);
        return false;
    }
    std::printf("[PASS] E319 Stereo Panorama dual-tap Haas (sep: L1=%.0f < L3=%.0f < L6=%.0f < L12=%.0f)\n",
                seps[1], seps[2], seps[3], seps[4]);
    return true;
}


#include <filesystem>

static bool test_real_3do_chd_boot() {
    namespace fs = std::filesystem;
    const char* chd_path = R"(Q:\CONSOLES\Panasonic 3DO Interactive Multiplayer\GAMES\Doctor Hauzer (1994) [JP] [MOD - M. RUS] (1.0 - 82D378F1) (1G+1M).chd)";
    const char* bios_path = R"(N:\RetroArch\system\panafz10.bin)";
    if (!fs::is_regular_file(chd_path) || !fs::is_regular_file(bios_path)) {
        std::printf("[SKIP] Real 3DO CHD/BIOS not present on host\n");
        return true;
    }
    Storm3doContext* ctx = storm_3do_create();
    if (!ctx) return false;
    Storm3doConfig cfg{};
    storm_3do_get_default_config(&cfg);
    std::strncpy(cfg.bios_gb_path, bios_path, sizeof(cfg.bios_gb_path) - 1);
    if (storm_3do_set_config(ctx, &cfg) != 0) {
        storm_3do_destroy(ctx);
        return false;
    }
    if (storm_3do_load_rom_file(ctx, chd_path) != 0) {
        std::fprintf(stderr, "FAIL: real 3DO CHD load failed\n");
        storm_3do_destroy(ctx);
        return false;
    }
    for (int i = 0; i < 5; ++i) {
        if (storm_3do_run_frame(ctx) != 0) {
            std::fprintf(stderr, "FAIL: storm_3do_run_frame failed at frame %d\n", i);
            storm_3do_destroy(ctx);
            return false;
        }
    }
    // E328: Exercise full 3DO controller bitmask (A, B, C, L, R, P/START, X/SELECT) and E331 multi-line cheat split
    storm_3do_set_player_keys(ctx, 0, STORM_KEY_A | STORM_KEY_START);
    for (int i = 0; i < 2; ++i) {
        if (storm_3do_run_frame(ctx) != 0) {
            std::fprintf(stderr, "FAIL: storm_3do_run_frame failed with A|START pressed\n");
            storm_3do_destroy(ctx);
            return false;
        }
    }
    storm_3do_set_keys(ctx, STORM_KEY_B | STORM_KEY_C | STORM_KEY_L | STORM_KEY_R | STORM_KEY_SELECT);
    for (int i = 0; i < 2; ++i) {
        if (storm_3do_run_frame(ctx) != 0) {
            std::fprintf(stderr, "FAIL: storm_3do_run_frame failed with B|C|L|R|SELECT pressed\n");
            storm_3do_destroy(ctx);
            return false;
        }
    }
    storm_3do_set_keys(ctx, 0);
    if (storm_3do_cheat_add(ctx, "MultiLine", "00000000 0000\r\n11111111 1111\n   \n", 1) != 0) {
        std::fprintf(stderr, "FAIL: storm_3do_cheat_add multi-line failed\n");
        storm_3do_destroy(ctx);
        return false;
    }
    storm_3do_cheats_clear(ctx);
    int w = 0, h = 0;
    float fps = 0.0f;
    storm_3do_get_video_info(ctx, &w, &h, &fps);
    if (w < 320 || h < 240) {
        std::fprintf(stderr, "FAIL: unexpected 3DO frame dims %dx%d\n", w, h);
        storm_3do_destroy(ctx);
        return false;
    }
    const std::string state_path = (fs::temp_directory_path() / "storm_3do_smoke_test.ss").string();
    const int sv = storm_3do_save_state_file(ctx, state_path.c_str());
    const int ld = (sv == 0) ? storm_3do_load_state_file(ctx, state_path.c_str()) : -1;
    std::error_code ec;
    fs::remove(state_path, ec);
    storm_3do_destroy(ctx);
    if (sv != 0 || ld != 0) {
        std::fprintf(stderr, "FAIL: real 3DO state save/load failed sv=%d ld=%d\n", sv, ld);
        return false;
    }
    std::printf("[PASS] Real 3DO CHD boot + 5 frames + save/load (%dx%d @ %.2f Hz)\n", w, h, fps);
    return true;
}

int main() {
    const char* ver = storm_3do_version();
    if (!ver || std::strcmp(ver, "1.0.5") != 0) {
        std::fprintf(stderr, "FAIL: unexpected version: %s\n", ver ? ver : "(null)");
        return 1;
    }

    Storm3doContext* ctx = storm_3do_create();
    if (!ctx) {
        std::fprintf(stderr, "FAIL: storm_3do_create returned null\n");
        return 1;
    }

    Storm3doConfig cfg{};
    storm_3do_get_default_config(&cfg);
    if (storm_3do_set_config(ctx, &cfg) != 0) {
        std::fprintf(stderr, "FAIL: storm_3do_set_config failed\n");
        storm_3do_destroy(ctx);
        return 1;
    }

    // Verify M2 / prototype slot fails gracefully with -2 instead of crashing.
    const unsigned char dummy[16] = {};
    if (storm_3do_load_rom_buffer(ctx, dummy, sizeof(dummy), "test_panasonic_m2.m2") != -2) {
        std::fprintf(stderr, "FAIL: M2 stub did not return -2\n");
        storm_3do_destroy(ctx);
        return 1;
    }

    Storm3doCompilerStats stats{};
    if (storm_3do_get_compiler_stats(ctx, &stats) != 0 || std::strcmp(stats.core_name, "Opera 3DO") != 0) {
        std::fprintf(stderr, "FAIL: compiler stats core_name=%s\n", stats.core_name);
        storm_3do_destroy(ctx);
        return 1;
    }

    storm_3do_destroy(ctx);
    std::printf("PASS: STORM 3DO core_smoke_test (%s)\n", ver);
    if (!test_stereo_panorama_e319_dsp()) return 1;
    if (!test_real_3do_chd_boot()) return 1;
    return 0;
}
