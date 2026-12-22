# STORM 3DO - Release Notes

## 1.0.5

### Русский (ru)
- **Полное управление Panasonic 3DO (E328):** в ядре Opera включены `opera_active_devices=2` и привязка `retro_set_controller_port_device` после `retro_init()` и `retro_load_game()`, исправлен маппинг кнопок `A/B/C/L/R/P/X` по `lr_input.c`, а на виртуальном геймпаде (Android и Windows) добавлена кнопка `C`, включены `L/R` и переименованы пилюли в `P` и `X`.
- **Единый фильтр платформ в SGW (E323):** в первом выпадающем списке платформ указано «Все платформы» со счётчиком справа без сокращения до «Все».
- **Унифицированное меню паузы (E330):** убран лишний баннер фильтра видео из меню паузы, увеличена высота сетки кнопок с нижним отступом, чтобы нижняя строка не обрезалась.
- **Многострочные чит-коды (E331):** поле ввода чита переведено в многострочный режим с моноширинным шрифтом и кнопкой «Добавить к коду» рядом с «Добавить» (Android и Windows); многострочные коды построчно применяются в ядре.
- **Полноцветный рендер Panasonic 3DO (исправление ч/б фильтра):** в `EmulatorActivity.kt` убрано ошибочное включение оттенков серого (`u_lcd_is_grayscale = 1.0f`) для игр Panasonic 3DO на GLES3 и Vulkan. Игры (`Doctor Hauzer` и др.) теперь отображаются в полном оригинальном цвете.

### English (en)
- **Full Panasonic 3DO controls fix (E328):** enabled `opera_active_devices=2` and `retro_set_controller_port_device` after `retro_init()` and `retro_load_game()`, fixed `A/B/C/L/R/P/X` mapping against `lr_input.c`, added the `C` button, enabled `L/R` shoulders by default, and relabeled pills to `P` and `X` on Android and Windows overlays.
- **Unified SGW platform filter (E323):** Row 1 platform dropdown now reads 'All platforms' with count badge on the right.
- **Unified Pause Menu (E330):** removed the inline video filter banner from Pause Menu and expanded the portrait tile grid height with bottom padding so the bottom row never clips.
- **Multi-line cheat codes (E331):** cheat input is now multi-line with monospace typography and an 'Add to code' button alongside 'Add' (Android and Windows); cores apply multi-line codes line by line.
- **Full-Color Panasonic 3DO Rendering Fix:** removed the inherited monochrome grayscale flag (`isGray = activeSystem == ConsoleSystem.GB`) in `EmulatorActivity.kt` for both GLES3 and Vulkan paths so Panasonic 3DO titles render in full original color.

### Español (es)
- **Controles de Panasonic 3DO corregidos (E328):** activados `opera_active_devices=2` y `retro_set_controller_port_device`, mapeo `A/B/C/L/R/P/X` alineado con `lr_input.c`, botón `C` añadido, `L/R` habilitados y etiquetas `P`/`X`.
- **Filtro de plataformas SGW unificado (E323):** el primer desplegable muestra 'Todas las plataformas' con el contador a la derecha.
- **Menú de pausa unificado (E330):** se eliminó el banner de filtro de vídeo y se amplió la altura de la cuadrícula con relleno inferior.
- **Códigos de trucos multilínea (E331):** campo multilínea monoespaciado con botón 'Añadir al código' junto a 'Añadir'.
- **STORM 3DO 1.0.5:** Correccion de renderizado a todo color para Panasonic 3DO en GLES3 y Vulkan (se elimino el filtro accidental en escala de grises).

### Français (fr)
- **Contrôles Panasonic 3DO corrigés (E328) :** `opera_active_devices=2` et `retro_set_controller_port_device` activés, mapping `A/B/C/L/R/P/X` aligné sur `lr_input.c`, ajout de `C`, activation de `L/R` et étiquettes `P`/`X`.
- **Filtre de plateformes SGW unifié (E323) :** le menu principal affiche 'Toutes les plateformes' avec le compteur à droite.
- **Menu pause unifié (E330) :** bannière de filtre vidéo retirée du menu pause et hauteur de la grille augmentée avec marge inférieure.
- **Codes de triche multilignes (E331) :** champ multiligne à chasse fixe avec le bouton 'Ajouter au code' à côté de 'Ajouter'.
- **STORM 3DO 1.0.5 :** Correctif de rendu en couleurs pour Panasonic 3DO sous GLES3 et Vulkan (suppression du filtre niveaux de gris involontaire).

### Deutsch (de)
- **Panasonic 3DO Steuerung behoben (E328):** `opera_active_devices=2` und `retro_set_controller_port_device` aktiviert, `A/B/C/L/R/P/X`-Belegung gemäß `lr_input.c` korrigiert sowie `C`, `L/R`, `P` und `X` im Overlay ergänzt.
- **Einheitlicher SGW-Plattformfilter (E323):** Das erste Plattform-Menü zeigt 'Alle Plattformen' mit Zähler rechts.
- **Einheitliches Pausenmenü (E330):** Der Video-Filterbanner wurde entfernt und das Hochformat-Raster mit unterem Abstand vergrößert.
- **Mehrzeilige Cheat-Codes (E331):** Das Eingabefeld ist mehrzeilig mit Monospace-Schrift und der Schaltfläche 'Zum Code hinzufügen' neben 'Hinzufügen'.
- **STORM 3DO 1.0.5:** Vollfarb-Rendering fuer Panasonic 3DO unter GLES3 und Vulkan behoben (unbeabsichtigter Graustufenfilter entfernt).

### Italiano (it)
- **Controlli Panasonic 3DO corretti (E328):** abilitati `opera_active_devices=2` e `retro_set_controller_port_device`, mappatura `A/B/C/L/R/P/X` allineata a `lr_input.c`, aggiunto `C`, abilitati `L/R` ed etichette `P`/`X`.
- **Filtro piattaforme SGW unificato (E323):** il primo menu a discesa mostra 'Tutte le piattaforme' con il contatore a destra.
- **Menu pausa unificato (E330):** rimosso il banner del filtro video e aumentata l'altezza della griglia verticale con spazio inferiore.
- **Codici trucco multilinea (E331):** campo multilinea monospazio con il pulsante 'Aggiungi al codice' accanto ad 'Aggiungi'.
- **STORM 3DO 1.0.5:** Corretto il rendering a colori completi per Panasonic 3DO su GLES3 e Vulkan (rimosso il filtro in scala di grigi accidentale).

### Português (pt)
- **STORM 3DO 1.0.5:** Correcao de renderizacao colorida para Panasonic 3DO em GLES3 e Vulkan (removido o filtro acidental em escala de cinza).

### Bahasa Indonesia (id)
- **Perbaikan kontrol Panasonic 3DO (E328):** mengaktifkan `opera_active_devices=2` dan `retro_set_controller_port_device`, memperbaiki pemetaan `A/B/C/L/R/P/X` sesuai `lr_input.c`, menambahkan tombol `C`, mengaktifkan `L/R`, serta label `P`/`X`.
- **Filter platform SGW terpadu (E323):** dropdown platform baris pertama menampilkan 'Semua Platform' dengan lencana jumlah di kanan.
- **Menu jeda terpadu (E330):** spanduk filter video dihapus dari menu jeda dan tinggi kisi potret diperbesar dengan bantalan bawah.
- **Kode cheat multi-baris (E331):** input cheat mendukung multi-baris dengan font monospace dan tombol 'Tambah ke kode' di samping 'Tambah'.
- **STORM 3DO 1.0.5:** Perbaikan rendering warna penuh untuk Panasonic 3DO pada GLES3 dan Vulkan (menghapus filter skala abu-abu yang tidak disengaja).

### 日本語 (ja)
- **Panasonic 3DO 操作修正 (E328):** `opera_active_devices=2` と `retro_set_controller_port_device` を有効化し、`lr_input.c` に合わせた `A/B/C/L/R/P/X` マッピング、`C` ボタン、`L/R` 有効化、`P`/`X` ラベルを追加しました。
- **SGWプラットフォーム絞り込み統一 (E323):** 最初のドロップダウン表記を「すべてのプラットフォーム」にし、件数を右側に表示しました。
- **ポーズメニュー統一 (E330):** ポーズメニュー内のビデオフィルタバナーを削除し、縦画面グリッドの高さと下部余白を拡張しました。
- **複数行チートコード (E331):** 等幅フォントの複数行入力と「コードに追加」ボタンをAndroidおよびWindowsに追加し、行ごとに適用するよう対応しました。
- **STORM 3DO 1.0.5:** GLES3およびVulkanでのPanasonic 3DOフルカラー描画を修正（意図しないグレースケール化を解除）。

### 한국어 (ko)
- **Panasonic 3DO 컨트롤 수정 (E328):** `opera_active_devices=2` 및 `retro_set_controller_port_device`를 활성화하고 `lr_input.c` 기준 `A/B/C/L/R/P/X` 매핑, `C` 버튼, `L/R` 기본 표시 및 `P`/`X` 라벨을 적용했습니다.
- **SGW 플랫폼 필터 통일 (E323):** 첫 번째 플랫폼 드롭다운에 '모든 플랫폼'과 우측 개수 배지를 표시합니다.
- **일시정지 메뉴 통일 (E330):** 일시정지 메뉴에서 비디오 필터 배너를 제거하고 세로 그리드 높이와 하단 여백을 확장했습니다.
- **여러 줄 치트 코드 (E331):** 고정폭 여러 줄 입력과 '코드에 추가' 버튼을 Android 및 Windows에 추가하고 줄 단위로 적용합니다.
- **STORM 3DO 1.0.5:** GLES3 및 Vulkan에서 Panasonic 3DO 풀컬러 렌더링 수정(불필요한 흑백 필터 제거).

### 中文 (zh)
- **STORM 3DO 1.0.5：** 修复 Panasonic 3DO 在 GLES3 与 Vulkan 下的全彩渲染（移除误启用的灰度滤镜）。

### हिन्दी (hi)
- **Panasonic 3DO नियंत्रण सुधार (E328):** `opera_active_devices=2` और `retro_set_controller_port_device` सक्षम किए गए, `lr_input.c` के अनुसार `A/B/C/L/R/P/X` मैपिंग ठीक की गई और `C`, `L/R`, `P`/`X` जोड़े गए।
- **एकीकृत SGW प्लेटफ़ॉर्म फ़िल्टर (E323):** पहले ड्रॉपडाउन में दाईं ओर गिनती बैज के साथ 'सभी प्लेटफॉर्म' दिखता है।
- **एकीकृत पॉज़ मेनू (E330):** पॉज़ मेनू से वीडियो फ़िल्टर बैनर हटाया गया और नीचे पैडिंग के साथ पोर्ट्रेट ग्रिड की ऊँचाई बढ़ाई गई।
- **मल्टी-लाइन चीट कोड (E331):** मोनोस्पेस मल्टी-लाइन इनपुट और 'कोड में जोड़ें' बटन Android और Windows में जोड़ा गया; कोड पंक्ति-दर-पंक्ति लागू होते हैं।
- **STORM 3DO 1.0.5:** GLES3 और Vulkan में Panasonic 3DO के लिए फुल-कलर रेंडरिंग सुधार (गलती से सक्रिय ग्रेस्केल फ़िल्टर हटाया गया)।

## 1.0.4

### Русский (ru)
- **Ограниченное окно обновлений без коллапса (E318):** проверена и гарантирована ограниченная высота `StormUpdateDialogCardShell` без внешнего `verticalScroll` поверх внутренних блоков `weight(1f)`.
- **Агрессивная стереопанорама Dual-Tap Haas без клиппинга (E319):** обновлены C++ `StormAudioStereoPanorama.hpp` и Windows C# `StormStereoPanoramaDsp.cs` (кривая `pow(t, 0.68)`, ширина `1.52x..3.80x`, `pseudo_gain 0.177..0.960`, моно-бас `125 Гц`, двухточечный Haas `86/211` семплов, двухкаскадный all-pass, лимитер `0.85`, кэш коэффициентов и тесты монотонности `L0 < L1 < L3 < L6 < L12`).
- **Диалог доступа к хранилищу при первом запуске (E320):** добавлен локализованный `StoragePermissionPromptDialog` с ветками для Android 11+ (`API >= 30`) и Android 8-10 (`API < 30`), отложенным показом после первого кадра и автосканированием при выдаче разрешения.
- **Чистый ввод и единое расположение настроек скорости (E321, E322):** подтверждено отсутствие перехвата `START + SELECT`, а настройка скорости перемотки перенесена из раздела системы в раздел управления.
- **Исправлен запуск и сохранение образов 3DO (E327):** устранено падение по памяти при запуске `.chd`/`.iso` (прямое открытие `file://` и потоковое копирование 64 КБ вместо `readBytes()`), переименование `.part` перед проверкой `inspectUri`, поддержка многофайловых архивов `.cue`/`.bin`, защита расширения SAF от `.chd.bin`, автопоиск BIOS в `STORM 3DO/bios` (и встроенный Opera Boot), тайминг 60 Гц и разрешение 320x240, обработка `onNewIntent` для `ACTION_VIEW`.
- **Уникальные иконки и каталог SGW (E323, E324, E329):** созданы 6 собственных иконок консолей 3DO/M2/GoldStar/FZ-10/Atari Prototype вместо иконок портативных консолей, выровнена панель из 3 фильтров SGW 1:1 с `STORM DREAM`, диалог доступа к хранилищу переведён на `StormModalDialog` (`StoragePermissionPromptDialog.kt`), включена SIMD-конвертация кадров (`AVX2`/`NEON`/`SSE2`) и тест реального `.chd` с `panafz10.bin`.

### English (en)
- **Bounded Update Dialog Layout (E318):** verified `StormUpdateDialogCardShell` keeps bounded height with zero outer `verticalScroll` collapsing inner `weight(1f)` blocks.
- **Aggressive Clip-Free Dual-Tap Haas Stereo Panorama DSP (E319):** upgraded C++ `StormAudioStereoPanorama.hpp` and Windows C# `StormStereoPanoramaDsp.cs` (`pow(t, 0.68)`, `1.52x..3.80x` width, `pseudo_gain 0.177..0.960`, `125 Hz` mono-bass anchor, `86/211`-sample dual-tap Haas decorrelator, 2-stage all-pass, `0.85` soft-knee limiter, cached coefficients, and monotonic `L0 < L1 < L3 < L6 < L12` smoke test).
- **First-Launch Storage Permission Prompt (E320):** added localized post-frame `StoragePermissionPromptDialog` supporting both Android 11+ (`API >= 30`) and Android 8-10 (`API < 30`) with auto-migration and library rescan on grant.
- **Clean Input & Deduplicated Speed Setting (E321, E322):** confirmed zero `START + SELECT` quick-menu intercepts and moved rewind speed exclusively to Controls & Gamepads.
- **Fixed 3DO Disc Launch & SGW Saves (E327):** eliminated OOM crashes when launching `.chd`/`.iso` discs (direct `file://` playback and 64 KB streaming copy instead of `readBytes()`), staged non-archive `.part` files with clean extensions before `inspectUri`, added multi-file `.cue`/`.bin` archive extraction, SAF `.chd.bin` rename guard, dynamic BIOS scan in `STORM 3DO/bios` (with Opera Boot built-in fallback), 60 Hz / 320x240 defaults, and `onNewIntent` handling for `ACTION_VIEW`.
- **Bespoke 3DO Icons, SGW Parity & SIMD Video (E323, E324, E329):** generated 6 bespoke 3DO/M2/GoldStar/FZ-10/Atari Prototype icons replacing cloned handheld icons, aligned the 3-dropdown SGW filter bar 1:1 with `STORM DREAM`, migrated `StoragePermissionPromptDialog.kt` to `StormModalDialog`, enabled `AVX2`/`NEON`/`SSE2` `XRGB8888->RGBA` conversion, and added a real `.chd` + `panafz10.bin` smoke test.

### Español (es)
- **STORM 3DO 1.0.4:** Correcciones Block 25 (E318-E322, 322 reglas EQ8 Ultra): dialogo de actualizaciones acotado, panorama estereo Dual-Tap Haas agresivo sin clipping, aviso inicial de almacenamiento (API >=30 y <30) y velocidad de rebobinado solo en Controles.
- **Block 26 (E323-E329):** Lanzamiento de discos `.chd`/`.iso` sin OOM, correccion de guardado SGW, deteccion dinamica de BIOS 3DO, 6 iconos propios de 3DO/M2, barra SGW de 3 menus desplegables, `StoragePermissionPromptDialog` en `StormModalDialog` y conversion SIMD.

### Français (fr)
- **STORM 3DO 1.0.4 :** Correctifs Block 25 (E318-E322, 322 regles EQ8 Ultra) : dialogue de mise a jour borne, panorama stereo Dual-Tap Haas sans ecretage, dialogue initial de stockage (API >=30 et <30) et vitesse de rembobinage deplacee dans Commandes.
- **Block 26 (E323-E329) :** Lancement `.chd`/`.iso` sans OOM, sauvegarde SGW corrigee, detection dynamique du BIOS 3DO, 6 icones 3DO/M2 dediees, barre SGW a 3 listes deroulantes, `StoragePermissionPromptDialog` via `StormModalDialog` et conversion SIMD.

### Deutsch (de)
- **STORM 3DO 1.0.4:** Block-25-Updates (E318-E322, 322 Regeln EQ8 Ultra): begrenzter Update-Dialog, aggressives Dual-Tap-Haas-Stereopanorama ohne Clipping, Speicherhinweis beim ersten Start (API >=30 und <30) und Rueckspulgeschwindigkeit nur unter Steuerung.
- **Block 26 (E323-E329):** OOM-freier Start von `.chd`/`.iso`, SGW-Speicherfix, dynamische 3DO-BIOS-Erkennung, 6 eigene 3DO/M2-Symbole, 3-Dropdown-SGW-Leiste, `StoragePermissionPromptDialog` mit `StormModalDialog` und SIMD-Konvertierung.

### Italiano (it)
- **STORM 3DO 1.0.4:** Correzioni Block 25 (E318-E322, 322 regole EQ8 Ultra): finestra aggiornamenti delimitata, panorama stereo Dual-Tap Haas senza clipping, richiesta iniziale di archiviazione (API >=30 e <30) e velocita riavvolgimento solo in Controlli.
- **Block 26 (E323-E329):** Avvio `.chd`/`.iso` senza OOM, salvataggio SGW corretto, rilevamento dinamico BIOS 3DO, 6 icone dedicate 3DO/M2, barra SGW con 3 menu a discesa, `StoragePermissionPromptDialog` su `StormModalDialog` e conversione SIMD.

### Português (pt)
- **STORM 3DO 1.0.4:** Correcoes Block 25 (E318-E322, 322 regras EQ8 Ultra): dialogo de atualizacao limitado, panorama estereo Dual-Tap Haas sem clipping, aviso inicial de armazenamento (API >=30 e <30) e velocidade de retrocesso apenas em Controles.
- **Block 26 (E323-E329):** Inicializacao `.chd`/`.iso` sem OOM, correcao de salvamento SGW, deteccao dinamica de BIOS 3DO, 6 icones exclusivos 3DO/M2, barra SGW com 3 menus suspensos, `StoragePermissionPromptDialog` em `StormModalDialog` e conversao SIMD.

### Bahasa Indonesia (id)
- **STORM 3DO 1.0.4:** Perbaikan Block 25 (E318-E322, 322 aturan EQ8 Ultra): dialog pembaruan terbatas, panorama stereo Dual-Tap Haas tanpa kliping, dialog izin penyimpanan awal (API >=30 dan <30), dan kecepatan mundur hanya di Kontrol.
- **Block 26 (E323-E329):** Peluncuran `.chd`/`.iso` bebas OOM, perbaikan simpan SGW, deteksi dinamis BIOS 3DO, 6 ikon khusus 3DO/M2, bilah SGW 3 dropdown, `StoragePermissionPromptDialog` pada `StormModalDialog`, dan konversi SIMD.

### 日本語 (ja)
- **STORM 3DO 1.0.4:** Block 25修正（E318-E322、322ルールEQ8 Ultra）：更新ダイアログ高さ制限、クリップフリーDual-Tap Haasステレオパノラマ、初回ストレージ許可ダイアログ（API >=30 / <30）、巻き戻し速度の操作設定への統合。
- **Block 26 (E323-E329):** `.chd`/`.iso`起動時のOOM解消、SGW保存修正、3DO BIOS自動検出、3DO/M2専用アイコン6種、SGW 3ドロップダウン統一、`StormModalDialog`版`StoragePermissionPromptDialog`、SIMD変換に対応しました。

### 한국어 (ko)
- **STORM 3DO 1.0.4:** Block 25 수정(E318-E322, 322개 규칙 EQ8 Ultra): 업데이트 대화상자 높이 제한, 클리핑 없는 Dual-Tap Haas 스테레오 파노라마, 최초 실행 저장소 권한 안내(API >=30 / <30), 되감기 속도 제어 설정으로 이동.
- **Block 26 (E323-E329):** `.chd`/`.iso` 실행 OOM 해결, SGW 저장 수정, 3DO BIOS 자동 검색, 3DO/M2 전용 아이콘 6종, SGW 3드롭다운 통일, `StormModalDialog` 기반 `StoragePermissionPromptDialog` 및 SIMD 변환 적용.

### 中文 (zh)
- **STORM 3DO 1.0.4：** Block 25 修复（E318-E322，322 条规则 EQ8 Ultra）：更新弹窗高度约束、无削波 Dual-Tap Haas 立体声声场、首次启动存储权限弹窗（API >=30 与 <30）以及将回退速度统一移至控制设置。
- **Block 26 (E323-E329)：** 修复 `.chd`/`.iso` 启动 OOM 与 SGW 保存问题，动态扫描 3DO BIOS，新增 6 枚 3DO/M2 专属图标，统一 SGW 三下拉栏，迁移 `StoragePermissionPromptDialog` 至 `StormModalDialog`，并启用 SIMD 像素转换。

### हिन्दी (hi)
- **STORM 3DO 1.0.4:** Block 25 सुधार (E318-E322, 322 नियम EQ8 Ultra): सीमित अपडेट डायलॉग, क्लिप-मुक्त Dual-Tap Haas स्टीरियो पैनोरमा, प्रथम लॉन्च संग्रहण अनुमति संवाद (API >=30 व <30), और रिवाइंड गति केवल नियंत्रण सेटिंग्स में।
- **Block 26 (E323-E329):** `.chd`/`.iso` लॉन्च OOM और SGW सेव सुधार, डायनामिक 3DO BIOS खोज, 6 कस्टम 3DO/M2 आइकन, SGW 3-ड्रॉपडाउन बार, `StormModalDialog` आधारित `StoragePermissionPromptDialog`, और SIMD रूपांतरण।

## 1.0.3

### Русский (ru)
- **Единая папка в памяти устройства `/storage/emulated/0/STORM 3DO/` (E317, 317 правил):** при наличии разрешения доступа к файлам создаются все стандартные подпапки (`bios`, `saves`, `states`, `cheats`, `covers`, `screenshots`, `shaders`, `bezels`, `roms`, `logs`, `settings`, `drivers`, `cache`) с безопасным односторонним копированием существующих данных из кэша приложения и полным откатом к Scoped Storage при отказе.
- Асинхронная инициализация выполняется в `Dispatchers.IO` при запуске и возврате на главный экран без блокировки UI; извлечение нативных `.so`-драйверов Vulkan остаётся в `filesDir/vulkan_drivers`.

### English (en)
- **Unified internal storage folder `/storage/emulated/0/STORM 3DO/` (E317, 317 rules):** creates all standard subfolders (`bios`, `saves`, `states`, `cheats`, `covers`, `screenshots`, `shaders`, `bezels`, `roms`, `logs`, `settings`, `drivers`, `cache`) when storage permission is granted, safely copies existing data one-way, and falls back to Scoped Storage when denied.
- Runs asynchronously on `Dispatchers.IO` on startup and resume with zero UI blocking; Vulkan `.so` driver extraction stays inside `filesDir/vulkan_drivers`.

### Español (es)
- **STORM 3DO 1.0.3:** Carpeta unificada `/storage/emulated/0/STORM 3DO/` (E317, 317 reglas) con subcarpetas estandar, migracion segura unidireccional y respaldo Scoped Storage.

### Français (fr)
- **STORM 3DO 1.0.3 :** Dossier unifie `/storage/emulated/0/STORM 3DO/` (E317, 317 regles) avec sous-dossiers standard, copie sure a sens unique et repli Scoped Storage.

### Deutsch (de)
- **STORM 3DO 1.0.3:** Einheitlicher Ordner `/storage/emulated/0/STORM 3DO/` (E317, 317 Regeln) mit Standard-Unterordnern, sicherer Einweg-Migration und Scoped-Storage-Fallback.

### Italiano (it)
- **STORM 3DO 1.0.3:** Cartella unificata `/storage/emulated/0/STORM 3DO/` (E317, 317 regole) con sottocartelle standard, copia sicura unidirezionale e fallback Scoped Storage.

### Português (pt)
- **STORM 3DO 1.0.3:** Pasta unificada `/storage/emulated/0/STORM 3DO/` (E317, 317 regras) com subpastas padrao, copia segura unidirecional e fallback Scoped Storage.

### Bahasa Indonesia (id)
- **STORM 3DO 1.0.3:** Folder terpadu `/storage/emulated/0/STORM 3DO/` (E317, 317 aturan) dengan subfolder standar, migrasi satu arah aman, dan fallback Scoped Storage.

### 日本語 (ja)
- **STORM 3DO 1.0.3:** 統一ストレージフォルダ `/storage/emulated/0/STORM 3DO/`（E317、317ルール）に対応し、標準サブフォルダ作成・安全な片方向コピー・Scoped Storageフォールバックを実装しました。

### 한국어 (ko)
- **STORM 3DO 1.0.3:** 통합 저장소 폴더 `/storage/emulated/0/STORM 3DO/`(E317, 317개 규칙)를 지원하여 표준 하위 폴더 생성, 안전한 단방향 복사, Scoped Storage 폴백을 제공합니다.

### 中文 (zh)
- **STORM 3DO 1.0.3：** 新增统一内部存储目录 `/storage/emulated/0/STORM 3DO/`（E317，317 条规则），自动创建标准子目录、安全单向复制现有数据，并在无权限时回退 Scoped Storage。

### हिन्दी (hi)
- **STORM 3DO 1.0.3:** एकीकृत संग्रहण फ़ोल्डर `/storage/emulated/0/STORM 3DO/` (E317, 317 नियम), सभी मानक उपफ़ोल्डर, सुरक्षित एक-तरफ़ा कॉपी और Scoped Storage फ़ॉलबैक जोड़ा गया।

## 1.0.2

### Русский (ru)
- **Исправлен заголовок бренда (`STORM 3DO` вместо `STORM THREEDO`)** на Android и Windows, мини-иконка в заголовке и на экране пустой библиотеки заменена на фирменный логотип `storm_3do_logo.png`.
- **Исправлен сканер ROM и автопоиск папок:** принимаются строго образы 3DO (`.chd`, `.iso`, `.cue`, `.bin` и архивы с ними), убраны папки и расширения портативных консолей на Android, Windows и в ядре `storm_3do_core`, добавлена автоочистка устаревшего кэша при обновлении с `1.0.1`.
- **Исправлен кэш и источник обложек:** добавлен быстрый ненулевой CRC32 в ядре, устранена коллизия ключей кэша при `crc32 = 0`, репозиторий обложек переключён на `The_3DO_Company_-_3DO` с отдельной папкой `boxart_3do`.

### English (en)
- **Fixed header brand (`STORM 3DO` instead of `STORM THREEDO`)** on Android and Windows and replaced the cloned handheld header/empty-library mark with the authentic `storm_3do_logo.png` icon.
- **Fixed ROM scanner & auto-discovery:** strictly accepts Panasonic 3DO formats (`.chd`, `.iso`, `.cue`, `.bin` and archives containing them), removes cloned handheld folders/extensions across Android, Windows, and `storm_3do_core`, and auto-purges stale cached entries on upgrade from `1.0.1`.
- **Fixed cover cache & source:** added fast deterministic non-zero CRC32 in native core, fixed `crc32 == 0` cover key collision, and switched boxart lookup to `The_3DO_Company_-_3DO` with isolated `boxart_3do` cache.

### Español (es)
- **STORM 3DO 1.0.2:** Marca corregida (`STORM 3DO`), icono autentico en cabecera, escaner limitado a formatos 3DO (`.chd`, `.iso`, `.cue`, `.bin`) con limpieza de cache y solucion de colision de portadas (`The_3DO_Company_-_3DO`).

### Français (fr)
- **STORM 3DO 1.0.2 :** Marque corrigee (`STORM 3DO`), icone authentique en en-tete, scanner limite aux formats 3DO (`.chd`, `.iso`, `.cue`, `.bin`) avec purge du cache et correction des jaquettes (`The_3DO_Company_-_3DO`).

### Deutsch (de)
- **STORM 3DO 1.0.2:** Markenname korrigiert (`STORM 3DO`), echtes Kopfzeilen-Symbol, Scanner auf 3DO-Formate (`.chd`, `.iso`, `.cue`, `.bin`) beschraenkt, Cache-Bereinigung und Cover-Kollision behoben (`The_3DO_Company_-_3DO`).

### Italiano (it)
- **STORM 3DO 1.0.2:** Marchio corretto (`STORM 3DO`), icona autentica nell'intestazione, scanner limitato ai formati 3DO (`.chd`, `.iso`, `.cue`, `.bin`) con pulizia cache e correzione copertine (`The_3DO_Company_-_3DO`).

### Português (pt)
- **STORM 3DO 1.0.2:** Marca corrigida (`STORM 3DO`), icone autentico no cabecalho, scanner limitado a formatos 3DO (`.chd`, `.iso`, `.cue`, `.bin`) com limpeza de cache e correcao de capas (`The_3DO_Company_-_3DO`).

### Bahasa Indonesia (id)
- **STORM 3DO 1.0.2:** Merek diperbaiki (`STORM 3DO`), ikon asli di header, pemindai dibatasi ke format 3DO (`.chd`, `.iso`, `.cue`, `.bin`) dengan pembersihan cache dan perbaikan sampul (`The_3DO_Company_-_3DO`).

### 日本語 (ja)
- **STORM 3DO 1.0.2:** ヘッダー表記を `STORM 3DO` に修正し、ロゴを差し替え。スキャン対象を3DO形式（`.chd`, `.iso`, `.cue`, `.bin`）に限定して古いキャッシュを自動消去し、カバー画像の衝突を解消しました（`The_3DO_Company_-_3DO`）。

### 한국어 (ko)
- **STORM 3DO 1.0.2:** 헤더 브랜드를 `STORM 3DO`로 수정하고 로고를 교체했습니다. 스캔 대상을 3DO 형식(`.chd`, `.iso`, `.cue`, `.bin`)으로 제한하고 캐시를 자동 정리하며 표지 충돌을 해결했습니다(`The_3DO_Company_-_3DO`).

### 中文 (zh)
- **STORM 3DO 1.0.2：** 修复标题品牌为 `STORM 3DO` 并替换图标，扫描仅限 3DO 格式（`.chd`, `.iso`, `.cue`, `.bin`）并自动清理旧缓存，修复封面冲突并切换至 `The_3DO_Company_-_3DO`。

### हिन्दी (hi)
- **STORM 3DO 1.0.2:** हेडर ब्रांड `STORM 3DO` और आइकन ठीक किया गया, स्कैनर को 3DO फ़ॉर्मैट (`.chd`, `.iso`, `.cue`, `.bin`) तक सीमित कर पुराना कैश साफ़ किया गया और कवर टकराव (`The_3DO_Company_-_3DO`) ठीक किया गया।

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
