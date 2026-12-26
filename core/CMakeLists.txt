cmake_minimum_required(VERSION 3.22)
project(storm_3do_core LANGUAGES C CXX)

# Portable sccache auto-detection for fast incremental rebuilds
if(NOT CMAKE_C_COMPILER_LAUNCHER)
    find_program(STORM_SCCACHE_EXE sccache)
    if(STORM_SCCACHE_EXE)
        set(CMAKE_C_COMPILER_LAUNCHER "${STORM_SCCACHE_EXE}")
        set(CMAKE_CXX_COMPILER_LAUNCHER "${STORM_SCCACHE_EXE}")
    endif()
endif()


set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_POSITION_INDEPENDENT_CODE ON)

if(MSVC)
    add_compile_options(/MP2 /wd4244 /wd4267 /wd4146 /wd4996 /wd4018 /wd4101 /wd4090)
    add_compile_definitions(_CRT_SECURE_NO_WARNINGS NOMINMAX WIN32_LEAN_AND_MEAN)
endif()

# ------------------------------------------------------------------------------
# 1. Opera (Panasonic 3DO Interactive Multiplayer) static library
# ------------------------------------------------------------------------------
set(OPERA_ROOT "${CMAKE_CURRENT_SOURCE_DIR}/third_party/opera")
set(OPERA_DIR "${OPERA_ROOT}/libopera")
set(OPERA_COMMON_DIR "${OPERA_ROOT}/libretro-common")

set(OPERA_SRC
    "${OPERA_ROOT}/cuefile.c"
    "${OPERA_ROOT}/libretro.c"
    "${OPERA_ROOT}/libretro_core_options.c"
    "${OPERA_ROOT}/opera_lr_nvram.c"
    "${OPERA_ROOT}/opera_lr_callbacks.c"
    "${OPERA_ROOT}/opera_lr_opts.c"
    "${OPERA_ROOT}/opera_lr_dsp.c"
    "${OPERA_ROOT}/lr_input.c"
    "${OPERA_ROOT}/lr_input_crosshair.c"
    "${OPERA_ROOT}/lr_input_descs.c"
    "${OPERA_ROOT}/retro_cdimage.c"
    "${OPERA_DIR}/prng16.c"
    "${OPERA_DIR}/prng32.c"
    "${OPERA_DIR}/opera_3do.c"
    "${OPERA_DIR}/opera_arm.c"
    "${OPERA_DIR}/opera_bios.c"
    "${OPERA_DIR}/opera_bitop.c"
    "${OPERA_DIR}/opera_cdrom.c"
    "${OPERA_DIR}/opera_clio.c"
    "${OPERA_DIR}/opera_clock.c"
    "${OPERA_DIR}/opera_diag_port.c"
    "${OPERA_DIR}/opera_dsp.c"
    "${OPERA_DIR}/opera_fixedpoint_math.c"
    "${OPERA_DIR}/opera_log.c"
    "${OPERA_DIR}/opera_madam.c"
    "${OPERA_DIR}/opera_mem.c"
    "${OPERA_DIR}/opera_nvram.c"
    "${OPERA_DIR}/opera_pbus.c"
    "${OPERA_DIR}/opera_region.c"
    "${OPERA_DIR}/opera_sport.c"
    "${OPERA_DIR}/opera_state.c"
    "${OPERA_DIR}/opera_vdlp.c"
    "${OPERA_DIR}/opera_xbus.c"
    "${OPERA_DIR}/opera_xbus_cdrom_plugin.c"
    "${OPERA_COMMON_DIR}/streams/file_stream.c"
    "${OPERA_COMMON_DIR}/streams/memory_stream.c"
    "${OPERA_COMMON_DIR}/streams/interface_stream.c"
    "${OPERA_COMMON_DIR}/encodings/encoding_utf.c"
    "${OPERA_COMMON_DIR}/encodings/encoding_crc32.c"
    "${OPERA_COMMON_DIR}/encodings/encoding_deflate.c"
    "${OPERA_COMMON_DIR}/features/features_cpu.c"
    "${OPERA_COMMON_DIR}/vfs/vfs_implementation.c"
    "${OPERA_COMMON_DIR}/compat/compat_strcasestr.c"
    "${OPERA_COMMON_DIR}/compat/compat_posix_string.c"
    "${OPERA_COMMON_DIR}/compat/compat_strl.c"
    "${OPERA_COMMON_DIR}/compat/compat_snprintf.c"
    "${OPERA_COMMON_DIR}/compat/fopen_utf8.c"
    "${OPERA_COMMON_DIR}/string/stdstring.c"
    "${OPERA_COMMON_DIR}/string/rstrtod.c"
    "${OPERA_COMMON_DIR}/file/file_path.c"
    "${OPERA_COMMON_DIR}/file/file_path_io.c"
    "${OPERA_COMMON_DIR}/file/retro_dirent.c"
    "${OPERA_COMMON_DIR}/lists/dir_list.c"
    "${OPERA_COMMON_DIR}/lists/string_list.c"
    "${OPERA_COMMON_DIR}/memmap/memalign.c"
    "${OPERA_COMMON_DIR}/time/rtime.c"
    "${OPERA_COMMON_DIR}/streams/chd_stream.c"
    "${OPERA_COMMON_DIR}/formats/chd/rchd.c"
    "${OPERA_COMMON_DIR}/encodings/encoding_huffman.c"
    "${OPERA_COMMON_DIR}/encodings/encoding_rzstd.c"
    "${OPERA_COMMON_DIR}/encodings/encoding_xxh64.c"
    "${OPERA_COMMON_DIR}/vfs/vfs_prefetch.c"
    "${OPERA_COMMON_DIR}/formats/7z/r7z_lzma.c"
    "${OPERA_COMMON_DIR}/formats/flac/rflac.c"
)

add_library(opera_core STATIC ${OPERA_SRC})
target_include_directories(opera_core
    PUBLIC "${OPERA_ROOT}" "${OPERA_DIR}" "${OPERA_COMMON_DIR}/include"
)
target_compile_definitions(opera_core PRIVATE
    HAVE_STDINT_H
    HAVE_STDLIB_H
    HAVE_CHD
    HAVE_RCHD
    HAVE_RCHD_DEFLATE
    HAVE_RCHD_LZMA
    HAVE_RCHD_FLAC
    HAVE_RCHD_ZSTD
    HAVE_RFLAC
    STATIC_LINKING
    __LIBRETRO__
)
if(MSVC)
    target_compile_definitions(opera_core PRIVATE INLINE=_inline)
    target_compile_options(opera_core PRIVATE /wd4200 /wd4018 /wd4244 /wd4267 /wd4146 /wd4996 /wd4090 /wd4311 /wd4101 $<$<NOT:$<CONFIG:Debug>>:/O2;/Oi;/Ot>)
else()
    target_compile_definitions(opera_core PRIVATE HAVE_SYS_PARAM_H INLINE=inline)
    target_compile_options(opera_core PRIVATE -std=gnu11 -Wno-unused-parameter -Wno-sign-compare -Wno-missing-field-initializers -Wno-pointer-sign $<$<NOT:$<CONFIG:Debug>>:-O3;-fno-math-errno;-fno-trapping-math;-fomit-frame-pointer>)
endif()

# ------------------------------------------------------------------------------
# 2. rcheevos static library (RetroAchievements hashing + runtime, RC_CONSOLE_3DO = 43)
# ------------------------------------------------------------------------------
file(GLOB_RECURSE RCHEEVOS_SRC
    "${CMAKE_CURRENT_SOURCE_DIR}/third_party/rcheevos/src/api/*.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/third_party/rcheevos/src/hash/*.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/third_party/rcheevos/src/runtime/*.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/third_party/rcheevos/src/util/*.c"
)
add_library(rcheevos STATIC ${RCHEEVOS_SRC})
target_include_directories(rcheevos
    PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/third_party/rcheevos/include"
    PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/third_party/rcheevos/src"
)
target_compile_definitions(rcheevos PRIVATE RC_HASH_NO_DISC RC_HASH_NO_ENCRYPTED)
if(MSVC)
    target_compile_options(rcheevos PRIVATE /wd4244 /wd4267 /wd4996 $<$<NOT:$<CONFIG:Debug>>:/O2;/Oi;/Ot>)
else()
    target_compile_options(rcheevos PRIVATE $<$<NOT:$<CONFIG:Debug>>:-O3;-fno-math-errno;-fno-trapping-math;-fomit-frame-pointer>)
endif()

# ------------------------------------------------------------------------------
# 3. Oboe & libadrenotools (Android only)
# ------------------------------------------------------------------------------
if(ANDROID)
    option(STORM_ENABLE_ADRENOTOOLS "Enable libadrenotools custom Vulkan driver loader on arm64-v8a" ON)
    add_subdirectory(third_party/oboe EXCLUDE_FROM_ALL)
    if(CMAKE_ANDROID_ARCH_ABI STREQUAL "arm64-v8a" AND STORM_ENABLE_ADRENOTOOLS)
        add_subdirectory(third_party/libadrenotools EXCLUDE_FROM_ALL)
    endif()
endif()

# ------------------------------------------------------------------------------
# 4. Unified storm_3do_core shared library
# ------------------------------------------------------------------------------
set(STORM_CORE_SRC
    src/storm_3do_core.cpp
    src/storm_compiler.cpp
    src/storm_palettes.cpp
    src/storm_color_lut.cpp
    src/storm_audio_dsp.cpp
    src/storm_rewind.cpp
    src/storm_patcher.cpp
    src/storm_cheats.cpp
    src/storm_upscaler.cpp
    src/storm_mem_search.cpp
    src/storm_multiplayer.cpp
    src/storm_ra_runtime.cpp
    src/storm_netplay_transport.cpp
)

if(ANDROID)
    list(APPEND STORM_CORE_SRC
        jni/storm_3do_jni.cpp
        jni/storm_oboe_audio.cpp
        jni/storm_librashader.cpp
        jni/storm_gles3_renderer.cpp
        jni/storm_vulkan_renderer.cpp
        jni/storm_adpf.cpp
        jni/storm_cpu_policy.cpp
    )
endif()

add_library(storm_3do_core SHARED ${STORM_CORE_SRC})
target_include_directories(storm_3do_core
    PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/include"
    PRIVATE
        "${CMAKE_CURRENT_SOURCE_DIR}/src"
        "${CMAKE_CURRENT_SOURCE_DIR}/jni"
        "${OPERA_ROOT}"
        "${OPERA_COMMON_DIR}/include"
        "${CMAKE_CURRENT_SOURCE_DIR}/third_party/rcheevos/include"
        "${CMAKE_CURRENT_SOURCE_DIR}/third_party/librashader"
)
target_compile_definitions(storm_3do_core PRIVATE STORM_3DO_EXPORTS)
if(MSVC)
    target_compile_options(storm_3do_core PRIVATE $<$<NOT:$<CONFIG:Debug>>:/O2;/Oi;/Ot;/Oy;/Gy>)
    target_link_options(storm_3do_core PRIVATE $<$<NOT:$<CONFIG:Debug>>:/OPT:REF;/OPT:ICF>)
else()
    target_compile_options(storm_3do_core PRIVATE $<$<NOT:$<CONFIG:Debug>>:-O3;-fno-math-errno;-fno-trapping-math;-fomit-frame-pointer;-funroll-loops;-ffunction-sections;-fdata-sections>)
    target_link_options(storm_3do_core PRIVATE $<$<NOT:$<CONFIG:Debug>>:-Wl,--gc-sections>)
    if(CMAKE_CXX_COMPILER_ID MATCHES "Clang")
        target_compile_options(storm_3do_core PRIVATE $<$<NOT:$<CONFIG:Debug>>:-fvectorize;-fslp-vectorize>)
    endif()
endif()
target_link_libraries(storm_3do_core PRIVATE opera_core rcheevos)

if(ANDROID)
    target_link_libraries(storm_3do_core PRIVATE oboe GLESv3 EGL android log z dl)
    target_link_options(storm_3do_core PRIVATE "-Wl,-z,max-page-size=16384")
    if(CMAKE_ANDROID_ARCH_ABI STREQUAL "arm64-v8a" AND STORM_ENABLE_ADRENOTOOLS)
        target_link_libraries(storm_3do_core PRIVATE adrenotools)
        target_compile_definitions(storm_3do_core PRIVATE STORM_HAS_ADRENOTOOLS=1 STORM_ENABLE_ADRENOTOOLS=1)
    endif()
elseif(WIN32)
    target_link_libraries(storm_3do_core PRIVATE ws2_32 shlwapi)
    set_target_properties(storm_3do_core PROPERTIES PREFIX "" OUTPUT_NAME "storm_3do_core")
endif()

# ------------------------------------------------------------------------------
# 5. Native smoke test executable (Desktop)
# ------------------------------------------------------------------------------
if(MSVC AND CMAKE_SIZEOF_VOID_P EQUAL 8 AND NOT CMAKE_SYSTEM_PROCESSOR MATCHES "ARM64|aarch64")
    set_source_files_properties("src/storm_compiler.cpp" "src/storm_upscaler.cpp" PROPERTIES COMPILE_OPTIONS "/arch:AVX2")
endif()

if(NOT ANDROID)
    add_executable(core_smoke_test tests/core_smoke_test.cpp)
    target_include_directories(core_smoke_test PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/include" "${CMAKE_CURRENT_SOURCE_DIR}/src")
    target_link_libraries(core_smoke_test PRIVATE storm_3do_core)
endif()
