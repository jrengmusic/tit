# TIT - Architecture

**Status:** STABLE
**Last Updated:** 2026-12-20
**Version:** 0.0.1

---

## Document Scope

This document maps the implemented `tit` codebase.

- **SSOT Priority:** Codebase > `ARCHITECTURE.md` > `SPEC.md`.
- When this document and the code differ, the code is right. Update this document to match the code.
- Never change code to match this document.

---

## Project Overview

### Purpose
TIT (`tit`) is a terminal interface for Git built on C++17 and the clean-room JAM framework (`../jam`, zero JUCE dependencies). It detects repository state across five orthogonal axes (`GitEnvironment`, `WorkingTree`, `Timeline`, `Operation`, `Remote`) and renders directly to a terminal through `jam_tui`, `jam_gui_basics`, `jam::TerminalWindow`, and `jam::TerminalGraphicsContext`.

### Architecture Stance
- **Universal UI engine + TUI shell (`jam_gui_basics`, `jam_tui`):** `jam_gui_basics` supplies `Component`, `Registry`, `ViewManager`, `ViewPanel`, `FlexBox`, `CommandManager`, `MatrixComponent`, `PaneComponent`, `ListBox`, `TreeView`, `TextEditor`, and `MessageBox`. `jam_tui` supplies `TerminalApp`, `TerminalAppProcessor`, `TerminalView`, `TerminalPage`, `TerminalReader`, `ConsoleView`, `RunProcessor`, and `Spinner`.
- **Declarative HTML + FlexBox layouts:** Structural chrome (`Source/layout/PanelLayout.html` for `#HEADER` + `#FOOTER`) and split menu layout (`Source/layout/ViewLayout.html` for 50-50 `#menu` + `#banner`) load through `jam::HtmlDocument::getOrCreate` and `jam::ViewPanel::create` (`Source/TITView.cpp:38-52`).
- **StyleSheet-owned styling and metrics:** `TITStyle` (`Source/TITStyle.cpp`) registers static painters on `jam::StyleSheet`. Views read colours through `findColour()` and metrics through `StyleSheet::getMetric()`.
- **Data-driven model parameters:** `Source/parameters.md` (`## model`, `## git`, `## chain`) defines runtime state loaded into `TITModel` (`Source/TITModel.cpp:3-45`).
- **Direct lookup dispatch:** Property listeners and command handlers route through `jam::Function::Map` and `jam::HashMap` rather than imperative branch chains (`Source/TITProcessor.cpp`, `Source/TITView.cpp`, `Source/TITStyle.cpp`, `Source/TimelinePane.cpp`, `Source/FilesPane.cpp`, `Source/ViewerPane.cpp`).
- **CSS and Markdown config SSOT with overlay merge:** `ConfigModel` (`Source/ConfigModel.cpp:50-113`) seeds defaults from `Source/settings.md` and `Source/style.css` and overlays `~/.config/tit/settings.md` and `~/.config/tit/theme.md` via `jam::Properties::setValuesFrom` and `jam::Properties::addChildrenFrom`.

### Technology Stack
- **Language:** C++17
- **Framework:** JAM clean room (`../jam`: `jam_core`, `jam_events`, `jam_document`, `jam_web`, `jam_markdown`, `jam_style`, `jam_data_structures`, `jam_graphics`, `jam_gui_basics`, `jam_mermaid_diagram`, `jam_terminal`, `jam_markdown_graphics`, `jam_audio_devices`, `jam_tui`, `jam_fuzzy`, `jam_syntax_tree`)
- **Build System:** `cast` (`cast/spell.md`, `project-info.md`) generating `CMakeLists.txt` and `Source/generated/*`, built with CMake and Ninja.

---

## Module Structure

### Module Map

```
Source/Main.cpp (Application : public jam::TerminalApp — CLI dispatch + TerminalWindow host)
  └── Source/TITProcessor.{h,cpp} (TITProcessor : public jam::TerminalAppProcessor)
        ├── Source/TITModel.{h,cpp} (jam::SharedInstance<TITModel> — jam::Properties + atomic Parameters SSOT)
        ├── Source/ConfigModel.{h,cpp} (jam::SharedInstance<ConfigModel> — settings.md / theme.md overlay loader)
        ├── Source/TITGitProcessor.{h,cpp} (5-axis git detection + pool/fetchPool/queryPool + jam::RunProcessor)
        └── createView() ──▶ Source/TITView.{h,cpp} (TITView : public jam::TerminalView)
                               ├── Source/TITStyle.{h,cpp} (static painters on jam::StyleSheet)
                               ├── panel : jam::ViewPanel (Source/layout/PanelLayout.html)
                               ├── editor : jam::ViewPanel (Source/layout/ViewLayout.html: MenuView + BannerView)
                               ├── consolePane : jam::PaneComponent hosting jam::ConsoleView
                               ├── inputView : Source/InputView.{h,cpp}
                               ├── historyView : Source/HistoryView.{h,cpp} (TimelinePane, FilesPane, ViewerPane, SearchBar, CommitInspectModal, HelpModal)
                               ├── branchView : Source/BranchView.{h,cpp}
                               ├── conflictView : Source/ConflictView.{h,cpp} (2×2 Ours/Theirs MatrixComponent)
                               ├── rebaseView : Source/RebaseView.{h,cpp}
                               └── setupWizardView : Source/SetupWizardView.{h,cpp}
```

### Module Inventory

| Module | Location | Responsibility | Dependencies |
|---|---|---|---|
| Application Host | `Source/Main.cpp` | CLI dispatch (`--version`, `--help`, unknown flag diagnostics), environment setup (`GIT_TERMINAL_PROMPT=0`, `GIT_EDITOR=true`), and `jam::TerminalApp` lifecycle. | `TITProcessor`, `Logo`, `jam_tui` |
| State & Config Models | `Source/TITModel.{h,cpp}`, `Source/ConfigModel.{h,cpp}` | Owns runtime `jam::Properties` tree, atomic parameter slots (`Source/parameters.md`), and `~/.config/tit/{settings,theme}.md` overlay validation. | `jam_data_structures`, `jam_markdown`, `jam_web`, `jam_style` |
| Processors | `Source/TITProcessor.{h,cpp}`, `Source/TITGitProcessor.{h,cpp}` | Orchestrates commands, confirmations, modes, header/footer state, 5-axis git queries, lock-free `ByteFIFO` record feeds, and `jam::RunProcessor` PTY chains (`console`, `patch`, `ours`, `theirs`). | `TITModel`, `ConfigModel`, `jam_tui`, `jam_terminal`, `jam_core` |
| Shell & Chrome Views | `Source/TITView.{h,cpp}`, `Source/TITStyle.{h,cpp}`, `Source/MenuView.{h,cpp}`, `Source/BannerView.{h,cpp}`, `Source/Logo.{h,cpp}`, `Source/Separator.{h,cpp}`, `Source/Spinner.{h,cpp}` | Root terminal view, `File::Watcher` live reload, `StyleSheet` painters, menu list, SVG/braille banner, header separator and spinner. | `TITProcessor`, `TITModel`, `ConfigModel`, `jam_tui`, `jam_gui_basics`, `jam_graphics` |
| Interactive Views | `Source/InputView.{h,cpp}`, `Source/HistoryView.{h,cpp}`, `Source/TimelinePane.{h,cpp}`, `Source/FilesPane.{h,cpp}`, `Source/ViewerPane.{h,cpp}`, `Source/SearchBar.{h,cpp}`, `Source/CommitInspectModal.{h,cpp}`, `Source/HelpModal.{h,cpp}`, `Source/BranchView.{h,cpp}`, `Source/ConflictView.{h,cpp}`, `Source/RebaseView.{h,cpp}`, `Source/SetupWizardView.{h,cpp}`, `Source/ListNavigation.{h,cpp}` | Vim-core input/prompt view, 2-pane history browser with fuzzy filter (`jam_fuzzy`), 2-pane branch picker, 2×2 Ours/Theirs conflict resolver, interactive rebase list, SSH setup wizard, and shared row-navigation delta helper. | `TITModel`, `TITStyle`, `jam_tui`, `jam_gui_basics`, `jam_fuzzy`, `jam_terminal` |
| Generated Vocabulary | `Source/generated/`, `cast/*.md`, `project-info.md` | Cast-generated `Id::*`, `files::*`, `text::*`, `map::*`, `ProjectInfo`, `HELP.md` frames, and `CMakeLists.txt`. | `cast`, `../jam/cast/` |
| Conformance Suite | `test/Source/{Main,Harness,FixtureStage,BaselineStore,TextNormalizer}.{h,cpp}`, `test/cases.md`, `tests/switch-state.sh` | Automated C++ PTY + CLI conformance harness running 53 cases across 35 deterministic repository fixtures. | `jam_tui`, `jam_terminal`, `jam_markdown`, `jam_core` |

---

## Layer Separation Rules

```
Layer 1: Generated Vocabulary & Manifests (cast/, project-info.md, Source/parameters.md, Source/style.css, Source/settings.md, Source/menu.md, Source/layout/*.html)
Layer 2: Model (TITModel, ConfigModel)
Layer 3: Processors (TITProcessor, TITGitProcessor, jam::RunProcessor)
Layer 4: Views & Style (TITView, TITStyle, and child views/panes)
Layer 5: Application Host (Source/Main.cpp)
```

- **Host → Processor:** Allowed: `createProcessor()`, `prepare()`, `createView()`, `applyKeyPresses()`, `chainEvents` (`Source/Main.cpp:133-155`). Forbidden: including `TITView.h` or owning `StyleSheet`/`TITModel`.
- **Processor → Model:** Allowed: `storeValue` on worker threads, `setValue` / `Properties::setProperty` on message thread, `jam::Properties::Listener` dispatch (`Source/TITProcessor.cpp:1104-1218`). Forbidden: calling `jam::Component` or `jam::StyleSheet` outside `createView()` and metric queries.
- **View → Model / Processor / Style:** Allowed: listen to `jam::Properties`, read colours via `findColour()` and metrics via `StyleSheet::getMetric()`, invoke commands through `jam::CommandManager` (`Source/TITView.cpp:201-231`). Forbidden: spawning `git`, owning domain timers, or duplicating repository state.

---

## Design Patterns in Use

- **`jam::Function::Map` Dispatch:** Used for O(1) command, event, and painter routing with zero imperative switch/branch chains. Call sites: `Source/TITProcessor.cpp:138,277,1104`, `Source/TITView.cpp:119`, `Source/TITStyle.cpp:32`, `Source/TimelinePane.cpp:161`, `Source/FilesPane.cpp:162`, `Source/ViewerPane.cpp:115`, `Source/SetupWizardView.cpp:43`. Why: MANIFESTO **L** (3-branch max) and **S** (SSOT).
- **`jam::SharedInstance` Ownership:** Used to hold process-scoped `TITModel` and `ConfigModel` instances without threading raw references through every constructor. Call sites: `Source/TITProcessor.h:229-230`, `Source/TITModel.h:11`, `Source/ConfigModel.h:23`. Why: MANIFESTO **E** (Encapsulation) and CODING.md (no non-owning raw pointer members).
- **`jam::MatrixComponent` + `jam::PaneComponent` Multi-Pane Views:** Used for resizable, keyboard-navigable multi-pane views (`HistoryView`, `BranchView`, `ConflictView`). Call sites: `Source/HistoryView.cpp:15`, `Source/BranchView.cpp:15`, `Source/ConflictView.cpp:257`. Why: Reuses `jam_gui_basics` layout and focus engine (`Ctrl+h/j/k/l` owned by `jam::map::MatrixCommandId`).
- **Lock-Free `jam::ByteFIFO` Record Streaming:** Used for background git query feeds into the message thread without blocking UI paint. Call sites: `Source/TITGitProcessor.h:524`, `Source/TITGitProcessor.cpp:205,1470`, `Source/TITProcessor.cpp:1112`. Why: MANIFESTO **B** (Bounded) and `PLAN-jam-clean-room-juce.md` Table D.

---

## Interface Contracts

- **`TITProcessor` ↔ `TITView`:** `TITProcessor::createView()` (`Source/TITProcessor.cpp`) constructs `TITView (*this)`. `TITView` routes `jam::CommandTarget::perform` (`Source/TITView.cpp:216-231`) to `TITProcessor::perform` / `performInput` and modal results to `modalStateFinished`. Message thread only.
- **`TITGitProcessor` ↔ `TITModel`:** Worker threads write atomic slots via `TITModel::storeValue` and stream structured records through `jam::ByteFIFO records`, signalling `Id::numRecords`. Message thread drains records in `TITGitProcessor::setRecords()` (`Source/TITProcessor.cpp:1112`) and updates `jam::Properties`.
- **`ConflictView` ↔ `TITProcessor`:** `ConflictView` receives `std::array<std::reference_wrapper<jam::TerminalProcessor::Getters>, 2>` and `Events` for Ours (0) and Theirs (1) (`Source/ConflictView.h:20-21`, `Source/TITView.cpp:74-75`). `Space` triggers `map::CommandId::conflictSpace` only when `focusedPane` is `oursFiles` or `theirsFiles` (`Source/TITProcessor.cpp:1986-2016`).

---

## Data Flow

- **Repository state update:** Trigger: startup `prepare()`, git command exit (`Id::numShellExits`), or `autoUpdateTimer` tick (`Source/TITProcessor.cpp:223`). Path: `TITGitProcessor::update()` submits jobs to `pool` (local status + `queryPool` parallel sub-queries) and `fetchPool` (remote fetch) → writes atomic parameters + `ByteFIFO records` → `Model` flushes dirty parameters on message thread → `TITProcessor::propertyChanged` updates header, footer, and menu (`Source/TITProcessor.cpp:1104-1218`) → views repaint. Failure mode: unreachable remote sets `Id::isRemoteReachable = false` and shows cached state (`text::Footer::remoteUnreachable`).
- **Command execution:** Trigger: keypress in `TerminalAppProcessor` `ByteFIFO` → `CommandManager` → `TITView::perform` → `TITProcessor::perform` / `performInput` → `TITProcessor::runGit` switches mode to `console` and runs commands in `TITGitProcessor::console` (`jam::RunProcessor`) → exit increments `Id::numShellExits` → `git.setShellExit()` triggers refresh. Failure mode: non-zero exit keeps console open with `text::Footer::consoleFailed`.

---

## State Management

- **Owner:** `TITModel` (`Source/TITModel.{h,cpp}`) owns all runtime state in its `jam::Properties` tree and atomic `Parameters`. `ConfigModel` (`Source/ConfigModel.{h,cpp}`) owns persistent config overlay state.
- **Persistence:** `~/.config/tit/settings.md` and `~/.config/tit/theme.md`, watched live by `TITView::fileChanged` (`Source/TITView.cpp:183-194`).
- **Propagation:** Unidirectional `Model` → `jam::Properties::Listener` → Views. Views never hold authoritative git state.

---

## Threading Model

- **`TITGitProcessor::pool` (1 thread, `Source/TITGitProcessor.h:562`):** Sole producer for local git queries (`git status --porcelain=v2 --branch`) and lock-free SPSC `jam::ByteFIFO records`. Never mutates `jam::Properties` directly.
- **`TITGitProcessor::queryPool` (3 threads, `Source/TITGitProcessor.h:514,563`):** Executes bounded parallel read sub-queries (`getHistoryText`, `remote`, `stash`) joined via `queryPool.waitForAllJobs()` before `pool` finishes a query.
- **`TITGitProcessor::fetchPool` (1 thread, `Source/TITGitProcessor.h:564`):** Runs network `git fetch --quiet` without blocking local queries; hands off post-fetch refresh under monotonic `directoryGeneration` ABA guard.
- **Virtual device thread (`jam::TerminalAppProcessor`):** Drives `jam::VirtualDevice` clock, reads terminal bytes into lock-free `ByteFIFO keyPresses`, and stores `winsize` / `numKeyPresses` atomically.
- **Message thread (`jam::TerminalApp`, `TITProcessor`, `TITView`):** Drains `keyPresses` and chunked `records`, flushes dirty atomic parameters into `jam::Properties`, and paints with balanced DEC 2026 synchronized output (`\x1b[?2026h` / `\x1b[?2026l`).

---

## Dependency Graph

```
Main.cpp ──▶ TITProcessor ──▶ TITGitProcessor ──▶ TITModel, jam_tui, jam_terminal, jam_core
                 │
                 ├──▶ ConfigModel ──▶ jam_data_structures, jam_markdown, jam_web, jam_style
                 └──▶ TITView ──▶ TITStyle, child views ──▶ jam_tui, jam_gui_basics, jam_fuzzy, jam_graphics
```

- **Allowed:** Higher layers depend on lower layers; all `Source/` depends on `../jam` modules and `Source/generated/`.
- **Forbidden:** Zero `juce::`, `JUCE_`, or `JuceHeader` tokens; `Main.cpp` never includes `TITView.h`; `TITProcessor` never includes UI views other than `TITView.h` for `createView()`.
- **Violation detection:** `carol_ling` `workspaceSymbol` / `saw find` for `juce::` or `JUCE_` returns 0 matches across `Source/`, `cast/`, `test/`, and `CMakeLists.txt`.

---

## File Structure

- `Source/` — application C++ headers and `.cpp` files (one object, one header + one `.cpp`), manifests (`parameters.md`, `settings.md`, `menu.md`, `style.css`, `theme.md`, `HELP.md`, `layout/*.html`), and `Source/generated/`.
- `cast/` — CAST input tables (`identifiers.md`, `text.md`, `files.md`, `git.md`, `spell.md`, `cmake.cast`, `source.cast`, `installer.cast`).
- `help/` — `HelpFrames.cpp` build-time tool generating terminal help frames into `BinaryData`.
- `test/` — C++ conformance test harness (`test/Source/`, `test/cases.md`, `test/baseline/`, `test/cast/`).
- `tests/` — `switch-state.sh` (35 deterministic git fixtures) and `QC-coverage-matrix.md`.

---

## Key Design Decisions

- **2026-12-19 — Pure JAM clean-room migration (Stage 4):** Replaced all JUCE 8 dependencies in `tit` and its transitive JAM modules (`jam_fuzzy`, `jam_profiler`, `jam_animation`, `jam_finder`) with JAM clean-room implementations and replaced shell/Lua tests with `tit/test/` C++ conformance suite. Rationale: `jam/PLAN-jam-clean-room-juce.md` Stage 4.
- **2026-12-20 — Amend immediately force-pushes with lease:** `amend` and `editCommitMessage` always append `git push --progress --force-with-lease` when `Id::remote == map::Remote::hasRemote` (`Source/TITProcessor.cpp:1551-1566`). Rationale: ARCHITECT directive ("amend is amend, always replace HEAD").
- **2026-12-20 — 2×2 Ours/Theirs Conflict Resolver:** Dropped `BASE` stage; layout is 2 rows × 2 columns (`oursFiles` | `theirsFiles` over `oursPreview` | `theirsPreview`) and `Space` toggles resolution only in file list panes (`Source/ConflictView.cpp:257-305`, `Source/TITProcessor.cpp:1986-2016`). Rationale: ARCHITECT directive.

---

## Anti-Patterns Avoided

- **Public `Model::flush()`:** Forbidden by ARCHITECT ruling (2026-12-18). `Model::setValue()` flushes internally on the message thread.
- **Shadow state / machinery flags in views:** `ConflictView` derives next pane index from `paneUuids` (`Source/ConflictView.cpp:289-292`) instead of storing mutable call-order counters.
- **Out-parameters and raw STL containers:** `CommandTarget` returns values; `jam::Array`, `jam::HashMap`, `jam::FixedSizeFunction`, and `jam::ThreadPool` replace `std::vector`, `std::function`, and `std::async`.

---

## Extension Points

- **Adding a git command:** Add `CommandId` in `cast/identifiers.md`, menu/key rows in `Source/menu.md` and `Source/settings.md`, git command string in `cast/git.md`, regenerate via `cast cast/spell.md`, then register the handler in `TITProcessor::registerCommands()` (`Source/TITProcessor.cpp`).
- **Adding a conformance test case:** Add a fixture state in `tests/switch-state.sh` (if needed), add one row to `test/cases.md`, record baseline with `tit_test <binary> --record`, and verify deterministic replay.

---

## Known Limitations

- Windows build of the pure-JAM `tit` cutover is open (macOS verified).
- `cli-02` / `cli-03` braille logo renders 3 antialiased dot differences vs JUCE `SoftwareImageType` due to `jam::CpuGraphicsEngine` coverage antialiasing.

---

## Glossary

| Term | Definition |
|---|---|
| 5-Axis State | Orthogonal git state tuple: `GitEnvironment`, `WorkingTree`, `Timeline`, `Operation`, `Remote`. |
| Clean-Room JAM | Native C++17 framework (`../jam`) implementing core, events, data structures, graphics, GUI, terminal, TUI, and fuzzy matching with zero JUCE dependency. |
| CAST | Table-driven code and build generator (`../cast`) consuming `project-info.md` and `cast/*.md`. |
| Conformance Suite | `tit_test` binary in `test/` that replays 53 CLI and PTY scenarios against recorded baselines. |

---

## Open Questions

None.
