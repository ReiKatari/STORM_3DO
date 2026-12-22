<p align="center"><img src="logo.png" width="220" alt="STORM 3DO Logo" /></p>
<h1 align="center">STORM 3DO</h1>
<img src="https://img.shields.io/badge/Platform-Panasonic%203DO%20%7C%20M2-00E5FF?style=flat-square" alt="Platform Panasonic 3DO M2" />
<img src="https://img.shields.io/badge/Core-Opera%20(FreeDO)-7C3AED?style=flat-square" alt="Core Opera FreeDO" />
<img src="https://img.shields.io/badge/Android-Kotlin%20%7C%20Jetpack%20Compose%20%7C%20API%2026%2B-3DDC84?style=flat-square" alt="Android Kotlin Jetpack Compose API 26+" />
<img src="https://img.shields.io/badge/Desktop-.NET%2010%20%7C%20Avalonia%20UI%20%7C%20SkiaSharp-8B5CF6?style=flat-square" alt="Desktop .NET 10 Avalonia UI SkiaSharp" />
<img src="https://img.shields.io/badge/Graphics-Vulkan%201.1%20%7C%20GLES%203.2%20%7C%20librashader-F97316?style=flat-square" alt="Graphics Vulkan 1.1 GLES 3.2 librashader" />
<img src="https://img.shields.io/badge/License-LGPL--2.1%20%2F%20FreeDO-22C55E?style=flat-square" alt="License LGPL-2.1 FreeDO" />

> Флагманский кроссплатформенный эмулятор Panasonic 3DO Interactive Multiplayer для Android и Windows x64 на базе STORM CORE (Opera / FreeDO) с поддержкой CHD, 20 3D-скинами, RetroAchievements и единой папкой хранения.

**Версия:** `1.0.5` | **GitHub:** [STORM_3DO](https://github.com/ReiKatari/STORM_3DO) | **Релизы:** [Релиз 1.0.5](https://github.com/ReiKatari/STORM_3DO/releases/tag/1.0.5) | **STORM GAMES WORLD:** [Страница программы](https://stormgamesworld.ru/programs?repo=STORM_3DO) | **Конфиденциальность:** [PRIVACY_POLICY.md](PRIVACY_POLICY.md) | **Лицензии:** [THIRD_PARTY_LICENSES.md](THIRD_PARTY_LICENSES.md)

## О проекте

**STORM 3DO** - это современный 100% бесплатный эмулятор с открытым исходным кодом (без рекламы, подписок и телеметрии) для **Panasonic 3DO Interactive Multiplayer** и семейства `3do_family` на **Android 8.0+ (API 26+)** и **Windows 10/11 (x64)**.

Приложение открывается в полноэкранном режиме без системных панелей и стартовой заставки, работает на нативном ядре **STORM CORE** на базе **Opera (`libretro/opera-libretro`)** с ускорителем **STORM COMPILER**, изолированным сканером образов `.chd/.iso/.cue/.bin`, источником обложек `The_3DO_Company_-_3DO`, **20 процедурными 3D-корпусами и безелами**, **RetroAchievements (`RC_CONSOLE_3DO = 43`)** и полной локализацией на 12 языков.

## Технологический стек

- **Ядро и компилятор**: C/C++20, Opera (libretro/opera-libretro), HAVE_CHD, STORM COMPILER (W^X JIT, SIMD)
- **Android**: Kotlin, Jetpack Compose, Android NDK 28, Google Oboe, Coil, libadrenotools
- **Windows x64**: .NET 10, Avalonia UI, SkiaSharp, WinMM Audio, STORM INSTALLER
- **Графика и шейдеры**: Vulkan 1.1, OpenGL ES 3.2, librashader (.glsl, .glslp, .slang, .slangp)
- **Онлайн и архивы**: RetroAchievements (rcheevos, RC_CONSOLE_3DO = 43), The_3DO_Company_-_3DO BoxArt, ZIP, 7Z
- **Сборка и качество**: CMake, Ninja, Gradle, MSVC, 317 правил EQ8 Ultra (E001-E317)

## Поддерживаемые платформы и форматы

| Платформа | ID SGW | Форматы | Статус и BIOS |
| --- | --- | --- | --- |
| **Panasonic 3DO Interactive Multiplayer** | `105` (`3do`) | `.chd`, `.iso`, `.cue`, `.bin` | Полная поддержка ядром Opera; BIOS: `panafz10.bin`, `panafz1.bin`, `goldstar.bin` |
| **Panasonic M2** | `215` (`panasonic_m2`) | `.chd`, `.iso`, `.cue`, `.bin` | Экспериментальный модульный слот (возвращает `-2` без падения) |
| **Konami M2** | `513` (`konami_m2`) | `.chd`, `.iso`, `.cue`, `.bin` | Экспериментальный модульный слот |
| **Atari 3DO Prototype** | `406` (`atari_3do_proto`) | `.chd`, `.iso`, `.cue`, `.bin` | Экспериментальный модульный слот |

| Файл релиза | Платформа | Описание |
| --- | --- | --- |
| `STORM_3DO_1.0.5.apk` | Android 8.0+ (`arm64-v8a`, `armeabi-v7a`, `x86_64`) | Подписанный APK с ядром Opera, 20 3D-скинами, `/storage/emulated/0/STORM 3DO/` и 12 языками |
| `STORM_3DO_1.0.5_Windows.zip` | Windows 10/11 (x64) | Портативная сборка `STORM 3DO.exe` + `storm_3do_core.dll` |
| `STORM_3DO_1.0.5_Setup.exe` | Windows 10/11 (x64) | Установщик `STORM INSTALLER` с подписью `STORM TEAM` и чистым удалением |

## Ключевые возможности

- **Нативное ядро `storm_3do_core` на базе Opera**: закреплённый коммит `ad9d717a44076282f059830ddf52f716bbd844d2`, нативное чтение CHD (`HAVE_CHD`), быстрый детерминированный ненулевой CRC32, строгий белый список расширений `.chd/.iso/.cue/.bin`, выравнивание `alignas(64)` и флаги `-O3` / `/O2 /Gy /OPT:REF /OPT:ICF`.
- **Графика, Vulkan и шейдеры**: Vulkan 1.1, OpenGL ES 3.2, пользовательские драйверы Qualcomm Adreno (`libadrenotools`), шейдеры RetroArch (`librashader`), режимы 3D-глубины и 7 калибровочных ТВ-таблиц с живым фоном.
- **20 3D-скинов и безелов**: по 5 аутентичных стилей для каждой из 4 платформ семейства на Android и Windows, импорт пользовательских PNG-безелов, проверенная геометрия кнопок без наложений (`OverlayGeometryBoundsTest`).
- **Быстрое сохранение/загрузка и перемотка**: мгновенные слоты (`F5` / `F8`), автосохранение, перемотка времени назад (Rewind) с переиспользуемым буфером без пер-кадровых аллокаций и строгие блокировки режима RetroAchievements **Hardcore**.
- **Аудио DSP и RetroAchievements**: низколатентный вывод через Google Oboe (Android) и WinMM (Windows), двухступенчатая стереопанорама Dual-Stage (якорь баса 140 Гц, псевдостерео >220 Гц, лимитер 0.85, кэш `std::exp`), официальная библиотека **rcheevos** (`RC_CONSOLE_3DO = 43`).
- **Единая папка хранения `/storage/emulated/0/STORM 3DO/` (E317)**: при наличии разрешения доступа к файлам создаются все 13 стандартных подпапок (`bios`, `saves`, `states`, `cheats`, `covers`, `screenshots`, `shaders`, `bezels`, `roms`, `logs`, `settings`, `drivers`, `cache`) с безопасным односторонним копированием существующих данных и откатом к Scoped Storage; драйверы Vulkan `.so` остаются в `filesDir/vulkan_drivers`.
- **Изолированные обложки, каталог SGW и 12 языков**: кэш `boxart_3do` без коллизий (`The_3DO_Company_-_3DO`), проверка `md5`, `crc`, `fileSizeBytes` и `chdSha1`, приоритет `/dl/<releaseId>`, безопасный диалог разрешений Android 13+, адаптивные `FlowRow`-раскладки и 12 языков (`ru`, `en`, `de`, `fr`, `es`, `it`, `pt`, `ja`, `zh`, `ko`, `hi`, `id`).

## Инструкция по использованию и горячие клавиши

### Быстрый старт (Android и Windows)
1. Поместите BIOS (`panafz10.bin`, `panafz1.bin` или `goldstar.bin`) в каталог `bios` приложения и запустите **STORM 3DO**.
2. Добавьте папку с образами (`.chd`, `.iso`, `.cue`, `.bin`) в **«Настройки -> Библиотека, обложки и бейджи -> Папки с ROM»** или загрузите игру через **STORM GAMES WORLD**.
3. Выберите 3D-скин, системный безел, шейдер RetroArch, раскладку кнопок и уровень стереопанорамы Dual-Stage в настройках или в меню паузы.

### Горячие клавиши (Windows)
- **Управление**: Стрелки / `WASD` (D-Pad), `Z` / `J` (B), `X` / `K` (A), `C` (C), `A` / `Q` (L), `S` / `E` (R), `Enter` (Play/Start), `Backspace` (Stop/Select), геймпады **XInput**.
- **`Ctrl+K`** - Быстрый поиск и запуск игры
- **`Esc`** - Открыть / закрыть меню паузы
- **`F5` / `F8`** - Быстрое сохранение / Быстрая загрузка
- **`Space`** - Ускорение эмуляции (Fast-Forward)
- **`R`** - Перемотка времени назад (Rewind)
- **`F11`** - Полноэкранный режим
- **`F12`** - Сохранить скриншот в PNG (`%APPDATA%\STORM_3DO\screenshots`)

## Сборка из исходного кода

### Требования
- **Android**: JDK 21, Android SDK Platform 36 (`compileSdk = 36`, `minSdk = 26`), Android NDK `28.0.13004108`, CMake `3.22.1+`, Ninja.
- **Windows x64**: Visual Studio 2022 / Insiders (MSVC), CMake, Ninja, Windows SDK 10.0, .NET 10 SDK (`10.0+`).

### Команды сборки
```bash
git clone https://github.com/ReiKatari/STORM_3DO.git
cd STORM_3DO

# 1. Нативное ядро (Windows x64, низконагруженная сборка)
cmake -S core -B core/build_win -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build core/build_win --parallel 4
./core/build_win/core_smoke_test.exe

# 2. Клиент Windows x64 (.NET 10 + Avalonia)
dotnet publish windows/src/Storm3do.Desktop/Storm3do.Desktop.csproj -c Release -r win-x64 --self-contained true -m:2

# 3. Релизная сборка Android APK (низконагруженная сборка)
./gradlew :app:assembleRelease --max-workers=2 -Dorg.gradle.priority=low
```

## Благодарности и открытые проекты (Credits)

Проект **STORM 3DO** создан благодаря ценному вкладу тестировщиков и выдающейся работе авторов открытых проектов:

- **[master1274 (4PDA)](https://4pda.to/forum/index.php?showuser=5042804)** - особая благодарность за тестирование, подробные отчёты об ошибках и предложения по улучшению интерфейса и производительности.
- **[Opera (`libretro/opera-libretro`)](https://github.com/libretro/opera-libretro)** (закреплённый коммит `ad9d717a44076282f059830ddf52f716bbd844d2`) - основное ядро эмуляции Panasonic 3DO Interactive Multiplayer на базе FreeDO (модифицированная лицензия GNU LGPL; правки `trapexit` - LGPL-2.1-or-later). Оригинальные авторы и участники: **Alexander Troosh**, **Maxim Grishin**, **Allen Wright**, **John Sammons**, **Felix Lazarev**, **Antonio SJ Musumeci (trapexit)**.
- **[RetroAchievements / rcheevos](https://github.com/RetroAchievements/rcheevos)** (**Jamiras** и сообщество RetroAchievements) - официальная C-библиотека хеширования образов, достижений (`RC_CONSOLE_3DO = 43`), таблиц лидеров, Rich Presence и режима **Hardcore** (лицензия MIT).
- **[librashader](https://github.com/SnowflakePowered/librashader)** (**Ronny Chan / SnowflakePowered**) - кросс-API движок шейдеров RetroArch `.slangp` для OpenGL ES 3 и Vulkan (MPL-2.0 / GPL-3.0).
- **[Google Oboe](https://github.com/google/oboe)** - библиотека низколатентного вывода аудио AAudio / OpenSL ES для Android (Apache-2.0).
- **[libadrenotools](https://github.com/bylaws/libadrenotools)** - загрузка пользовательских драйверов Vulkan Qualcomm Adreno на ARM64 Android (BSD-2-Clause).
- **[WatermelonDS](https://github.com/SapphireRhodonite/WatermelonDS)** (**SapphireRhodonite**) - референс визуальной дизайн-системы, структуры настроек, меню паузы, процедурных 3D-скинов и двойного зеркала обновлений.
- **[Avalonia UI](https://avaloniaui.net/)**, **[SkiaSharp](https://github.com/mono/SkiaSharp)**, **Jetpack Compose**, **Coil** и **[Libretro Thumbnails](https://github.com/libretro-thumbnails)** - UI-фреймворки, процедурный 2D/3D-рендеринг и база обложек игр.

## Лицензия, конфиденциальность и информация о бесплатности

**STORM 3DO** полностью бесплатен и распространяется с открытым исходным кодом: **0** рекламы, **0** платных версий и подписок, **0** встроенных покупок и **0** телеметрии. Коммерческое использование исходных кодов FreeDO требует предварительного согласия оригинальных правообладателей. Подробные условия и перечень компонентов доступны в файлах [LICENSE](LICENSE), [PRIVACY_POLICY.md](PRIVACY_POLICY.md), [THIRD_PARTY_LICENSES.md](THIRD_PARTY_LICENSES.md) и на портале [stormgamesworld.ru](https://stormgamesworld.ru/programs?repo=STORM_3DO).
