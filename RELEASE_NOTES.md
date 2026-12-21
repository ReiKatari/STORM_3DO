# STORM 3DO - Release Notes

## 1.0.1

### Русский (ru)
- **Уникальная неоновая иконка без границ (E020):** добавлена фирменная уникальная иконка STORM 3DO в стиле экосистемы STORM (`logo.png`, Android Adaptive Icon / legacy / round и Windows x64 `AppIcon.ico`).
- **Полный русский README и раздел благодарностей (E022):** документация полностью переписана на русском языке с описанием платформ, форматов, горячих клавиш, команд сборки, ссылок на политику конфиденциальности, лицензии и благодарностями (`master1274 (4PDA)`, авторы Opera / FreeDO, rcheevos, librashader, Google Oboe, libadrenotools, WatermelonDS, Avalonia UI, SkiaSharp, Jetpack Compose, Coil и Libretro Thumbnails).
- **Полный паритет Block 24 (E309-E316, 316 правил EQ8 Ultra):** единая 12-язычная терминология без сокращений, ноль горизонтальных скроллов и наложений, оптимизированные STORM COMPILER и STORM CORE (W^X JIT, SIMD, `alignas(64)`, кэширование `std::exp`, нулевые аллокации в кадре).

### English (en)
- **Unique Borderless Neon Icon (E020):** replaced placeholder icon with a dedicated unique STORM 3DO neon icon matching the STORM ecosystem (`logo.png`, Android Adaptive Icon / legacy / round, and Windows x64 `AppIcon.ico`).
- **Complete Russian README & Credits (E022):** rewrote documentation in full Russian covering supported platforms, formats, hotkeys, build instructions, privacy/license links, and full credits (`master1274 (4PDA)`, Opera / FreeDO authors, and open-source libraries).
- **Full Block 24 Parity (E309-E316, 316 Rules EQ8 Ultra):** unified 12-locale UI with zero abbreviations, zero horizontal scroll lists or overlaps, and optimized STORM COMPILER and STORM CORE.

### Español (es)
- **STORM 3DO 1.0.1:** Nuevo icono neon unico sin bordes (E020), README completo en ruso con creditos y licencias (E022) y paridad total Block 24 (E309-E316, 316 reglas EQ8 Ultra) en Android y Windows x64.

### Français (fr)
- **STORM 3DO 1.0.1:** Nouvelle icone neon unique sans bordures (E020), README complet en russe avec credits et licences (E022) et parite complete Block 24 (E309-E316, 316 regles EQ8 Ultra) sur Android et Windows x64.

### Deutsch (de)
- **STORM 3DO 1.0.1:** Neues einzigartiges randloses Neon-Symbol (E020), vollstaendige russische README mit Danksagungen und Lizenzen (E022) sowie volle Block-24-Paritaet (E309-E316, 316 Regeln EQ8 Ultra) auf Android und Windows x64.

### Italiano (it)
- **STORM 3DO 1.0.1:** Nuova icona neon unica senza bordi (E020), README completo in russo con ringraziamenti e licenze (E022) e parita completa Block 24 (E309-E316, 316 regole EQ8 Ultra) su Android e Windows x64.

### Português (pt)
- **STORM 3DO 1.0.1:** Novo icone neon exclusivo sem bordas (E020), README completo em russo com creditos e licencas (E022) e paridade completa Block 24 (E309-E316, 316 regras EQ8 Ultra) no Android e Windows x64.

### Bahasa Indonesia (id)
- **STORM 3DO 1.0.1:** Ikon neon unik baru tanpa bingkai (E020), README lengkap berbahasa Rusia dengan kredit dan lisensi (E022), serta paritas penuh Block 24 (E309-E316, 316 aturan EQ8 Ultra) di Android dan Windows x64.

### 日本語 (ja)
- **STORM 3DO 1.0.1:** 枠なしの独自ネオンアイコン（E020）、クレジットとライセンスを網羅したロシア語README（E022）、AndroidとWindows x64のBlock 24完全パリティ（E309-E316、316ルールEQ8 Ultra）に対応しました。

### 한국어 (ko)
- **STORM 3DO 1.0.1:** 테두리 없는 고유 네온 아이콘(E020), 크레딧과 라이선스를 포함한 전체 러시아어 README(E022), Android 및 Windows x64 Block 24 완벽 대응(E309-E316, 316개 규칙 EQ8 Ultra)을 적용했습니다.

### 中文 (zh)
- **STORM 3DO 1.0.1:** 全新无边框专属霓虹图标（E020）、包含完整致谢与许可说明的俄语 README（E022），以及 Android 与 Windows x64 的 Block 24 完整对齐（E309-E316，316 条规则 EQ8 Ultra）。

### हिन्दी (hi)
- **STORM 3DO 1.0.1:** नया बिना बॉर्डर वाला विशिष्ट नियॉन आइकन (E020), आभार व लाइसेंस सहित पूर्ण रूसी README (E022), और Android व Windows x64 पर पूर्ण Block 24 समानता (E309-E316, 316 नियम EQ8 Ultra)।

## 1.0.0

### Русский (ru)
- Единый канонический интерфейс и ноль сокращений (E309, E310): устранены сокращения (`Выкл` -> `Выключено`) и лишние слова в локалях Android и Windows, добавлена темная тема модальных диалогов.
- Ноль горизонтальных скроллов и наложений (E311, E312): заменены горизонтальные ленты чипов/кнопок на `FlowRow`, убран горизонтальный скролл в компактных настройках Windows, добавлен детерминированный тест геометрии `OverlayGeometryBoundsTest`.
- Оптимизация STORM COMPILER и STORM CORE (E313-E315): выравнивание `alignas(64)` и устранение атомарной конкуренции `FastMemCache`, флаги `/Gy /OPT:REF /OPT:ICF` и `--gc-sections`, кэширование `std::exp` в Dual-Stage Stereo Panorama, тест паритета `StormCompilerParityTest`.

### English (en)
- Canonical UI & zero abbreviations (E309, E310): cleaned RU clutter/abbreviations across Android and Windows locales and applied dark modal dialog theming.
- Zero horizontal scrolls & overlap safety (E311, E312): converted horizontal chip/action strips to `FlowRow`, disabled horizontal scrollbars in Windows compact settings, and added `OverlayGeometryBoundsTest`.
- STORM COMPILER & STORM CORE optimization (E313-E315): added `alignas(64)` and non-atomic `FastMemCache` hot counters, `/Gy /OPT:REF /OPT:ICF` and `--gc-sections`, cached `std::exp` coefficients in Dual-Stage Stereo Panorama, and added `StormCompilerParityTest`.

### Deutsch (de) / Français (fr) / Español (es) / Italiano (it) / Português (pt) / 日本語 (ja) / 中文 (zh) / 한국어 (ko) / हिन्दी (hi) / Bahasa Indonesia (id)
- Block 24 (E309-E316, 316 rules): unified 12-locale UI without abbreviations, FlowRow layouts replacing horizontal scroll strips, verified zero-overlap geometry, and deep STORM COMPILER / STORM CORE optimizations.

## 1.0.0

### Русский (ru)
- Первый релиз STORM 3DO на базе ядра Opera (Panasonic 3DO Interactive Multiplayer) с поддержкой форматов `.chd`, `.iso`, `.cue`, `.bin` и BIOS `panafz10.bin` / `panafz1.bin` / `goldstar.bin`.
- Поддержка линеек платформ `3do_family` (Panasonic 3DO, модульные слоты Panasonic M2, Konami M2 и Atari 3DO Prototype).
- Включены все возможности стандарта качества EQ8 (308 правил): стереопанорама Dual-Stage (Выключено / 1-12), 7 калибровочных ТВ-таблиц + белый шум CRT, каталог STORM GAMES WORLD с проверкой `chdSha1`, защита разрешений Android 13+, синхронизация Android и Windows.

### English (en)
- Initial release of STORM 3DO powered by the Opera core (Panasonic 3DO Interactive Multiplayer), supporting `.chd`, `.iso`, `.cue`, `.bin` images and `panafz10.bin` / `panafz1.bin` / `goldstar.bin` BIOS files.
- Full `3do_family` platform support (Panasonic 3DO, plus modular detection slots for Panasonic M2, Konami M2, and Atari 3DO Prototype).
- Includes complete EQ8 (308 rules) parity: Dual-Stage Stereo Panorama (Off / 1-12), 7 authentic TV calibration cards + CRT white snow, STORM GAMES WORLD catalog integration with `chdSha1` verification, Android 13+ storage dialog safety, and Android + Windows feature parity.

### Deutsch (de)
- Erstveröffentlichung von STORM 3DO mit Opera-Kern (Panasonic 3DO), Dual-Stage-Stereopanorama, 7 TV-Testbildern, SGW-Katalog und vollständiger EQ8-Parität (308 Regeln).

### Français (fr)
- Version initiale de STORM 3DO basée sur le noyau Opera (Panasonic 3DO), panorama stéréo Dual-Stage, 7 mires TV, catalogue SGW et parité EQ8 (308 règles).

### Español (es)
- Lanzamiento inicial de STORM 3DO con núcleo Opera (Panasonic 3DO), panorama estéreo Dual-Stage, 7 cartas de ajuste de TV, catálogo SGW y paridad EQ8 (308 reglas).

### Italiano (it)
- Prima versione di STORM 3DO con core Opera (Panasonic 3DO), panorama stereo Dual-Stage, 7 schede TV, catalogo SGW e parità EQ8 (308 regole).

### Português (pt)
- Lançamento inicial do STORM 3DO com núcleo Opera (Panasonic 3DO), panorama estéreo Dual-Stage, 7 cartões de TV, catálogo SGW e paridade EQ8 (308 regras).

### 日本語 (ja)
- Operaコア搭載のSTORM 3DO初回リリース（Panasonic 3DO対応）。Dual-Stageステレオパノラマ、7種類のTVテストパターン、SGWカタログ、EQ8（308ルール）準拠。

### 中文 (zh)
- STORM 3DO 首个正式版本，基于 Opera 核心（Panasonic 3DO），包含 Dual-Stage 立体声声场、7 张电视校准卡、SGW 目录及 EQ8（308 项规则）完整特性。

### 한국어 (ko)
- Opera 코어 기반 STORM 3DO 최초 릴리스(Panasonic 3DO 지원). Dual-Stage 스테레오 파노라마, 7종 TV 보정 카드, SGW 카탈로그, EQ8(308 규칙) 준수.

### हिन्दी (hi)
- Opera कोर (Panasonic 3DO) के साथ STORM 3DO का पहला रिलीज़: Dual-Stage स्टीरियो पैनोरमा, 7 टीवी कैलिब्रेशन कार्ड, SGW कैटलॉग और EQ8 (308 नियम) पूर्ण समर्थन।

### Bahasa Indonesia (id)
- Rilis perdana STORM 3DO dengan core Opera (Panasonic 3DO), panorama stereo Dual-Stage, 7 kartu kalibrasi TV, katalog SGW, dan paritas EQ8 (308 aturan).
