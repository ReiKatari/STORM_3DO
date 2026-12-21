#include "storm_3do_core.h"
#include <cstdio>
#include <cstring>

int main() {
    const char* ver = storm_3do_version();
    if (!ver || std::strcmp(ver, "1.0.2") != 0) {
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
    return 0;
}
