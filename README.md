<p align="center">
  <img src="logo.png" width="220" alt="STORM 3DO Logo" />
</p>

<h1 align="center">STORM 3DO</h1>

<p align="center">
  <strong>Флагманский кроссплатформенный эмулятор Panasonic 3DO Interactive Multiplayer для Android и Windows x64 (единое оптимизированное ядро STORM CORE на базе Opera + STORM COMPILER + Vulkan 1.1 + RetroArch librashader + 20 аутентичных 3D-скинов и безелов + RetroAchievements + каталог STORM GAMES WORLD + интерфейс Watermelon / AuroraFluid)</strong><br />
  Версия <code>1.0.2</code> | Платформы: <code>Android (arm64-v8a, armeabi-v7a, x86_64)</code> и <code>Windows x64</code>
</p>

<p align="center">
  <a href="https://github.com/ReiKatari/STORM_3DO">GitHub Repository</a> -
  <a href="https://github.com/ReiKatari/STORM_3DO/releases/tag/1.0.2">Релиз STORM 3DO 1.0.2</a> -
  <a href="https://stormgamesworld.ru/programs?repo=STORM_3DO">Страница на STORM GAMES WORLD</a> -
  <a href="PRIVACY_POLICY.md">Политика конфиденциальности (Privacy Policy)</a> -
  <a href="THIRD_PARTY_LICENSES.md">Лицензии и компоненты (Third-Party Licenses)</a>
</p>

---

## О проекте

**STORM 3DO** - это современный 100% бесплатный эмулятор с открытым исходным кодом (без рекламы, без платных подписок и без телеметрии) для **Panasonic 3DO Interactive Multiplayer** и семейства `3do_family` на **Android 8.0+ (API 26+)** и **Windows 10/11 (x64)**.

Проект выполнен в фирменном визуальном стиле экосистемы **STORM** (единая дизайн-система **Watermelon** на Android и **AuroraFluid** на Windows), открывается мгновенно в полноэкранном режиме без системных панелей и стартовой заставки, работает на нативном ядре **STORM CORE** на базе **Opera (`libretro/opera-libretro`)** с ускорителем **STORM COMPILER**, поддержкой **Vulkan 1.1 / OpenGL ES 3.2**, **шейдеров RetroArch (`.glsl` / `.glslp` / `.slang` / `.slangp`)**, **20 процедурных 3D-корпусов и 20 системных безелов**, **7 аутентичных калибровочных ТВ-таблиц и режима живого фона**, **двухступенчатой стереопанорамы DSP**, **достижений RetroAchievements (`RC_CONSOLE_3DO = 43`)** и полной 12-язычной локализации.

---

## Что нового в версии 1.0.2

- **Исправлен заголовок бренда (`STORM 3DO` вместо `STORM THREEDO`)** на Android и Windows и заменена мини-иконка заголовка / пустой библиотеки на фирменный логотип `storm_3do_logo.png`.
- **Изолирован сканер игр и автопоиск папок:** на Android, Windows и в нативном ядре `storm_3do_core` принимаются только форматы 3DO (`.chd`, `.iso`, `.cue`, `.bin` и архивы с ними); исключены чужие расширения и папки портативных систем, добавлена автоочистка устаревшего кэша при обновлении.
- **Исправлены обложки игр:** добавлен быстрый ненулевой CRC32 в нативном ядре, устранён конфликт ключей кэша при `crc32 = 0`, источник обложек переведён на `The_3DO_Company_-_3DO` с изолированным кэшем `boxart_3do`.

## Что нового в версии 1.0.1

- **Уникальная неоновая иконка без границ (E020):** заменена на фирменную уникальную иконку **STORM 3DO** в едином стиле экосистемы STORM (`logo.png`, Android Adaptive Icon `mipmap-anydpi-v26`, legacy/round и Windows x64 `AppIcon.ico`).
- **Полный русский `README.md` и раздел благодарностей (E022):** добавлено полное описание проекта, поддерживаемых платформ и форматов, горячих клавиш, команд сборки, ссылок на политику конфиденциальности и лицензии, а также полные благодарности авторам открытых проектов и тестировщикам.
- **Полный паритет Block 24 (E309-E316, 316 правил EQ8 Ultra):** единая 12-язычная терминология без сокращений (`Выключено` вместо сокращений), перенос строк `FlowRow` и сетки вместо горизонтальных скроллов, проверенная геометрия кнопок без наложений (`OverlayGeometryBoundsTest`), выравнивание `alignas(64)` и устранение атомарной конкуренции в `FastMemCache`, релизные флаги `/Gy /OPT:REF /OPT:ICF` и `--gc-sections`, кэширование коэффициентов `std::exp` в стереопанораме Dual-Stage и тест паритета `StormCompilerParityTest`.

## Что нового в версии 1.0.0

- **Первый релиз STORM 3DO на базе ядра Opera:** поддержка образов `.chd`, `.iso`, `.cue`, `.bin` и файлов BIOS `panafz10.bin` (рекомендуется), `panafz1.bin` и `goldstar.bin`.
- **Семейство `3do_family` и каталог STORM GAMES WORLD:** поддержка Panasonic 3DO (ID `105`), модульные экспериментальные слоты Panasonic M2 (ID `215`), Konami M2 (ID `513`) и Atari 3DO Prototype (ID `406`), проверка `md5`, `crc`, `fileSizeBytes` и `chdSha1`, приоритет прямых загрузок `/dl/<releaseId>`.
- **Аудио DSP и ТВ-калибровка:** двухступенчатая стереопанорама (Выключено / 1-12, якорь баса 140 Гц, псевдостерео-декоррелятор >220 Гц, мягкий лимитер 0.85), 7 калибровочных ТВ-таблиц (включая RCA Indian Head) и белый шум CRT, безопасный диалог доступа к хранилищу на Android 13+.

---

## Поддерживаемые платформы, форматы и BIOS

| Платформа | Идентификатор SGW | Форматы | Статус и BIOS |
| --- | --- | --- | --- |
| **Panasonic 3DO Interactive Multiplayer** | `105` (`3do`) | `.chd`, `.iso`, `.cue`, `.bin` | Полная поддержка ядром Opera; BIOS: `panafz10.bin`, `panafz1.bin`, `goldstar.bin` |
| **Panasonic M2** | `215` (`panasonic_m2`) | `.chd`, `.iso`, `.cue`, `.bin` | Экспериментальный модульный слот (корректно возвращает `-2` без падения) |
| **Konami M2** | `513` (`konami_m2`) | `.chd`, `.iso`, `.cue`, `.bin` | Экспериментальный модульный слот |
| **Atari 3DO Prototype** | `406` (`atari_3do_proto`) | `.chd`, `.iso`, `.cue`, `.bin` | Экспериментальный модульный слот |

---

## Ключевые особенности и архитектура

### 1. Нативное ядро `storm_3do_core` на базе Opera
- **Точный libretro-хост Opera (`ad9d717a44076282f059830ddf52f716bbd844d2`)**: нативное чтение сжатых образов **CHD** (`HAVE_CHD`), `.iso`, `.cue` и `.bin`, оптимизации `STORM COMPILER` (`-O3` / `/O2 /Gy /OPT:REF /OPT:ICF`, `--gc-sections`, W^X JIT, `alignas(64)`).
- **Графика и шейдеры**: Vulkan 1.1, OpenGL ES 3.2, пользовательские драйверы Qualcomm Adreno (`libadrenotools`), многопроходные шейдеры RetroArch (`.glsl` / `.glslp` / `.slang` / `.slangp` через `librashader`), режимы 3D-глубины и 7 калибровочных ТВ-таблиц с живым фоном.
- **Звук и RetroAchievements**: низколатентный вывод через **Google Oboe** (Android) и WinMM (Windows), двухступенчатая стереопанорама Dual-Stage (с кэшированием коэффициентов `std::exp`), перемотка назад с переиспользуемым буфером без пер-кадровых аллокаций, официальная библиотека **rcheevos** (`RC_CONSOLE_3DO = 43`, режимы Softcore и Hardcore).

### 2. Визуальная экосистема, 3D-скины и 12 языков
- **20 аутентичных 3D-скинов и 20 системных безелов** (по 5 стилей для `3do`, `panasonic_m2`, `konami_m2`, `atari_3do_proto` на Android и Windows) с импортом пользовательских PNG-безелов.
- **Единый интерфейс Watermelon / AuroraFluid**: 100% локализация на 12 языков (`ru`, `en`, `de`, `fr`, `es`, `it`, `pt`, `ja`, `zh`, `ko`, `hi`, `id`), ноль сокращений, адаптивные `FlowRow`-раскладки без горизонтальной прокрутки и живое переключение языка на Windows.

---

## Релиз 1.0.2

| Файл релиза | Назначение | Ключевые возможности |
| --- | --- | --- |
| `STORM_3DO_1.0.2.apk` | Подписанная универсальная сборка для Android 8.0+ (`arm64-v8a`, `armeabi-v7a`, `x86_64`) | Уникальная неоновая иконка, полный русский `README.md`, ядро Opera (`HAVE_CHD`), 20 3D-скинов и безелов, RetroAchievements `RC_CONSOLE_3DO = 43`, каталог **STORM GAMES WORLD** и 12 языков |
| `STORM_3DO_1.0.2_Windows.zip` | Портативная сборка для Windows 10/11 (x64) | Автономный `STORM 3DO.exe` + `storm_3do_core.dll`, единые настройки видео/звука/Dual-Stage DSP, ТВ-калибровка и живой фон, каталог **STORM GAMES WORLD** и 12 языков |
| `STORM_3DO_1.0.2_Setup.exe` | Установщик для Windows 10/11 (x64) | Эталонный `STORM INSTALLER` (12 языков, 9 тем, 13 акцентов, Standard/Portable, Drag-and-Drop, подпись `STORM TEAM`), регистрация в Windows и чистое удаление |

---

## Инструкция по использованию и горячие клавиши

### Быстрый старт (Android и Windows)
1. Поместите BIOS (`panafz10.bin`, `panafz1.bin` или `goldstar.bin`) в каталог BIOS приложения и запустите **STORM 3DO**.
2. Добавьте папку с образами игр (`.chd`, `.iso`, `.cue`, `.bin`) в **«Настройки -> Библиотека, обложки и бейджи -> Папки с ROM»** или загрузите образ из каталога **STORM GAMES WORLD**.
3. Выберите 3D-скин, системный безел, шейдер RetroArch, раскладку кнопок и уровень стереопанорамы Dual-Stage в настройках или в меню паузы.
4. Для переназначения геймпада и клавиатуры откройте **«Настройки -> Управление, экраны и 3D-скины -> Физический геймпад и клавиши»**.

### Горячие клавиши (Windows)
- **Управление**: Стрелки / `WASD` (D-Pad), `Z` / `J` (B), `X` / `K` (A), `C` (C), `A` / `Q` (L), `S` / `E` (R), `Enter` (Play/Start), `Backspace` (Stop/Select) + геймпады **XInput**.
- **`Ctrl+K`** - Быстрый поиск и запуск игры
- **`Esc`** - Открыть / закрыть меню паузы
- **`F5` / `F8`** - Быстрое сохранение / Быстрая загрузка
- **`Space`** - Ускорение эмуляции (Fast-Forward)
- **`R`** - Перемотка времени назад (Rewind)
- **`F11`** - Полноэкранный режим
- **`F12`** - Сохранить скриншот в PNG (`%APPDATA%\STORM_3DO\screenshots`)

---

## Сборка из исходного кода

### Требования (Android)
- **JDK**: 21
- **Android SDK**: Platform 36 (`compileSdk = 36`, `minSdk = 26`)
- **Android NDK**: `28.0.13004108`
- **CMake**: `3.22.1+` + **Ninja**

### Требования (Windows x64)
- **Visual Studio 2022 / Insiders (MSVC)** + **CMake** + **Ninja** + **Windows SDK 10.0** (для `storm_3do_core.dll`)
- **.NET 10 SDK** (`10.0+`) (для клиента Avalonia UI и установщика)

### Команды сборки
```bash
git clone https://github.com/ReiKatari/STORM_3DO.git
cd STORM_3DO

# 1. Нативное ядро (Windows x64, низконагруженная сборка)
cmake -S core -B core/build_win -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build core/build_win --parallel 4
./core/build_win/core_smoke_test.exe

# 2. Клиент Windows x64 (.NET 10 + Avalonia)
dotnet publish windows/src/Storm3do.Desktop/Storm3do.Desktop.csproj -c Release -r win-x64 --self-contained true -m:4

# 3. Релизная сборка Android APK (низконагруженная сборка)
./gradlew :app:assembleRelease --max-workers=3 -Dorg.gradle.priority=low
```
Готовые артефакты релиза сохраняются в папку `releases/`:
- `releases/STORM_3DO_1.0.2.apk`
- `releases/STORM_3DO_1.0.2_Windows.zip`
- `releases/STORM_3DO_1.0.2_Setup.exe`

---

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

---

## Лицензия, конфиденциальность и раскрытие монетизации

- **Монетизация:** STORM 3DO полностью бесплатен, без платных версий, встроенных покупок, подписок, рекламы и телеметрии. Коммерческое использование исходных кодов FreeDO требует предварительного согласия оригинальных правообладателей.
- **Политика конфиденциальности:** [PRIVACY_POLICY.md](PRIVACY_POLICY.md) (ноль телеметрии, хранение только локальных файлов и токена RetroAchievements при явном входе).
- **Сторонние лицензии:** [THIRD_PARTY_LICENSES.md](THIRD_PARTY_LICENSES.md) (полный перечень лицензий и закреплённых коммитов Opera / FreeDO, rcheevos, Google Oboe, libadrenotools, librashader, Avalonia UI и SkiaSharp).
