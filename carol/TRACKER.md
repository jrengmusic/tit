# TIT — Live Feature & Continuation Tracker

**SSOT Priority:** Codebase > `ARCHITECTURE.md` > `SPEC.md`
**Last Audited:** 2026-12-20 (Stage 4 JUCE-free cutover + adversarial audit)
**Build Status:** Pure JAM (zero JUCE dependencies). Release and Debug builds clean on macOS; C++ conformance test suite (`test/`) covers 53 cases across 35 repository states.

---

## 1. Stage Summary

| Stage | Scope | Status | Evidence |
|---|---|---|---|
| **Stage 0** | Core Engine, Model, Config, 5-Axis Git, PTY Runner, Inline/Braille Seam | **Done** | `Source/Main.cpp`, `Source/TITModel.{h,cpp}`, `Source/ConfigModel.{h,cpp}`, `Source/TITGitProcessor.{h,cpp}`, `../jam/jam_tui/`, `../jam/jam_terminal/` |
| **Stage 1** | Header, Footer, Chrome, Min-Size Gate, Live Config/Theme Reload | **Done** | `Source/layout/PanelLayout.html`, `Source/TITView.{h,cpp}`, `Source/TITStyle.{h,cpp}`, `Source/Separator.{h,cpp}`, `Source/Spinner.{h,cpp}` |
| **Stage 2** | Menu & Banner Display, Responsive Split, Aspect-Correct SVG/Braille | **Done** | `Source/layout/ViewLayout.html`, `Source/MenuView.{h,cpp}`, `Source/BannerView.{h,cpp}`, `Source/Logo.{h,cpp}`, `Source/TITProcessor.cpp` |
| **Stage 3** | Menu Command Execution, Shortcuts, Quit/Modal Confirmations, Preferences Toggles | **Done** | `Source/MenuView.{h,cpp}`, `Source/TITView.{h,cpp}`, `Source/TITProcessor.{h,cpp}`, `Source/TITModel.{h,cpp}`, `../jam/jam_gui_basics/windows/jam_MessageBox.{h,cpp}` |
| **Stage 4** | Lock-Free `ConsoleView`, `InputView`, Two-Pane `MatrixComponent` Git History Explorer, 1-Cell Scrollbar, Audit & Doxygen | **Done** | `Source/InputView.{h,cpp}`, `Source/HistoryView.{h,cpp}`, `Source/TimelinePane.{h,cpp}`, `Source/FilesPane.{h,cpp}`, `Source/ViewerPane.{h,cpp}`, `Source/SearchBar.{h,cpp}`, `Source/CommitInspectModal.{h,cpp}`, `Source/HelpModal.{h,cpp}` |
| **Stage 4b** | Branch Picker, 2×2 Conflict Resolver (Ours/Theirs), Interactive Rebase, Setup Wizard, Amend Force-Push-With-Lease & Auto-Update Timer | **Done** | `Source/BranchView.{h,cpp}`, `Source/ConflictView.{h,cpp}`, `Source/RebaseView.{h,cpp}`, `Source/SetupWizardView.{h,cpp}`, `Source/ListNavigation.{h,cpp}`, `Source/TITProcessor.cpp`, `Source/TITGitProcessor.cpp` |
| **Stage 4 JUCE-Free** | Clean-room JAM migration (`jam_core`, `jam_events`, `jam_data_structures`, `jam_graphics`, `jam_gui_basics`, `jam_terminal`, `jam_tui`, `jam_fuzzy`, `jam_syntax_tree`) + C++ Conformance Suite | **Done (macOS; Windows open)** | `project-info.md`, `cast/spell.md`, `cast/cmake.cast`, `test/Source/`, `test/cases.md`, `tests/switch-state.sh` |
| **Stage 5** | Runtime QC Coverage Matrix (`tests/QC-coverage-matrix.md`) | **In Progress** | `test/` C++ conformance harness covers 53 automated cases across 35 states; manual QC matrix remains for interactive checks |

---

## 2. Feature Matrix

### 2.1 CLI, Startup & Configuration (`SPEC.md` §5.2, §5.18, §7)

| Feature | Status | Codebase Evidence | Notes / Gap |
|---|---|---|---|
| `--version`, `--help`, unknown flag diagnostics | **Done** | `Source/Main.cpp:42-126` | TTY clears screen and draws `Svg::drawBraille(getLogo())` + `HELP.md` frames |
| `GIT_TERMINAL_PROMPT=0`, `GIT_EDITOR=true` | **Done** | `Source/Main.cpp:139-148` | Applied in `Application::prepareEnvironment()` |
| Stale `.git/index.lock` & marker cleanup | **Done** | `Source/TITProcessor.cpp:217`, `Source/TITGitProcessor.cpp` | Runs on `TITProcessor::prepare()` and `git.update()` |
| `~/.config/tit/settings.md` & `~/.config/tit/theme.md` | **Done** | `Source/ConfigModel.{h,cpp}`, `Source/settings.md`, `Source/style.css` | Single `theme.md` per-property overlay merge onto `style.css`; validation errors shown in footer |
| Live config & theme reload (`File::Watcher`) | **Done** | `Source/TITView.cpp:183-194` | Watches `~/.config/tit/` for `.md` edits |
| Startup `GitEnvironment` check & Setup Wizard (`SPEC` §5.2.1–5.2.2) | **Done** | `Source/SetupWizardView.{h,cpp}`, `Source/TITProcessor.cpp`, `Source/TITGitProcessor.cpp` | Wired end-to-end with SSH key generation, clipboard copy, and `~/.ssh/config` setup |
| Auto-update timer (`SPEC` §5.2.7) | **Done** | `Source/TITProcessor.h:227`, `Source/TITProcessor.cpp:222-223` | `CallbackTimer autoUpdateTimer` polls on configured `autoUpdate` / `updateInterval` preferences |

### 2.2 State Model & Git Engine (`SPEC.md` §4, §5.4, §5.6–5.14)

| Feature | Status | Codebase Evidence | Notes / Gap |
|---|---|---|---|
| 5-axis detection (`GitEnvironment`, `WorkingTree`, `Timeline`, `Operation`, `Remote`) + `IsTitTimeTravel` | **Done** | `Source/TITGitProcessor.{h,cpp}` | Background `jam::ThreadPool` (`pool`, `fetchPool`, `queryPool`) writes atomic parameters to `TITModel` |
| LFS detection & post-reset checkout (`SPEC` §4.2, §5.4) | **Done** | `Source/TITGitProcessor.cpp` | Header displays LFS status; footer warns when LFS binary missing |
| Lock-free async feeds (`ByteFIFO records` -> `feedCompletion`) | **Done** | `Source/TITGitProcessor.{h,cpp}` | Single `jam::ByteFIFO` -> `feedCompletion` pipeline drained via `setRecords()` |
| All git command builders (normal, amend + `--force-with-lease`, remote, dirty-op, time-travel, pin, merge, 2-way conflict, rebase, branch, init/clone) | **Done** | `Source/TITGitProcessor.{h,cpp}`, `Source/TITProcessor.cpp:1551-1566` | Amend and edit commit message immediately force-push with lease when a remote exists |
| Lock-free PTY command execution (`jam::RunProcessor`) | **Done** | `Source/TITGitProcessor.h` (`console`, `patch`, `versions`) | Pure JAM `jam::RunProcessor` owns PTY child streams |

### 2.3 UI Chrome & Rendering (`SPEC.md` §5.15, §5.18, §6.6)

| Feature | Status | Codebase Evidence | Notes / Gap |
|---|---|---|---|
| Header (`#HEADER`) & Footer (`#FOOTER`) | **Done** | `Source/layout/PanelLayout.html`, `Source/TITProcessor.cpp`, `Source/TITStyle.{h,cpp}` | No-op footer writes skipped |
| Minimum terminal size gate (`70 x 20`) | **Done** | `Source/TITView.cpp` | Metrics read via `StyleSheet::getMetric()` |
| Inline image (OSC 1337) vs. `Svg::drawBraille()` seam | **Done** | `../jam/jam_terminal/graphics/jam_TerminalGraphicsContext.cpp`, `../jam/jam_gui_basics/windows/jam_TerminalComponentPeer.cpp` | Automatic braille fallback |
| 1-cell terminal scrollbar & focus-aware pane outlines | **Done** | `../jam/jam_terminal/style/jam_StyleTerminal.{h,cpp}`, `../jam/jam_gui_basics/layout/jam_PaneComponent.{h,cpp}` | `PaneComponent` updates focus outline immediately |

### 2.4 Menus, Commands & Interactive Views (`SPEC.md` §5.1, §5.3, §5.5–5.14, §5.16, §6)

| Feature | Status | Codebase Evidence | Notes / Gap |
|---|---|---|---|
| Menu model, execution, shortcuts, preferences, quit/modal confirmations | **Done** | `Source/MenuView.{h,cpp}`, `Source/TITView.{h,cpp}`, `Source/TITProcessor.{h,cpp}` | Stage 3 complete |
| Lock-free Console View (`SPEC` §5.3) | **Done** | `../jam/jam_tui/view/jam_ConsoleView.{h,cpp}`, `Source/TITView.cpp`, `Source/TITProcessor.cpp` | Mounted in `TITView`; foreground git commands stream via `runGit()` |
| Text Input View (`SPEC` §5.5) | **Done** | `Source/InputView.{h,cpp}`, `Source/TITModel.cpp`, `Source/TITView.cpp`, `Source/TITProcessor.cpp` | Full `jam::TextEditor` vim core parity and single-line prompt mode |
| Two-Pane Git History Explorer (`SPEC` §5.11) | **Done** | `Source/HistoryView.{h,cpp}`, `Source/TimelinePane.{h,cpp}`, `Source/FilesPane.{h,cpp}`, `Source/ViewerPane.{h,cpp}`, `Source/SearchBar.{h,cpp}`, `Source/CommitInspectModal.{h,cpp}`, `Source/HelpModal.{h,cpp}` | Built on `jam::MatrixComponent` (`browse`/`inspect`) + `jam::Fuzzy::Pattern` |
| Branch Picker (`SPEC` §5.7–5.8) | **Done** | `Source/BranchView.{h,cpp}`, `Source/TITProcessor.cpp:1814-1982` | 2-pane `jam::MatrixComponent` wired for switch, add, merge, rebase, delete |
| 2×2 Conflict Resolver (`SPEC` §5.12) | **Done** | `Source/ConflictView.{h,cpp}`, `Source/TITProcessor.cpp:1984-2032` | 2 rows × 2 columns (Ours / Theirs); `Space` toggles choice in file lists only |
| Interactive Rebase UI (`SPEC` §5.14) | **Done** | `Source/RebaseView.{h,cpp}`, `Source/TITProcessor.cpp:2034-2090` | Wired for squash, fixup, reword, drop, move up/down, apply |
| Automated C++ Conformance Suite | **Done** | `test/Source/{Main,Harness,FixtureStage,BaselineStore,TextNormalizer}.{h,cpp}`, `test/cases.md` | 53 cases across 35 `tests/switch-state.sh` fixtures including Unicode NFD/fullwidth fuzzy matching |
