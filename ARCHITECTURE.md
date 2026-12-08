# TIT - Architecture

**Purpose:** Single source of truth for project structure, patterns, and contracts.

**Status:** EVOLVING (Stages 0–4b built & audited: Core Engine, Header/Footer, Menu/Banner, Commands/Confirmations/Preferences, ConsoleView/InputView, Two-Pane History Explorer, Branch Picker, Conflict Resolver, Interactive Rebase, Setup Wizard, Auto-Update Timer, btop-style PaneComponent borders, native JUCE arrow scrollbars, and ValueTree-backed FileTreeComponent)

**Last Updated:** 2026-12-02

**Version:** 0.0.1

---

## Document Scope

**What this document contains:**
- Proven patterns currently in use in the codebase
- Module boundaries and responsibilities
- Interface contracts and call sites
- Dependency rules and direction
- Data flow and state management
- Key design decisions and rationale

**What this document does NOT contain:**
- Implementation details (see inline docs)
- API reference (see generated headers and JAM doxygen)
- Build instructions (see README.md)
- Coding standards (see Architectural Manifesto / CODING.md)

**SSOT Priority:** Codebase > ARCHITECTURE.md > SPEC.md

If this document conflicts with codebase, codebase is correct. Update this document.

---

## Project Overview

### Purpose
TIT (`tit`) is a terminal interface for Git built on C++17, JUCE 8, and JAM. It detects repository state across five orthogonal axes (`GitEnvironment`, `WorkingTree`, `Timeline`, `Operation`, `Remote`) and renders its interface directly to a terminal through `jam_tui`, `jam_gui`, `jam::TerminalWindow`, and `jam::TerminalGraphicsContext`.

### Architecture Philosophy
- **Three-module UI topology (`jam_gui`, `jam_plugin_bootstrap`, `jam_tui`):**
  - `jam_gui`: Universal GUI/TUI engine (`Registry`, `ViewManager`, `ViewPanel`, `FlexBox`, `CommandManager`, `Window`, `PaneComponent`). `ViewManager` and `ViewPanel` (HTML + FlexBox over `juce::ValueTree&`, `emUnit = 1.0f` default) are self-guarded with `#if JUCE_MODULE_AVAILABLE_jam_web && ! JUCE_MODULE_AVAILABLE_jam_plugin_bootstrap` so DAW plugins (`jam_plugin_bootstrap` / KANJUT) keep their exact `AudioModel&` / APVTS surface with zero callee changes.
  - `jam_tui`: Terminal application shell (`TerminalPage`, `TerminalReader`, `ConsoleView`, `Spinner`, plus `TerminalApp`, `TerminalAppProcessor`, `TerminalView` guarded `#if JUCE_MODULE_AVAILABLE_jam_audio_devices`). Zero `jam_tui_bootstrap` module proliferation and zero audio-plugin/Vulkan dependencies.
  - `Main.cpp` (`Application : public jam::TerminalApp`) hosts the window and never includes `TITView.h`.
  - `TITProcessor : public jam::TerminalAppProcessor` owns the clock (`jam::VirtualDevice`), lock-free input `jam::ByteFIFO`, `jam::SharedInstance<TITModel>`, `jam::SharedInstance<ConfigModel>`, `TITGitProcessor`, and `createView()`.
  - `TITView : public jam::TerminalView` owns `TITStyle` (via `std::unique_ptr<jam::StyleTerminal>`), owns `jam::File::Watcher` on `~/.config/tit/`, binds keys and theme, and composes declarative `jam::ViewPanel` layouts (`PanelLayout.html` and `ViewLayout.html`).
- **Declarative HTML + FlexBox layouts:** All structural chrome and split layouts live in W3C-compliant HTML files (`Source/layout/PanelLayout.html` for `#HEADER` + `#FOOTER`, `Source/layout/ViewLayout.html` for 50-50 `#menu` + `#banner`). `ViewManager::setFlexLayout()` automatically hides children with `min-width` (such as `#banner`) on narrow terminals.
- **LookAndFeel-owned styling and metrics:** `TITStyle : public jam::StyleTerminal` owns 100% of header and footer `ColourId` resolution (`jam::Function::Map` on row type -> `label.findColour()`). `StyleTerminal::drawPopupMenuItem()` paints menu rows and bold shortcut text (`map::ColourId::popupMenuShortcutTextColourId`). Views read layout metrics (`minColumns`, `minRows`, `menuWidth`, `bannerPadding`) through `StyleCustom::getMetric()`, never via `StyleManager::getConfig()` or hardcoded fallbacks.
- **Data-driven model parameters:** `Source/parameters.md` (`## model`) declares model parameters loaded via `jam::ModelLayout::addParameters()` (promoted into `jam_data_structures`, KANJUT-safe).
- **Direct lookup dispatch:** `ValueTree::Listener` handlers dispatch through `jam::Function::Map` (O(1) lookup, zero `if/else if` chains, zero `TimedCallback`).
- **No poking across layers:** Views never run `git`, never own timers for domain logic, and never hold duplicate state machines. Processors never touch JUCE Components, `LookAndFeel`, or `ColourId`.
- **CSS & Markdown config SSOT with overlay merge:** Colours, fonts, and layout metrics come from `Source/style.css` (virgin-written to `~/.config/tit/theme.md`). `ConfigModel::getStyleTree()` seeds from `Source/style.css` and overlays disk `theme.md` via `jam::Model::setValuesFrom` and `jam::Model::addChildrenFrom` so disk always wins for keys it defines while missing or newly added keys fall back cleanly to `style.css`. All user preferences and key bindings live in `Source/settings.md` (with the `mode` column on `## keys`, written to `~/.config/tit/settings.md`).

### Technology Stack
- **Language:** C++17
- **Framework:** JUCE 8.0.17 + JAM (`../jam`, using `jam_gui`, `jam_tui`, `jam_syntax_tree`, `jam_fuzzy`)
- **Build System:** CMake + Ninja, driven by `cast` (`cast/spell.md`, `project-info.md`)

---

## Module Structure

### Module Map

```
Main.cpp (Application : public jam::TerminalApp — CLI dispatch + TerminalWindow host)
  └── TITProcessor : public jam::TerminalAppProcessor (owns VirtualDevice clock + ByteFIFO + createView())
        ├── TITModel (runtime ValueTree SSOT + Source/parameters.md ## model/## git/## chain via jam::ModelLayout + map::Chain)
        ├── ConfigModel (~/.config/tit/settings.md and ~/.config/tit/theme.md overlay loader)
        ├── TITGitProcessor (5-axis git detection + ThreadPool + jam::RunProcessor)
        └── createView() ──▶ TITView : public jam::TerminalView (takes only TITProcessor&, owns File::Watcher)
                               ├── TITStyle : public jam::StyleTerminal (header/footer/menu ColourId + metrics LookAndFeel)
                               ├── panel : jam::ViewPanel (Source/layout/PanelLayout.html: #HEADER + #FOOTER, Label/Spinner/Separator)
                               └── editor : jam::ViewPanel (Source/layout/ViewLayout.html: 50-50 #menu MenuView + #banner BannerView)
```

### Module Inventory

| Module | Location | Responsibility | Dependencies |
|--------|----------|----------------|--------------|
| Universal UI Engine | `../jam/jam_gui/` | GUI/TUI-agnostic `Registry`, `ViewManager` (`getContentExtent`, `setLabelStyle`, responsive `min-width` hiding), `ViewPanel` (`ComponentListener` relayout, `ValueTree` + `data-parameter` binding), `FlexBox`, `CommandManager`, `Window`, `PaneComponent`. | `jam_core`, `jam_graphics`, `jam_style`, optional `jam_web` |
| TUI Shell | `../jam/jam_tui/` | Terminal app shell: `TerminalPage`, `TerminalReader`, `ConsoleView`, `Spinner`, plus `TerminalApp`, `TerminalAppProcessor` (clock `VirtualDevice` + `ByteFIFO` + `TerminalDisplay`), `TerminalView` (`StyleTerminal` + `File::Watcher::Listener` + theme/keys, guarded `#if JUCE_MODULE_AVAILABLE_jam_audio_devices`). | `jam_data_structures`, `jam_style`, `jam_gui`, `jam_terminal`, optional `jam_audio_devices` |
| Style / LookAndFeel | `Source/TITStyle.h/.cpp`, `../jam/jam_terminal/document/jam_ConsoleDocument.h/.cpp`, `Source/style.css` | `TITStyle : public jam::StyleTerminal`; resolves header, footer, `TextEditorStatusBar`, and `--Console--*ColourId` tokens; console line colouring and attributes run once at document creation via `jam::ConsoleDocument::setDocumentAttributes()` and materialise through `jam::StyleTerminal::getLineGraphics()`; inherits CSS-driven `StyleCustom::getMonoMetrics()` (`fontSize: 1em` -> 1x1 cell, pixel CSS -> font metrics), `StyleTerminal::getPaneBorderSize()` (`--PaneComponent--paddingTop/Right/Bottom/Left`), and `StyleCustom::getMetric()` (`singleLineInputRows`, etc.). | `TITModel` (`ValueTree`), `jam_terminal`, `jam_syntax_tree`, `jam_style` |
| Declarative Layouts | `Source/layout/PanelLayout.html`, `Source/layout/ViewLayout.html` | W3C HTML + FlexBox layouts for `#HEADER`/`#FOOTER` chrome and 50-50 `#menu`/`#banner` view split. | `Source/style.css`, `jam_gui` |
| Menu & Banner Views | `Source/MenuView.h/.cpp`, `Source/BannerView.h/.cpp` | `MenuView`: `juce::ListBox` + `ListBoxModel` painting via `StyleTerminal::drawPopupMenuItem()`, centered to `menuWidth` and row count, `Up`/`Down`/`j`/`k` navigation skipping separators. `BannerView`: pure `g.drawImage()` rendering quantized `{ 256, 512 }` SVG from `getLogo()` centered by `TerminalWinsize` cell aspect; `TerminalGraphicsContext::drawImage()` routes to OSC 1337 inline images (`TerminalComponentPeer::shouldUseInlineImages()`) or `jam::Svg::drawBraille()`. | `TITModel`, `Logo`, `jam_style`, `jam_terminal` |
| Console & Input Views | `jam::ConsoleView`, `Source/InputView.h/.cpp` | Borderless lock-free PTY output console (`TITGitProcessor::console`) hosted inside `TITView::consolePane` (`jam::PaneComponent`, `getContentBounds()`) and `InputView : public jam::PaneComponent` backed by `jam::TextEditor` (`DECSCUSR`/`CUP`/`DECTCEM` hardware cursor via `TerminalComponentPeer`). Single-line prompts (`branchName`, `email`, `initialBranchName`, `repositoryName`, `repositoryUrl`, `remoteUrl`) run in centered 3-row `map::EditorMode::prompt` (hidden `statusBar`, live `Id::text` sync, `TITGitProcessor::isValidUrl()` SSOT validation and Enter lock for URLs); multi-line inputs (`input`, `rebaseReword`) keep full Vim core parity. Dispatches via `TITProcessor::inputCommands`. | `TITModel`, `jam_gui`, `jam_terminal` |
| History Explorer | `Source/HistoryView.h/.cpp`, `Source/TimelinePane.h/.cpp`, `Source/FilesPane.h/.cpp`, `Source/ViewerPane.h/.cpp`, `Source/CommitInspectModal.h/.cpp`, `Source/HelpModal.h/.cpp` | Stateless two-pane `jam::MatrixComponent` hosting `TimelinePane`, `FilesPane` (backed by `jam::Model::Component<FileTreeComponent>` over `Id::fileTree` `ValueTree` with native `juce::TreeView` disclosure via `map::IconId` and `StyleCustom::drawFileTreeItem()`), and `ViewerPane` as `jam::PaneComponent` leaves (`getContentBounds()`, btop-style edge labels, `map::HistoryState::browse` / `inspect`). | `TITModel`, `jam::ConsoleView`, `jam_fuzzy`, `jam_gui`, `jam_style`, `jam_terminal`, `jam_tui` |
| Stage 4b Views & Navigation | `Source/BranchView.h/.cpp`, `Source/ConflictView.h/.cpp`, `Source/RebaseView.h/.cpp`, `Source/SetupWizardView.h/.cpp`, `Source/ListNavigation.h/.cpp` | `BranchView` (2-pane `jam::MatrixComponent`), `ConflictView` (4-pane `jam::MatrixComponent` receiving only `jam::Registry::Getters` + `Events` per version), `RebaseView` (`jam::PaneComponent` + `juce::ListBox` over `Id::rebase`), `SetupWizardView` (`jam::PaneComponent` rendering `map::SetupStep` via `TITStyle::drawTextLines()`), and `namespace ListNavigation` centralizing `Chars::lowerJ`/`Chars::lowerK`/arrow row stepping. | `TITModel`, `TITStyle`, `jam_gui`, `jam_style`, `jam_terminal`, `jam_tui` |
| Chrome Widgets | `Source/Separator.h/.cpp`, `Source/Spinner.h/.cpp` | Leaf components registered into `jam::Registry` for `PanelLayout.html` (`Separator` line, `Spinner` bound to `isUpdating`). The `jam::Spinner` class (`jam_tui`) is the one spinner: it owns the frame, the 80 ms timer, and the `StyleCustom::drawSpinner()` call. `jam::ConsoleView` command marks, the header `Spinner`, and the `MenuView` History row (while `isCacheReady` is 0) each own one instance. | `jam_style`, `jam_tui` |
| Generated Vocabulary | `Source/generated/`, `cast/*.md` | Cast-generated `Id::*`, `files::*`, `text::*`, `map::*`, `ProjectInfo`, `HELP.md`, `CMakeLists.txt`. | `cast` |

---

## Layer Separation Rules

**TIT follows strict layer separation. NO POKING.**

### Layer Hierarchy

```
Layer 1: Generated Vocabulary & Manifests (cast/, Source/parameters.md, Source/style.css, Source/settings.md, Source/menu.md, Source/layout/*.html)
Layer 2: Model (TITModel — jam::SharedInstance<TITModel>)
Layer 3: Processors (jam::TerminalAppProcessor → TITProcessor, TITGitProcessor, jam::RunProcessor)
Layer 4: Views & Style (jam::TerminalView → TITView, TITStyle, ViewPanel, MenuView, BannerView, Separator, Spinner, and subsequent staged views)
Layer 5: Application Host (jam::TerminalApp → Main.cpp)
```

### Communication Contracts

**Host (`TerminalApp`) → Processor:**
- **Allowed:** `createProcessor()`, `prepare()`, `createView()`, `applyKeyPresses()`, `chainEvents[Id::terminal]`.
- **Forbidden:** Including `TITView.h`, owning `LookAndFeel` or `TITModel`, or calling `applyTheme()`.

**Processor → Model:**
- **Allowed:** Write atomic parameters (`storeValue`), flush to `ValueTree` on the message thread, drain lock-free `ByteFIFO` into `ValueTree`, dispatch state reactions via `jam::Function::Map`.
- **Forbidden:** Calling any `juce::Component` or `LookAndFeel` method (outside `createView()`), or storing `ColourId` / visual attributes on `ValueTree`.

**View → Model / Processor / Style:**
- **Allowed:** Listen to `TITModel::getInstance()->state` via `juce::ValueTree::Listener`; read `ValueTree` properties; read colours via `findColour()` / `LookAndFeel` and metrics via `StyleCustom::getMetric()`; dispatch user commands through `CommandManager` / `TITProcessor`.
- **Forbidden:** Spawning subprocesses, running `git`, owning domain timers, storing duplicate git state, calling `StyleManager::getConfig()` or hardcoded metric fallbacks, poking grandchildren, or passing `TITModel&` / `LookAndFeel&` into `TITView`.

### Violation Detection

**Red flags indicating layer violations:**
- `Main.cpp` including `TITView.h` or owning `LookAndFeel` / `TITModel`
- `TITView` constructor taking more than `TITProcessor&`
- `TITProcessor` referencing `map::ColourId::*` or using `juce::TimedCallback` / `if/else if` chains on `ValueTree` property identifiers
- Inline CSS colours in `PanelLayout.html` / `ViewLayout.html` shadowing `TITStyle` on `theme.md` reload
- `jam_markdown` depending on `jam_data_structures` (direction is strictly `jam_data_structures` → `jam_markdown` via forward declaration in `jam_ModelLayout.h`)
- Non-ASCII UTF-8 `const char*` literals passed to `juce::String` without `juce::String::fromUTF8 (...)`

---

## Design Patterns in Use

### Pattern: Universal UI Engine (`jam_gui`) + TUI Shell (`jam_tui`)

**Used for:** Sharing one HTML + FlexBox UI engine (`jam::ViewManager`, `jam::ViewPanel`, `jam::Registry`) across GUI and TUI targets while keeping `jam_plugin_bootstrap` (DAW plugins / KANJUT) and `jam_tui` (terminal apps) cleanly separated with zero module proliferation.

**Implementation location:** `../jam/jam_gui/view/`, `../jam/jam_tui/`

**Structure:**
- `jam_gui`: `jam::ViewManager` + `jam::ViewPanel` parse HTML layouts and style flex containers over `juce::ValueTree&` + `jam::Registry` (`emUnit = 1.0f` default for TUI cell geometry). Self-guarded `#if JUCE_MODULE_AVAILABLE_jam_web && ! JUCE_MODULE_AVAILABLE_jam_plugin_bootstrap`.
- `jam::TerminalApp` (`jam_tui`): owns `StyleManager`, `CommandManager`, `processor`, and `TerminalWindow`; registers `Application` commands before `processor->createView()` and grabs initial keyboard focus on the view.
- `jam::TerminalAppProcessor` (`jam_tui`): owns `TerminalDisplay`, `VirtualDevice` (clock), `ByteFIFO` (key input), `KeySequenceParser`, and `createView()`.
- `jam::TerminalView` (`jam_tui`): owns `std::unique_ptr<jam::StyleTerminal>` + RAII `DefaultLookAndFeel`, inherits `jam::File::Watcher::Listener`, and binds `Id::keys` and `Id::config` (theme) from `Model::state`.

### Pattern: Declarative Panel + Editor Sandwich (`PanelLayout.html` + `ViewLayout.html`)

**Used for:** Separating persistent status chrome (`#HEADER` top + `#FOOTER` bottom) from the active center view (`editor`, starting with 50-50 `#menu` + `#banner`).

**Implementation location:** `Source/layout/PanelLayout.html`, `Source/layout/ViewLayout.html`, `Source/TITView.cpp:19-74`

**Key insight:** `TITView::resized()` hides both `panel` and `editor` when `! isSpaceAvailable()` (`minColumns` × `minRows` from `TITStyle::getMetric()`). `ViewManager::getContentExtent()` collapses hidden `#HEADER` repo rows automatically, and `ViewManager::setFlexLayout()` hides `#banner` (`min-width: 24em`) on narrow overflow so `#menu` expands cleanly.

### Pattern: LookAndFeel-Owned Styling (`TITStyle` + `StyleTerminal`)

**Used for:** Centralizing all colour and font decisions in `LookAndFeel` rather than in views or processors.

**Implementation location:** `Source/TITStyle.h/.cpp`, `../jam/jam_terminal/style/jam_StyleTerminal.cpp:25-88`, `Source/style.css`

**Key insight:** `TITStyle::drawLabel()` maps parent row `componentID` (`DIRECTORY`, `REMOTE`, `WORKING_TREE`, `TIMELINE`, `FOOTER`, etc.) via `jam::Function::Map` to `map::ColourId::*`. `StyleTerminal::drawPopupMenuItem()` styles menu rows and bold shortcut keys via `map::ColourId::popupMenuShortcutTextColourId` (`--PopupMenu--shortcutTextColourId: var(--poseidonJr)`).

### Pattern: Manifest-Driven Model Parameters (`jam::ModelLayout`)

**Used for:** Declaring `Model` parameters in `Source/parameters.md` (`## model`, `## git`, `## chain`) instead of hand-coded `createAndAddParameter` loops.

**Implementation location:** `../jam/jam_data_structures/model/jam_ModelLayout.h/.cpp`, `Source/TITModel.cpp:44`

**Key insight:** Promoted from `jam_plugin_bootstrap` into `jam_data_structures` (guarded by `#if JUCE_MODULE_AVAILABLE_jam_markdown` + `#define JAM_MODEL_LAYOUT_DEFINED 1`) while keeping `jam_plugin_bootstrap/parameter/jam_ModelLayout.h/.cpp` guarded with `#ifndef JAM_MODEL_LAYOUT_DEFINED` for KANJUT sync compatibility.

### Pattern: `jam::Function::Map` Dispatch

**Used for:** O(1) event routing in `TerminalApp`, `TITProcessor`, `TITView`, and `TITStyle` with zero `if/else if` chains.

**Implementation location:** `Source/TITProcessor.cpp`, `Source/TITView.cpp:119`, `Source/TITStyle.cpp:32`, `../jam/jam_tui/app/jam_TerminalApp.cpp:58`

### Pattern: SharedInstance Model Ownership

**Used for:** Eliminating manual `TITModel&` constructor threading across processors and views.

**Implementation location:** `Source/TITProcessor.h:9`, `Source/TITModel.h:11`

---

## State Management

- User-configurable state persists in two Markdown files under `~/.config/tit/` (watched by `TITView` via `jam::TerminalView::watchDirectory()`):
  - `settings.md` (`## preferences` and `## keys` with `mode` column, merged with non-overlapping `jam::TextEditor::getDefaultKeys()` in `ConfigModel::getUserTree()`).
  - `theme.md` (single theme file stored under `Id::config` child tree; `ConfigModel::getStyleTree()` starts from `Source/style.css` defaults and overlays disk `theme.md` via `jam::Model::setValuesFrom` + `jam::Model::addChildrenFrom` so missing or newly added keys never fall back to `StyleCustom`'s magenta sentinel; multi-theme directory switching dropped).
- **Single Hierarchical History Browser (Ruling 40):** One `History` (`h`) entry opens a single hierarchical browser (`commit` → `file diff` via the `patch` `jam::RunProcessor` chain) serving commits, local changes (`v`), incoming/outgoing (`o`), search (`/`), and function history (`F`) through one record shape. Separate `File(s) history` menu entries are removed; final Stage 4 UI layout to be designed next sprint.

### Concurrency Rules
- **Worker pool (`TITGitProcessor::pool`, 1 thread):** Sole producer for local git queries (`git status --porcelain=v2 --branch`, parallel `remote`/`stash`/`historyLog` reads), atomic `TITModel::storeValue` parameter writes, and lock-free SPSC `jam::ByteFIFO records`. Never mutates `ValueTree` directly.
- **Remote fetch pool (`TITGitProcessor::fetchPool`, 1 thread):** Runs network I/O (`git remote` + `git fetch --quiet`) concurrently from startup without blocking local queries; hands off post-fetch repository refresh onto `pool` under a monotonic `directoryGeneration` ABA guard.
- **Virtual device thread (`jam::TerminalAppProcessor`):** Runs `jam::VirtualDevice` clock, reads terminal bytes into lock-free `jam::ByteFIFO keyPresses`, and stores `winsize` / `numKeyPresses` atomically.
- **Message thread (`TerminalApp`, `TITProcessor`, `TITView`, `ViewPanel`, `MenuView`, `BannerView`):** Drains `keyPresses` and chunked `records` (`maxRecordsPerTick = 64` + `juce::AsyncUpdater`), flushes atomic parameters into `ValueTree`, coalesces `Id::git` flushes via `TITProcessor::handleAsyncUpdate()`, and paints with balanced DEC 2026 synchronized output (`\x1b[?2026h` / `\x1b[?2026l`).
---

## Testing Strategy

| Category | Location | Purpose |
|----------|----------|---------|
| State Switcher | `tests/switch-state.sh` | Switches untracked `tests/repo/` (+ `tests/remote/`) across 34 git states covering all 5 axes, divergence, conflicts, rebases, dirty ops, markers, branches, and LFS. |
| QC Coverage Matrix | `tests/QC-coverage-matrix.md` | Pandoc grid checklist (94 cases) verified with `cast --tables`; updated incrementally as each UI stage passes runtime QC. |
| Sandbox Repo | `tests/repo/`, `tests/remote/` (gitignored) | Isolated local repository and bare remote for runtime verification of `tit`. |

---

## Revision History

| Version | Date | Author | Changes |
|---------|------|--------|---------|
| 0.0.1 | 2026-11-29 | TELECASTER | Updated ARCHITECTURE.md for `jam_tui_bootstrap`, `jam::ModelLayout` promotion to `jam_data_structures`, `Source/parameters.md`, `Function::Map` dispatch, and removal of `TITTerminalProcessor`. |
| 0.0.1 | 2026-11-29 | TELECASTER | Folded `jam_tui_bootstrap` into `jam_tui` and promoted universal `jam::ViewManager`/`jam::ViewPanel` into `jam_gui` (KANJUT-safe). |
| 0.0.1 | 2026-11-29 | TELECASTER | Synced Stage 1/2 architecture: deleted `HeaderView`/`FooterView`, added `TITStyle`, `PanelLayout.html`, `ViewLayout.html`, `MenuView`, `BannerView`, `Separator`, `Spinner`, `File::Watcher` in `TITView`, `TITModel::getStyleTree()` per-property overlay, and `tests/remote/`. |
| 0.0.1 | 2026-11-29 | TELECASTER | Synced Sprint 25 seam: deleted `BrailleComponent`, added `jam::Svg::drawBraille()`, routed `TerminalGraphicsContext::drawImage()` via `TerminalBuffer::isUsingInlineImages()` / `TerminalComponentPeer::shouldUseInlineImages()`, unified `TerminalApp` onto `jam::CpuGraphicsEngine::getOrCreate()`, updated `BannerView` to quantized pure `g.drawImage()`, and added `carol/TRACKER.md`. |
| 0.0.1 | 2026-11-30 | TELECASTER | Synced Sprint 26 (Stage 3): `MenuView` LUT + `ListBoxModel::returnKeyPressed`, `TITView` `ApplicationCommandTarget` + scoped `jam::MessageBox`, `TITProcessor` `Function::Map` command/confirmation/quit dispatch (`systemRequestedQuit`), `cast` confirmation LUTs, single `~/.config/tit/theme.md`, single hierarchical `History` browser decision (Ruling 40), and `Chars::boxHorizontal` menu/header separators. |
| 0.0.1 | 2026-11-30 | TELECASTER | Synced Sprint 29: `ConsoleDocument` + zero-copy `TITStyle::getLineGraphics()` highlighting, 1-cell rounded `consolePane`, `map::EditorMode::prompt` single-line `InputView` + `SearchBar` SSOT (`jam::TextEditor::setText`), `TITGitProcessor::isValidUrl()` SSOT URL validator with Enter lock, `Doxyfile` + full `tit` header Doxygen, and provisional History UX noted for next-sprint review. |
| 0.0.1 | 2026-12-01 | TELECASTER | Synced Sprint 31: native JUCE ellipsis truncation (`juce-attributed-text-hook.patch` + `TerminalGraphicsContext::setTruncatedCells`), DEC 2026 `syncOutput` close in `TerminalComponentPeer`, split bracketed-paste framing in `TerminalAppProcessor`, `TimelinePane` dynamic SHA gap, vivid `--sage` (`#2EE86C`) green tokens, `git status --porcelain=v2 --branch` + parallel git queries, dedicated `fetchPool` → single-writer `pool` handoff with `directoryGeneration`, coalesced `Id::git` flush, and chunked `setRecords()`. |
*This document reflects the codebase as implemented. If code diverges, update this document.*

**JRENG!**