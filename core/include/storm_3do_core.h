#ifndef STORM_3DO_CORE_H
#define STORM_3DO_CORE_H

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#if defined(_WIN32)
  #if defined(STORM_3DO_STATIC)
    #define STORM_3DO_API
  #elif defined(STORM_3DO_EXPORTS)
    #define STORM_3DO_API __declspec(dllexport)
  #else
    #define STORM_3DO_API __declspec(dllimport)
  #endif
#else
  #define STORM_3DO_API __attribute__((visibility("default")))
#endif

#define STORM_3DO_VERSION_STRING "1.0.11"

/* Key bitmask */
enum {
    STORM_KEY_A      = 1u << 0,
    STORM_KEY_B      = 1u << 1,
    STORM_KEY_SELECT = 1u << 2,
    STORM_KEY_START  = 1u << 3,
    STORM_KEY_RIGHT  = 1u << 4,
    STORM_KEY_LEFT   = 1u << 5,
    STORM_KEY_UP     = 1u << 6,
    STORM_KEY_DOWN   = 1u << 7,
    STORM_KEY_R      = 1u << 8,
    STORM_KEY_L      = 1u << 9,
    STORM_KEY_C      = 1u << 10,
    STORM_KEY_POWER  = 1u << 11,
    STORM_KEY_SHAKE  = 1u << 12,
};

/* Platform identifiers */
enum {
    STORM_PLATFORM_NONE         = 0,
    STORM_PLATFORM_GB           = 1,
    STORM_PLATFORM_GBC          = 2,
    STORM_PLATFORM_GBA          = 3,
    STORM_PLATFORM_SGB          = 4,
    STORM_PLATFORM_POKEMON_MINI = 5,
};

/* Unified core routing (legacy aliases kept for C ABI binary compatibility) */
enum {
    STORM_CORE_UNIFIED  = 0,
    STORM_CORE_MGBA     = 0,
    STORM_CORE_SAMEBOY  = 1,
    STORM_CORE_POKEMINI = 2,
};

/* Game Boy hardware model override */
enum {
    STORM_GB_MODEL_AUTO = 0,
    STORM_GB_MODEL_DMG  = 1,
    STORM_GB_MODEL_MGB  = 2,
    STORM_GB_MODEL_SGB  = 3,
    STORM_GB_MODEL_SGB2 = 4,
    STORM_GB_MODEL_CGB  = 5,
    STORM_GB_MODEL_AGB  = 6,
};

/* Pixel output formats for storm_3do_copy_frame */
enum {
    STORM_PIXEL_FORMAT_RGBA8888 = 0,
    STORM_PIXEL_FORMAT_BGRA8888 = 1,
};

/* Color correction modes (SameBoy 7 modes + NBA GBA modes) */
enum {
    STORM_COLOR_CORRECTION_DISABLED        = 0,
    STORM_COLOR_CORRECTION_CORRECT_CURVES  = 1,
    STORM_COLOR_CORRECTION_MODERN_BALANCED = 2,
    STORM_COLOR_CORRECTION_MODERN_BOOST    = 3,
    STORM_COLOR_CORRECTION_REDUCE_CONTRAST = 4,
    STORM_COLOR_CORRECTION_LOW_CONTRAST    = 5,
    STORM_COLOR_CORRECTION_MODERN_ACCURATE = 6,
    STORM_COLOR_CORRECTION_GBA_AGB_AGS     = 7,
};

/* Video filter modes */
enum {
    STORM_VIDEO_FILTER_NEAREST        = 0,
    STORM_VIDEO_FILTER_BILINEAR       = 1,
    STORM_VIDEO_FILTER_LCD_GRID       = 2,
    STORM_VIDEO_FILTER_RGB_SUBPIXEL   = 3,
    STORM_VIDEO_FILTER_XBRZ_LITE      = 4,
    STORM_VIDEO_FILTER_CRT_SCANLINES  = 5,
    STORM_VIDEO_FILTER_SHARP_BILINEAR = 6,
    STORM_VIDEO_FILTER_FSR1           = 7,
    STORM_VIDEO_FILTER_FSR3           = 8,
};

/* FSR quality modes */
enum {
    STORM_FSR_QUALITY_QUALITY           = 0, /* 67% - 1.5x */
    STORM_FSR_QUALITY_BALANCED          = 1, /* 59% - 1.7x */
    STORM_FSR_QUALITY_PERFORMANCE       = 2, /* 50% - 2.0x */
    STORM_FSR_QUALITY_ULTRA_PERFORMANCE = 3, /* 33% - 3.0x */
};

/* Audio high-pass filter modes */
enum {
    STORM_AUDIO_HIGHPASS_OFF       = 0,
    STORM_AUDIO_HIGHPASS_ACCURATE  = 1,
    STORM_AUDIO_HIGHPASS_REMOVE_DC = 2,
};

/* Audio interpolation modes */
enum {
    STORM_AUDIO_INTERP_NEAREST = 0,
    STORM_AUDIO_INTERP_LINEAR  = 1,
    STORM_AUDIO_INTERP_HERMITE = 2,
};

/* Cartridge hardware capability flags */
enum {
    STORM_HW_RTC    = 1u << 0,
    STORM_HW_RUMBLE = 1u << 1,
    STORM_HW_SOLAR  = 1u << 2,
    STORM_HW_GYRO   = 1u << 3,
    STORM_HW_TILT   = 1u << 4,
    STORM_HW_SGB             = 1u << 5,
    STORM_HW_CGB             = 1u << 6,
    STORM_HW_SHOCK           = 1u << 7,
    STORM_HW_ANALOGUE_POCKET = 1u << 9,
};

/* Memory regions for storm_3do_read_memory */
enum {
    STORM_MEM_CART_ROM = 0,
    STORM_MEM_CART_RAM = 1,
    STORM_MEM_WRAM     = 2,
    STORM_MEM_IWRAM    = 3,
    STORM_MEM_EWRAM    = 4,
    STORM_MEM_VRAM     = 5,
    STORM_MEM_OAM      = 6,
    STORM_MEM_HRAM     = 7,
    STORM_MEM_IO       = 8,
    STORM_MEM_SYSTEM_BUS = 9,
};

/* Resolution upscale algorithms (1x..4x internal upscaling) */
enum {
    STORM_UPSCALE_NONE      = 0,
    STORM_UPSCALE_XBRZ      = 1,
    STORM_UPSCALE_SCALE_EPX = 2,
    STORM_UPSCALE_MMPX      = 3,
    STORM_UPSCALE_LCD_HD    = 4,
    STORM_UPSCALE_CRT_HD    = 5,
};

/* RAM Cheat Finder comparison operators */
enum {
    STORM_SEARCH_EQ        = 0,
    STORM_SEARCH_NEQ       = 1,
    STORM_SEARCH_GT        = 2,
    STORM_SEARCH_LT        = 3,
    STORM_SEARCH_CHANGED   = 4,
    STORM_SEARCH_UNCHANGED = 5,
    STORM_SEARCH_INCREASED = 6,
    STORM_SEARCH_DECREASED = 7,
};

#define STORM_CORE_BRAND_NAME     "STORM CORE"
#define STORM_COMPILER_BRAND_NAME "STORM COMPILER"

/* Device Optimization Profiles (1.2.0: old & new device tuning) */
enum {
    STORM_OPT_LITE          = 0, /* Old / low-RAM / 32-bit devices */
    STORM_OPT_BALANCED      = 1, /* Balanced default */
    STORM_OPT_PERFORMANCE   = 2, /* High performance modern devices */
    STORM_OPT_HIGH_ACCURACY = 3, /* Maximum cycle accuracy */
};

/* STORM COMPILER execution modes */
enum {
    STORM_COMPILER_OFF           = 0, /* Scalar fallback / idle optimization disabled */
    STORM_COMPILER_COMPATIBILITY = 0, /* Compatibility (Safe): scalar + safe timing */
    STORM_COMPILER_BALANCED      = 1, /* Balanced: SIMD + safe idle loop detect + FastMem */
    STORM_COMPILER_PERFORMANCE   = 2, /* Performance (Turbo): SIMD + idle loop skip + FastMem */
    STORM_COMPILER_MAXIMUM       = 3, /* Legacy alias for Ultra */
    STORM_COMPILER_ULTRA         = 3, /* Ultra (STORM COMPILER Max): A64 JIT + SIMD + zero-copy + PBO */
    STORM_COMPILER_AUTO          = 4, /* Auto (Adaptive): automatic device/RAM scaling */
};

/* Multiplayer & Link Cable Modes (1.2.0) */
enum {
    STORM_LINK_NONE            = 0,
    STORM_LINK_LAN_HOST        = 1, /* GB/GBC 2P Serial or GBA 2-4P Multi-SIO TCP Host + UDP Discovery */
    STORM_LINK_LAN_CLIENT      = 2, /* Connect to LAN/Wi-Fi Host by IP:Port */
    STORM_LINK_WIRELESS_HOST   = 3, /* GBA Wireless Adapter (AGB-015 RFU) Host over LAN */
    STORM_LINK_WIRELESS_CLIENT = 4, /* GBA Wireless Adapter (AGB-015 RFU) Client over LAN */
    STORM_LINK_IR_HOST         = 5, /* GBC Infrared Link Host over LAN */
    STORM_LINK_IR_CLIENT       = 6, /* GBC Infrared Link Client over LAN */
    STORM_LINK_DOLPHIN_JOYBUS  = 7, /* Dolphin Emulator GameCube <-> GBA JoyBus Link */
    STORM_LINK_GB_PRINTER      = 8, /* Game Boy Printer (captures RGBA sheet for PNG export) */
    STORM_LINK_LOCAL_LOOPBACK  = 9, /* Local loopback / dual-window link test */
};

typedef struct Storm3doContext Storm3doContext;

typedef struct Storm3doRomInfo {
    int      platform;
    char     title[64];
    char     game_code[16];
    char     maker[8];
    char     region[16];
    uint32_t crc32;
    char     md5[33];
    uint32_t rom_size;
    uint32_t hw_flags;
    char     active_core[16];
} Storm3doRomInfo;

typedef struct Storm3doAudioConfig {
    int   highpass_mode;
    int   interp_mode;
    float channel_volumes[6]; /* PSG1, PSG2, PSG3, PSG4, DMA_A, DMA_B */
    float master_volume;
    int   dynamic_rate_control;
    float drc_max_skew;
    int   target_sample_rate; /* default 48000 */
    int   audio_latency_ms;
    int   audio_stereo_panorama;
} Storm3doAudioConfig;

typedef struct Storm3doConfig {
    int      preferred_core_gb;
    int      preferred_core_gbc;
    int      preferred_core_gba;
    int      gb_model;
    int      sgb_borders;
    int      color_correction_mode;
    int      dmg_palette_index;       /* 0..27, or -1 for custom_dmg_palette */
    uint32_t custom_dmg_palette[4];   /* 0x00RRGGBB */
    int      lcd_ghosting;            /* 0..100 */
    int      video_filter;            /* 0..8 */
    int      audio_highpass_mode;     /* 0..2 */
    int      audio_interp_mode;       /* 0..2 */
    float    channel_volumes[6];      /* PSG1-4, DMA A, DMA B */
    float    master_volume;           /* 0.0..2.0 */
    int      run_ahead_frames;        /* 0..2 */
    int      rewind_enabled;          /* 0 or 1 */
    int      rewind_buffer_mb;        /* e.g. 16 */
    int      rewind_interval;         /* frames between snapshots (default 1) */
    char     bios_gb_path[512];
    char     bios_gbc_path[512];
    char     bios_gba_path[512];
    char     bios_sgb_path[512];
    int      skip_bios_intro;
    int      dynamic_rate_control;
    float    drc_max_skew;
    char     bios_min_path[512];
    int      pokemini_palette_index;
    int      audio_latency_ms;
    int      audio_stereo_panorama;
} Storm3doConfig;

typedef struct Storm3doLinkStatus {
    int  mode;
    int  connected;
    int  player_id;
    int  player_count;
    int  ping_ms;
    int  port;
    char room_name[64];
    char peer_info[128];
    char status_text[128];
} Storm3doLinkStatus;

typedef struct Storm3doLanRoom {
    char host_ip[64];
    int  port;
    int  mode;
    int  platform;
    int  player_count;
    int  max_players;
    char room_name[64];
    char game_title[64];
} Storm3doLanRoom;

/* Lifecycle */
STORM_3DO_API const char* storm_3do_version(void);
STORM_3DO_API Storm3doContext* storm_3do_create(void);
STORM_3DO_API void storm_3do_destroy(Storm3doContext* ctx);
STORM_3DO_API void storm_3do_reset(Storm3doContext* ctx);

/* Configuration */
STORM_3DO_API void storm_3do_get_default_config(Storm3doConfig* out_cfg);
STORM_3DO_API int storm_3do_set_config(Storm3doContext* ctx, const Storm3doConfig* cfg);
STORM_3DO_API int storm_3do_set_pokemini_config(Storm3doContext* ctx, const char* bios_min_path, int palette_index);
STORM_3DO_API int storm_3do_set_audio_config(Storm3doContext* ctx, const Storm3doAudioConfig* cfg);

/* ROM loading & inspection */
STORM_3DO_API int storm_3do_load_rom_file(Storm3doContext* ctx, const char* rom_path);
STORM_3DO_API int storm_3do_load_rom_buffer(Storm3doContext* ctx, const void* data, size_t size, const char* virtual_name);
STORM_3DO_API void storm_3do_unload_rom(Storm3doContext* ctx);
STORM_3DO_API int storm_3do_inspect_rom_file(const char* rom_path, Storm3doRomInfo* out_info);
STORM_3DO_API int storm_3do_inspect_rom_buffer(const void* data, size_t size, const char* virtual_name, Storm3doRomInfo* out_info);
STORM_3DO_API int storm_3do_get_rom_info(const Storm3doContext* ctx, Storm3doRomInfo* out_info);

/* IPS/UPS/BPS soft patching */
STORM_3DO_API int storm_3do_apply_patch_file(Storm3doContext* ctx, const char* patch_path);
STORM_3DO_API int storm_3do_apply_patch_buffer(const void* rom_data, size_t rom_size,
                                                 const void* patch_data, size_t patch_size,
                                                 uint8_t** out_patched, size_t* out_size);
STORM_3DO_API void storm_3do_free_buffer(void* ptr);

/* Execution */
STORM_3DO_API void storm_3do_set_keys(Storm3doContext* ctx, uint32_t mask);
STORM_3DO_API void storm_3do_set_player_keys(Storm3doContext* ctx, int port, uint32_t mask);
STORM_3DO_API int storm_3do_run_frame(Storm3doContext* ctx);
STORM_3DO_API void storm_3do_set_fast_forward(Storm3doContext* ctx, float mult);

/* Video */
STORM_3DO_API int storm_3do_get_video_info(const Storm3doContext* ctx, int* out_w, int* out_h, float* out_fps);
STORM_3DO_API int storm_3do_copy_frame(Storm3doContext* ctx, uint32_t* dst, int dst_stride_px, int pixel_format);
STORM_3DO_API int storm_3do_get_raw_frame_rgba(const Storm3doContext* ctx, const uint32_t** out_ptr, int* out_w, int* out_h);
STORM_3DO_API int storm_3do_copy_raw_frame_rgba(const Storm3doContext* ctx, uint32_t* dst, int max_pixels, int* out_w, int* out_h);

/* Audio */
STORM_3DO_API int storm_3do_read_audio(Storm3doContext* ctx, int16_t* dst_interleaved, int max_frames);
STORM_3DO_API void storm_3do_set_audio_buffer_level(Storm3doContext* ctx, float fill_ratio);
STORM_3DO_API void storm_3do_set_audio_latency_ms(Storm3doContext* ctx, int latency_ms);
STORM_3DO_API void storm_3do_set_audio_stereo_panorama(Storm3doContext* ctx, int level);
STORM_3DO_API void storm_3do_set_rewind_active(Storm3doContext* ctx, int active);
STORM_3DO_API void storm_3do_flush_rewind_audio(Storm3doContext* ctx);

/* Savestates & SRAM */
STORM_3DO_API int storm_3do_save_state_file(Storm3doContext* ctx, const char* path);
STORM_3DO_API int storm_3do_load_state_file(Storm3doContext* ctx, const char* path);
STORM_3DO_API int storm_3do_save_state_buffer(Storm3doContext* ctx, void* dst, size_t capacity, size_t* out_size);
STORM_3DO_API int storm_3do_load_state_buffer(Storm3doContext* ctx, const void* src, size_t size);
STORM_3DO_API int storm_3do_save_sram_file(Storm3doContext* ctx, const char* path);
STORM_3DO_API int storm_3do_load_sram_file(Storm3doContext* ctx, const char* path);
STORM_3DO_API int storm_3do_is_sram_dirty(const Storm3doContext* ctx);

/* Rewind */
STORM_3DO_API int storm_3do_rewind_step(Storm3doContext* ctx);
STORM_3DO_API int storm_3do_rewind_step_speed(Storm3doContext* ctx, float speed_mult);
STORM_3DO_API int storm_3do_rewind_available_frames(const Storm3doContext* ctx);

/* Sensors & Peripherals */
STORM_3DO_API void storm_3do_set_solar_lux(Storm3doContext* ctx, int lux_0_to_10);
STORM_3DO_API void storm_3do_set_tilt(Storm3doContext* ctx, float x, float y);
STORM_3DO_API void storm_3do_set_gyro(Storm3doContext* ctx, float z);
STORM_3DO_API float storm_3do_get_rumble(const Storm3doContext* ctx);
STORM_3DO_API void storm_3do_set_rtc(Storm3doContext* ctx, int use_host, int64_t epoch);

/* Multi-disc swap & Lightgun */
STORM_3DO_API int  storm_3do_swap_disc(Storm3doContext* ctx, const char* disc_path);
STORM_3DO_API int  storm_3do_get_disc_count(const Storm3doContext* ctx);
STORM_3DO_API int  storm_3do_set_disc_index(Storm3doContext* ctx, int index);
STORM_3DO_API void storm_3do_set_lightgun(Storm3doContext* ctx, float norm_x, float norm_y, int trigger, int offscreen);

/* Cheats */
STORM_3DO_API void storm_3do_cheats_clear(Storm3doContext* ctx);
STORM_3DO_API int storm_3do_cheat_add(Storm3doContext* ctx, const char* name, const char* code, int enabled);

/* Memory & RetroAchievements */
STORM_3DO_API size_t storm_3do_read_memory(const Storm3doContext* ctx, int region, uint32_t addr, uint8_t* dst, size_t len);
STORM_3DO_API int storm_3do_write_memory(Storm3doContext* ctx, int region, uint32_t addr, const uint8_t* src, size_t len);
STORM_3DO_API int storm_3do_compute_ra_hash(const char* rom_path, int platform, char* out_hash_33);
STORM_3DO_API int storm_3do_compute_ra_hash_buffer(const void* data, size_t size, int platform, char* out_hash_33);
STORM_3DO_API int storm_3do_get_loaded_ra_hash(const Storm3doContext* ctx, char* out_hash_33);

/* Resolution Upscaling & Performance (1.1.0) */
STORM_3DO_API void storm_3do_set_upscale(Storm3doContext* ctx, int scale_1_to_4, int upscale_mode);
STORM_3DO_API int storm_3do_get_upscaled_size(const Storm3doContext* ctx, int* out_w, int* out_h);
STORM_3DO_API int storm_3do_copy_upscaled_frame(Storm3doContext* ctx, uint32_t* dst, int dst_stride_px, int pixel_format, int* out_w, int* out_h);
STORM_3DO_API void storm_3do_set_performance(Storm3doContext* ctx, int cpu_overclock_pct, int frame_skip);

/* RAM Cheat Finder (1.1.0) */
STORM_3DO_API int storm_3do_mem_search_reset(Storm3doContext* ctx, int region, int value_size_bytes);
STORM_3DO_API int storm_3do_mem_search_filter(Storm3doContext* ctx, int cmp_op, uint32_t target_value);
STORM_3DO_API int storm_3do_mem_search_get_results(const Storm3doContext* ctx, uint32_t* out_addrs, uint32_t* out_vals, int max_count);

/* Device Optimization, STORM COMPILER Telemetry & Full Multiplayer (1.2.0 / 2.4.0) */
typedef struct Storm3doCompilerStats {
    int      enabled;
    int      mode;
    int      idle_opt_active;
    int      simd_enabled;
    uint64_t fastmem_hits;
    uint64_t fastmem_misses;
    uint64_t simd_frames_processed;
    uint64_t simd_rewind_blocks_scanned;
    uint64_t zero_copy_frames;
    double   avg_frame_time_us;
    char     compiler_name[32];
    char     core_name[32];
    char     simd_backend[32];
} Storm3doCompilerStats;

STORM_3DO_API void storm_3do_set_optimization_profile(Storm3doContext* ctx, int profile);
STORM_3DO_API void storm_3do_set_compiler_config(Storm3doContext* ctx, int enabled, int mode);
STORM_3DO_API int storm_3do_get_compiler_stats(const Storm3doContext* ctx, Storm3doCompilerStats* out_stats);
STORM_3DO_API int storm_3do_resolve_compiler_mode(int mode);
STORM_3DO_API int storm_3do_link_start(Storm3doContext* ctx, int mode, const char* host_ip, int port, int clock_port, const char* room_name);
STORM_3DO_API void storm_3do_link_stop(Storm3doContext* ctx);
STORM_3DO_API int storm_3do_link_get_status(const Storm3doContext* ctx, Storm3doLinkStatus* out_status);
STORM_3DO_API int storm_3do_lan_discover(Storm3doLanRoom* out_rooms, int max_rooms, int timeout_ms);
STORM_3DO_API int storm_3do_printer_poll_image(Storm3doContext* ctx, uint32_t* dst_rgba, int max_pixels, int* out_w, int* out_h);

/* Palette Info */
STORM_3DO_API int storm_3do_get_dmg_palette_count(void);
STORM_3DO_API const char* storm_3do_get_dmg_palette_name(int index);

/* RetroAchievements Hardcore Gatekeeper & Live Runtime (rcheevos 12.5.0) */
#define STORM_ERR_HARDCORE_BLOCKED (-10)

enum {
    STORM_RA_EVENT_NONE              = 0,
    STORM_RA_EVENT_ACH_TRIGGERED     = 1,
    STORM_RA_EVENT_ACH_PRIMED        = 2,
    STORM_RA_EVENT_ACH_UNPRIMED      = 3,
    STORM_RA_EVENT_ACH_MEASURED      = 4,
    STORM_RA_EVENT_LBOARD_STARTED    = 5,
    STORM_RA_EVENT_LBOARD_UPDATED    = 6,
    STORM_RA_EVENT_LBOARD_CANCELED   = 7,
    STORM_RA_EVENT_LBOARD_TRIGGERED  = 8,
    STORM_RA_EVENT_ACH_RESET         = 9,
};

typedef struct Storm3doRaEvent {
    int      type;      /* STORM_RA_EVENT_* */
    uint32_t id;        /* Achievement or Leaderboard ID */
    int32_t  value;     /* Current measured value or leaderboard score */
    int32_t  target;    /* Measured target (for STORM_RA_EVENT_ACH_MEASURED) */
    char     formatted[64]; /* Formatted measured or leaderboard score text */
} Storm3doRaEvent;

STORM_3DO_API int storm_3do_set_hardcore_mode(Storm3doContext* ctx, int enabled);
STORM_3DO_API int storm_3do_get_hardcore_mode(const Storm3doContext* ctx);

STORM_3DO_API void storm_3do_ra_reset(Storm3doContext* ctx);
STORM_3DO_API void storm_3do_ra_clear_all(Storm3doContext* ctx);
STORM_3DO_API int  storm_3do_ra_activate_achievement(Storm3doContext* ctx, uint32_t id, const char* memaddr);
STORM_3DO_API void storm_3do_ra_deactivate_achievement(Storm3doContext* ctx, uint32_t id);
STORM_3DO_API int  storm_3do_ra_activate_leaderboard(Storm3doContext* ctx, uint32_t id, const char* memaddr, const char* format);
STORM_3DO_API void storm_3do_ra_deactivate_leaderboard(Storm3doContext* ctx, uint32_t id);
STORM_3DO_API int  storm_3do_ra_activate_rich_presence(Storm3doContext* ctx, const char* script);
STORM_3DO_API int  storm_3do_ra_poll_event(Storm3doContext* ctx, Storm3doRaEvent* out_event);
STORM_3DO_API int  storm_3do_ra_get_rich_presence(Storm3doContext* ctx, char* out_buf, int buf_size);
STORM_3DO_API int  storm_3do_ra_get_achievement_measured(const Storm3doContext* ctx, uint32_t id, uint32_t* out_val, uint32_t* out_target);
STORM_3DO_API int  storm_3do_ra_get_achievement_state(const Storm3doContext* ctx, uint32_t id);

STORM_3DO_API int  storm_3do_ra_serialize_progress(const Storm3doContext* ctx, uint8_t* dst, int capacity);
STORM_3DO_API int  storm_3do_ra_deserialize_progress(Storm3doContext* ctx, const uint8_t* src, int size);

STORM_3DO_API int  storm_3do_ra_build_login_request(const char* username, const char* password, const char* api_token,
                                                      char* out_url, int url_cap, char* out_post, int post_cap);
STORM_3DO_API int  storm_3do_ra_build_start_session_request(const char* username, const char* api_token, uint32_t game_id,
                                                              const char* game_hash, int hardcore,
                                                              char* out_url, int url_cap, char* out_post, int post_cap);
STORM_3DO_API int  storm_3do_ra_build_award_request(const char* username, const char* api_token, uint32_t achievement_id,
                                                      int hardcore, const char* game_hash,
                                                      char* out_url, int url_cap, char* out_post, int post_cap);
STORM_3DO_API int  storm_3do_ra_build_lboard_request(const char* username, const char* api_token, uint32_t lboard_id,
                                                       int32_t score, const char* game_hash,
                                                       char* out_url, int url_cap, char* out_post, int post_cap);
STORM_3DO_API int  storm_3do_ra_build_ping_request(const char* username, const char* api_token, uint32_t game_id,
                                                     const char* rich_presence, const char* game_hash, int hardcore,
                                                     char* out_url, int url_cap, char* out_post, int post_cap);


/* Step B2 Unified Netplay (Local / LAN / Internet / Local-over-Internet) & SIMD */
enum {
    STORM_NETPLAY_MODE_NONE             = 0,
    STORM_NETPLAY_MODE_LOCAL            = 1,
    STORM_NETPLAY_MODE_LAN_HOST         = 2,
    STORM_NETPLAY_MODE_LAN_CLIENT       = 3,
    STORM_NETPLAY_MODE_INTERNET_HOST    = 4,
    STORM_NETPLAY_MODE_INTERNET_CLIENT  = 5,
    STORM_NETPLAY_MODE_LOCAL_NET_HOST   = 6,
    STORM_NETPLAY_MODE_LOCAL_NET_CLIENT = 7,
};

typedef struct StormNetplayStatus {
    int32_t  mode;
    int32_t  active;
    int32_t  connected;
    int32_t  player_slot;
    int32_t  player_count;
    int32_t  ping_ms;
    uint64_t tx_packets;
    uint64_t rx_packets;
    char     room_code[64];
    char     status_text[64];
} StormNetplayStatus;

typedef struct StormNetplayLanRoom {
    char     host_ip[64];
    uint16_t port;
    char     room_name[64];
    char     emulator[32];
    char     game_title[128];
    int32_t  player_count;
} StormNetplayLanRoom;

typedef int (*StormNetplayRelaySendCallback)(const char* room_code,
                                             uint32_t frame,
                                             uint16_t channel,
                                             uint8_t player_slot,
                                             uint8_t flags,
                                             const uint8_t* payload,
                                             uint16_t payload_len,
                                             void* user_data);

STORM_3DO_API int  storm_3do_netplay_start_local(Storm3doContext* ctx, const char* game_title);
STORM_3DO_API int  storm_3do_netplay_start_lan_host(Storm3doContext* ctx, const char* game_title, const char* room_name, uint16_t tcp_port);
STORM_3DO_API int  storm_3do_netplay_start_lan_client(Storm3doContext* ctx, const char* host_ip, uint16_t tcp_port);
STORM_3DO_API int  storm_3do_netplay_start_internet(Storm3doContext* ctx, int mode, const char* room_code, int player_slot,
                                        const char* game_title, StormNetplayRelaySendCallback relay_cb, void* user_data);
STORM_3DO_API int  storm_3do_netplay_discover_lan(StormNetplayLanRoom* out_rooms, int max_rooms, int timeout_ms);
STORM_3DO_API int  storm_3do_netplay_push_relay_packet(Storm3doContext* ctx, uint32_t frame, uint16_t channel, uint8_t player_slot,
                                           uint8_t flags, const uint8_t* payload, uint16_t payload_len);
STORM_3DO_API int  storm_3do_netplay_get_status(const Storm3doContext* ctx, StormNetplayStatus* out_status);
STORM_3DO_API void storm_3do_netplay_stop(Storm3doContext* ctx);
STORM_3DO_API int  storm_3do_netplay_send_input(Storm3doContext* ctx, uint32_t frame, uint8_t player_slot, uint32_t pad_mask);
STORM_3DO_API int  storm_3do_netplay_poll_input(Storm3doContext* ctx, uint32_t* out_frame, uint8_t* out_player_slot, uint32_t* out_pad_mask);
STORM_3DO_API int  storm_3do_netplay_pop_outbound_packet(Storm3doContext* ctx, uint32_t* out_frame, uint16_t* out_channel,
                                                  uint8_t* out_player_slot, uint8_t* out_flags,
                                                  uint8_t* out_payload, int max_payload_len);
STORM_3DO_API int  storm_3do_netplay_set_relay_info(Storm3doContext* ctx, int player_count, int ping_ms);

STORM_3DO_API const char* storm_3do_b2_detect_simd(int* out_hw_simd);
STORM_3DO_API void storm_3do_b2_swizzle_rgba_to_bgra(const uint32_t* src, uint32_t* dst, int count, int use_simd);
STORM_3DO_API void storm_3do_b2_upscale_nearest(const uint32_t* src, int sw, int sh, int scale, uint32_t* dst, int dst_stride_px, int use_simd);

#ifdef __cplusplus
}
#endif

#endif /* STORM_3DO_CORE_H */
