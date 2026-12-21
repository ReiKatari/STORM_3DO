# Third-Party Licenses - STORM 3DO

STORM 3DO uses the following pinned open-source components (E303 accurate attribution):

## 1. Opera (libretro/opera-libretro) - Panasonic 3DO Interactive Multiplayer Core
- Repository: `https://github.com/libretro/opera-libretro`
- Vendored path: `core/third_party/opera`
- Pinned commit: `ad9d717a44076282f059830ddf52f716bbd844d2`
- License: Modified GNU LGPL (inherited FreeDO license notice); contributions by Antonio SJ Musumeci (trapexit) are licensed under LGPL-2.1-or-later.
- Original authors and credits (required by FreeDO license terms for non-commercial use):
  - Alexander Troosh
  - Maxim Grishin
  - Allen Wright
  - John Sammons
  - Felix Lazarev
  - Antonio SJ Musumeci (trapexit)
- Note: Commercial use of FreeDO-derived sources requires prior approval of the original FreeDO owners.

## 2. rcheevos (RetroAchievements)
- Vendored path: `core/third_party/rcheevos`
- License: MIT License (Copyright RetroAchievements)
- Used for RetroAchievements runtime evaluation (`RC_CONSOLE_3DO = 43`).

## 3. Oboe (Google)
- Vendored path: `core/third_party/oboe`
- License: Apache License 2.0
- Used for low-latency Android audio output.

## 4. libadrenotools
- Vendored path: `core/third_party/libadrenotools`
- License: BSD 2-Clause License
- Used for custom Adreno Vulkan driver loading on ARM64 Android.

## 5. librashader
- Vendored path: `core/third_party/librashader`
- License: MPL-2.0 / GPL-3.0 (per upstream shader pipeline licensing)
- Used for slang shader preset pipeline integration.

## 6. Avalonia UI / SkiaSharp
- Used by the Windows desktop client (`windows/src/Storm3do.UI`) under MIT License.
