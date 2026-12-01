# TIT — Live Feature & Continuation Tracker

**SSOT Priority:** Codebase > `ARCHITECTURE.md` > `SPEC.md`  
**Last Audited:** 2026-12-01 (after Sprint 31)  
**Build Status:** Release clean (exit `0`, zero warnings, installed to `~/.local/bin/tit`), Doxygen clean (`0` warnings across all touched headers), startup `217–257 ms` Release, menu switch `0–3 ms`, bracketed paste `0 ms` delta
This tracker replaces the retired multi-part `PLAN-tit-*` documents. The current implementation (`jam_gui` universal `ViewPanel` HTML/FlexBox + `jam::MatrixComponent` + `jam_tui` + `TITStyle` + `TerminalGraphicsContext::drawImage` seam + `CpuGraphicsEngine`) **is the vision**. Every status below is audited directly against `Source/` and `../jam/`.

---

## 1. Stage Summary

| Stage | Scope | Status | Evidence |
|---|---|---|---|
| **Stage 0** | Core Engine, Model, Config, 5-Axis Git, PTY Runner, Inline/Braille Seam | **Done** | `Source/Main.cpp`, `Source/TITModel.{h,cpp}`, `Source/TITGitProcessor.{h,cpp}`, `Source/TITRunProcessor.{h,cpp}`, `../jam/jam_tui/`, `../jam/jam_terminal/` |
| **Stage 1** | Header, Footer, Chrome, Min-Size Gate, Live Config/Theme Reload | **Done** | `Source/layout/PanelLayout.html`, `Source/TITView.{h,cpp}`, `Source/TITStyle.{h,cpp}`, `Source/Separator.{h,cpp}`, `Source/Spinner.{h,cpp}` |
| **Stage 2** | Menu & Banner Display, Responsive Split, Aspect-Correct SVG/Braille | **Done** | `Source/layout/ViewLayout.html`, `Source/MenuView.{h,cpp}`, `Source/BannerView.{h,cpp}`, `Source/Logo.{h,cpp}`, `Source/TITProcessor.cpp:setMenu` |
| **Stage 3** | Menu Command Execution, Shortcuts, Quit/Modal Confirmations, Preferences Toggles | **Done** | `Source/MenuView.{h,cpp}`, `Source/TITView.{h,cpp}`, `Source/TITProcessor.{h,cpp}`, `Source/TITModel.{h,cpp}`, `Source/TITRunProcessor.cpp`, `../jam/jam_gui/windows/jam_MessageBox.{h,cpp}`, `../jam/jam_tui/processor/jam_TerminalAppProcessor.{h,cpp}` |
| **Stage 4** | Lock-Free `ConsoleView`, `InputView`, Two-Pane `MatrixComponent` Git History Explorer, 1-Cell Scrollbar, `< 1s` Startup, Audit & Doxygen | **Done (History UX Review Next Sprint)** | `Source/ConsoleView.{h,cpp}`, `Source/InputView.{h,cpp}`, `Source/HistoryView.{h,cpp}`, `Source/TimelinePane.{h,cpp}`, `Source/FilesPane.{h,cpp}`, `Source/ViewerPane.{h,cpp}`, `Source/SearchBar.{h,cpp}`, `Source/CommitInspectModal.{h,cpp}`, `Source/HelpModal.{h,cpp}`, `Source/TITProcessor.{h,cpp}`, `Source/TITGitProcessor.{h,cpp}`, `../jam/jam_gui/layout/jam_PaneComponent.{h,cpp}`, `../jam/jam_terminal/style/jam_StyleTerminal.{h,cpp}` |
| **Stage 4b** | Branch Picker, Conflict Resolver, Interactive Rebase, Setup Wizard & Auto-Update Timer | **Not Started** | Backend git builders exist in `TITGitProcessor`; views (`BranchView`, `ConflictView`, `TextView`) await wiring |
| **Stage 5** | Runtime QC Coverage Matrix (`tests/QC-coverage-matrix.md`) | **Not Started (0 / 94)** | `tests/switch-state.sh` (34 states) + `tests/repo/` + `tests/remote/` ready; 0 rows marked `[x]` |

---

## 2. Feature Matrix

### 2.1 CLI, Startup & Configuration (`SPEC.md` §5.2, §5.18, §7)

| Feature | Status | Codebase Evidence | Notes / Gap |
|---|---|---|---|
| `--version`, `--help`, unknown flag diagnostics | **Done** | `Source/Main.cpp:25-115` | TTY clears screen and draws `Svg::drawBraille(getLogo())` + `HELP.md` frames |
| `GIT_TERMINAL_PROMPT=0`, `GIT_EDITOR=true` | **Done** | `Source/Main.cpp:139-148` | Applied in `Application::prepareEnvironment()` |
| Stale `.git/index.lock` & marker cleanup | **Done** | `Source/TITProcessor.cpp`, `Source/TITGitProcessor.cpp` | Runs on `TITProcessor::prepare()` and `git.update()` |
| `~/.config/tit/settings.md` & `~/.config/tit/theme.md` | **Done** | `Source/TITModel.{h,cpp}`, `Source/settings.md`, `Source/style.css` | Single `theme.md` per-property overlay merge onto `style.css`; validation errors shown in footer |
| Live config & theme reload (`File::Watcher`) | **Done** | `Source/TITView.cpp` | Watches `~/.config/tit/` for `.md` edits |
| Sub-second startup (`< 1s`) | **Done** | `Source/TITGitProcessor.cpp`, `Source/TITRunProcessor.cpp` | Metadata-only `historyLog`, on-demand cached `readCommitFiles()`, lazy `patch`/`versions` PTY prepare, batched `flushRecords()`; verified `731ms` Debug via `scout` |
| Startup `GitEnvironment` check & Setup Wizard (`SPEC` §5.2.1–5.2.2) | **Partial** | `TITGitProcessor::getGitEnvironment()`, `addSshKey()`, `addSshConfig()` | Backend detection & SSH keygen exist; setup wizard UI flow deferred to Stage 4b |
| Auto-update timer (`SPEC` §5.2.7) | **Missing** | `Source/settings.md` (`autoUpdate`, `updateInterval`) | Preferences stored in model; periodic background poll trigger deferred to Stage 4b |

### 2.2 State Model & Git Engine (`SPEC.md` §4, §5.4, §5.6–5.14)

| Feature | Status | Codebase Evidence | Notes / Gap |
|---|---|---|---|
| 5-axis detection (`GitEnvironment`, `WorkingTree`, `Timeline`, `Operation`, `Remote`) + `IsTitTimeTravel` | **Done** | `Source/TITGitProcessor.{h,cpp}` | Background `ThreadPool` writes atomic parameters to `TITModel` |
| LFS detection & post-reset checkout (`SPEC` §4.2, §5.4) | **Done (Backend)** | `TITGitProcessor::setLfsRows()`, `setLfsFilters()`, `isLfsReady()` | Header displays LFS status; footer warns when LFS binary missing |
| Lock-free async feeds (`ByteFIFO records` -> `feedCompletion`) | **Done** | `TITGitProcessor::{read,readChanges,readIncomingOutgoing,readCommitFiles,readAllFiles,readFileHistory,readCompare,readFilePreview,readConflicts,readBranches,readRebase,readVersions}` | Single `ByteFIFO` -> `feedCompletion` pipeline (zero `callAsync`, zero fake-carrier structs); drained via `setRecords()` |
| All git command builders (normal, remote, dirty-op, time-travel, pin, merge, conflict, rebase, branch, init/clone) | **Done** | `Source/TITGitProcessor.h` | Complete command builders + full Doxygen coverage |
| Lock-free PTY command execution (`TITRunProcessor`) | **Done** | `Source/TITRunProcessor.{h,cpp}`, `TITGitProcessor::{console,patch,versions}` | Single atomic `resetBuffer()`, continuous `triggerAsyncUpdate()` drain, lazy `prepare()` on first `run()` |

### 2.3 UI Chrome & Rendering (`SPEC.md` §5.15, §5.18, §6.6)

| Feature | Status | Codebase Evidence | Notes / Gap |
|---|---|---|---|
| Header (`#HEADER`) & Footer (`#FOOTER`) | **Done** | `Source/layout/PanelLayout.html`, `Source/TITProcessor.cpp`, `Source/TITStyle.{h,cpp}` | No-op footer writes skipped; State 1 History scrolling never flickers `#HEADER` |
| Minimum terminal size gate (`70 x 20`) | **Done** | `Source/TITView.cpp` | Metrics read via `StyleCustom::getMetric()` |
| Inline image (OSC 1337) vs. `Svg::drawBraille()` seam | **Done** | `../jam/jam_terminal/graphics/jam_TerminalGraphicsContext.cpp`, `../jam/jam_gui/windows/jam_TerminalComponentPeer.cpp` | Automatic braille fallback |
| 1-cell terminal scrollbar & focus-aware pane outlines | **Done** | `../jam/jam_terminal/style/jam_StyleTerminal.{h,cpp}`, `../jam/jam_gui/layout/jam_PaneComponent.{h,cpp}` | `drawScrollbar()` paints 1-cell thumb first on blank cells then track; `PaneComponent::focusOfChildComponentChanged()` repaints outline immediately |

### 2.4 Menus, Commands & Interactive Views (`SPEC.md` §5.1, §5.3, §5.5–5.14, §5.16, §6)

| Feature | Status | Codebase Evidence | Notes / Gap |
|---|---|---|---|
| Menu model, execution, shortcuts, preferences, quit/modal confirmations | **Done** | `Source/MenuView.{h,cpp}`, `Source/TITView.{h,cpp}`, `Source/TITProcessor.{h,cpp}` | Stage 3 complete |
| Lock-free Console View (`SPEC` §5.3) | **Done** | `Source/ConsoleView.{h,cpp}`, `Source/TITView.cpp`, `Source/TITProcessor.cpp` | Mounted in `TITView`; foreground git commands stream via `runGit()` |
| Text Input View (`SPEC` §5.5) | **Done** | `Source/InputView.{h,cpp}`, `Source/TITModel.cpp`, `Source/TITView.cpp`, `Source/TITProcessor.cpp`, `Source/style.css`, `Source/settings.md` | Full `jam::TextEditor` vim core parity (`INSERT`/`NORMAL`/`VISUAL`/`V-BLOCK`), arrows + `hjkl`, Backspace, `Shift+Return`/`Ctrl+J` newline, `Enter` submit, `Esc` `INSERT → NORMAL → menu`, `DECSCUSR` pipe/block hardware cursor, bordered outline & high-contrast selection |
| Two-Pane Git History Explorer (`SPEC` §5.11) | **Done (Provisional UX)** | `Source/HistoryView.{h,cpp}`, `Source/TimelinePane.{h,cpp}`, `Source/FilesPane.{h,cpp}`, `Source/ViewerPane.{h,cpp}`, `Source/SearchBar.{h,cpp}`, `Source/CommitInspectModal.{h,cpp}`, `Source/HelpModal.{h,cpp}` | Built on `jam::MatrixComponent` (`browse`/`inspect`), `ctrl+h`/`ctrl+l`/`tab`, `ctrl+w` split/zoom, `/` fuzzy search, `]c`/`[c`/`n`/`N`, lazy cached file lists; UX design to be discussed further next sprint |
| Branch Picker (`SPEC` §5.7–5.8) | **Unwired (Stage 4b)** | `Source/BranchView.{h,cpp}`, `Source/TextView.{h,cpp}` | Backend ready; awaiting Stage 4b wiring |
| Conflict Resolver (`SPEC` §5.12) | **Unwired (Stage 4b)** | `Source/ConflictView.{h,cpp}` | Backend ready; awaiting Stage 4b wiring |
| Interactive Rebase UI (`SPEC` §5.14) | **Missing UI (Stage 4b)** | `TITGitProcessor::{readRebase,setRebaseAction,setRebaseMessage,moveRebaseCommit}` | Backend ready; awaiting Stage 4b wiring |

---

## 3. Recommended Next Sprint Order (Aligned with Sprint 28 Log)
1. **History Explorer UX Review:** Discuss and refine the provisional Stage 4 two-pane History Explorer design with ARCHITECT before freezing `SPEC.md` §5.11.
2. **Stage 4b — Branch Picker, Conflict Resolver, Interactive Rebase & Setup/Auto-Update:** Wire `BranchView`, `ConflictView`, interactive rebase UI, setup wizard, clear-input confirmation, and periodic auto-update timer.
3. **Stage 5 — Runtime QC Sweep:** Run `tests/switch-state.sh` across all 34 states and check off `tests/QC-coverage-matrix.md` (94 cases).
