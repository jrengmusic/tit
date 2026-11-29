# TIT — Live Feature & Continuation Tracker

**SSOT Priority:** Codebase > `ARCHITECTURE.md` > `SPEC.md`  
**Last Audited:** 2026-11-30 (after Sprint 26)  
**Build Status:** `cast cast/spell.md --debug` clean (exit `0`, zero warnings, installed to `~/.local/bin/tit`)

This tracker replaces the retired multi-part `PLAN-tit-*` documents. The current implementation (`jam_gui` universal `ViewPanel` HTML/FlexBox + `jam_tui` + `TITStyle` + `TerminalGraphicsContext::drawImage` seam + `CpuGraphicsEngine`) **is the vision**. Every status below is audited directly against `Source/` and `../jam/`.

---

## 1. Stage Summary

| Stage | Scope | Status | Evidence |
|---|---|---|---|
| **Stage 0** | Core Engine, Model, Config, 5-Axis Git, PTY Runner, Inline/Braille Seam | **Done** | `Source/Main.cpp`, `Source/TITModel.{h,cpp}`, `Source/TITGitProcessor.{h,cpp}`, `Source/TITRunProcessor.{h,cpp}`, `../jam/jam_tui/`, `../jam/jam_terminal/` |
| **Stage 1** | Header, Footer, Chrome, Min-Size Gate, Live Config/Theme Reload | **Done** | `Source/layout/PanelLayout.html`, `Source/TITView.{h,cpp}`, `Source/TITStyle.{h,cpp}`, `Source/Separator.{h,cpp}`, `Source/Spinner.{h,cpp}` |
| **Stage 2** | Menu & Banner Display, Responsive Split, Aspect-Correct SVG/Braille | **Done** | `Source/layout/ViewLayout.html`, `Source/MenuView.{h,cpp}`, `Source/BannerView.{h,cpp}`, `Source/Logo.{h,cpp}`, `Source/TITProcessor.cpp:setMenu` |
| **Stage 3** | Menu Command Execution, Shortcuts, Quit/Modal Confirmations, Preferences Toggles | **Done** | `Source/MenuView.{h,cpp}`, `Source/TITView.{h,cpp}`, `Source/TITProcessor.{h,cpp}`, `Source/TITModel.{h,cpp}`, `Source/TITRunProcessor.cpp`, `../jam/jam_gui/windows/jam_MessageBox.{h,cpp}`, `../jam/jam_tui/processor/jam_TerminalAppProcessor.{h,cpp}` |
| **Stage 4** | Interactive Secondary Views (Migrate Legacy Views to `ViewPanel`/Mode Switching; Single Hierarchical History Browser) | **Partial (Backend Done, Views Unwired)** | Legacy `ConsoleView`, `InputView`, `HistoryView`, `ConflictView`, `BranchView`, `TextView` compile in `Source/` but are not registered in `TITView` (`Source/TITView.cpp:6-14`) |
| **Stage 5** | Runtime QC Coverage Matrix (`tests/QC-coverage-matrix.md`) | **Not Started (0 / 94)** | `tests/switch-state.sh` (34 states) + `tests/repo/` + `tests/remote/` ready; 0 rows marked `[x]` |

### 2.1 CLI, Startup & Configuration (`SPEC.md` §5.2, §5.18, §7)

| Feature | Status | Codebase Evidence | Notes / Gap |
|---|---|---|---|
| `--version`, `--help`, unknown flag diagnostics | **Done** | `Source/Main.cpp:25-115` | TTY clears screen and draws `Svg::drawBraille(getLogo())` + `HELP.md` frames |
| `GIT_TERMINAL_PROMPT=0`, `GIT_EDITOR=true` | **Done** | `Source/Main.cpp:139-148` | Applied in `Application::prepareEnvironment()` |
| Stale `.git/index.lock` & marker cleanup | **Done** | `Source/TITProcessor.cpp:163`, `Source/TITGitProcessor.h:99` | Runs on `TITProcessor::prepare()` and `git.update()` |
| `~/.config/tit/user.md` & `themes/<name>/theme.md` | **Done** | `Source/TITModel.{h,cpp}`, `Source/user.md`, `Source/style.css` | Per-property overlay merge onto `style.css`; validation errors shown in footer |
| Live config & theme reload (`File::Watcher`) | **Done** | `Source/TITView.cpp:18,103-110` | Watches `~/.config/tit/` for `.md` edits |
| Startup `GitEnvironment` check & Setup Wizard (`SPEC` §5.2.1–5.2.2) | **Partial** | `TITGitProcessor::getGitEnvironment()`, `addSshKey()`, `addSshConfig()` | Backend detection & SSH keygen exist; setup wizard UI flow not wired in `TITView` |
| Auto-update timer (`SPEC` §5.2.7) | **Missing** | `Source/user.md` (`autoUpdate`, `updateInterval`) | Preferences stored in model; periodic background poll trigger not wired |
| Branch mismatch on first remote (`SPEC` §5.2.5) | **Not Verified** | `Source/TITGitProcessor.cpp` | Verify during Stage 3/4 wiring |

### 2.2 State Model & Git Engine (`SPEC.md` §4, §5.4, §5.6–5.14)

| Feature | Status | Codebase Evidence | Notes / Gap |
|---|---|---|---|
| 5-axis detection (`GitEnvironment`, `WorkingTree`, `Timeline`, `Operation`, `Remote`) + `IsTitTimeTravel` | **Done** | `Source/TITGitProcessor.{h,cpp}` | Background `ThreadPool` writes atomic parameters to `TITModel` |
| LFS detection & post-reset checkout (`SPEC` §4.2, §5.4) | **Done (Backend)** | `TITGitProcessor::setLfsRows()`, `setLfsFilters()`, `isLfsReady()` | Header displays LFS status; footer warns when LFS binary missing |
| History cache & async feeds (`ByteFIFO records`) | **Done (Backend)** | `TITGitProcessor::read()`, `readChanges()`, `readIncomingOutgoing()`, `readPatch()`, `readConflicts()`, `readBranches()`, `readRebase()`, `readVersions()` | Streams into `ValueTree` on message thread via `applyRecords()` |
| All git command builders (normal, remote, dirty-op, time-travel, pin, merge, conflict, rebase, branch, init/clone) | **Done (Backend)** | `Source/TITGitProcessor.h:35-65` | Command builders implemented; awaiting Stage 3/4 UI triggers |
| PTY command execution (`TITRunProcessor`) | **Done (Backend)** | `Source/TITRunProcessor.{h,cpp}`, `TITGitProcessor::{console,patch,versions}` | Runs commands via `jam::TerminalTTY` |

### 2.3 UI Chrome & Rendering (`SPEC.md` §5.15, §5.18, §6.6)

| Feature | Status | Codebase Evidence | Notes / Gap |
|---|---|---|---|
| Header (`#HEADER` — repo, remote, branch, op badge, tree, timeline, LFS, version, `Spinner`, `Separator`) | **Done** | `Source/layout/PanelLayout.html`, `Source/TITProcessor.cpp:setHeader`, `Source/TITStyle.{h,cpp}` | Repo rows auto-collapse on `notRepo` (`TITView::setRepoRows`) |
| Footer (`#FOOTER` — mode hints + priority overrides) | **Done** | `Source/layout/PanelLayout.html`, `Source/TITProcessor.cpp:setFooter` | Priority: quit confirm > clear confirm > message > unreachable > LFS missing > hint |
| Minimum terminal size gate (`70 x 20`) | **Done** | `Source/TITView.cpp:36-74,112-116` | Metrics read via `lookAndFeel->getMetric(Id::minColumns/minRows)` |
| Inline image (OSC 1337) vs. `Svg::drawBraille()` seam | **Done** | `../jam/jam_terminal/graphics/jam_TerminalGraphicsContext.cpp:488-509`, `../jam/jam_gui/windows/jam_TerminalComponentPeer.cpp:179-190` | Runtime `TERM_PROGRAM` check (`END`, `iTerm.app`, `WezTerm`, `ghostty`); automatic braille fallback |
| Splash Banner (`BannerView`) | **Done** | `Source/BannerView.{h,cpp}`, `Source/Logo.{h,cpp}` | Pure `g.drawImage()`, cell-aspect centered via `TerminalWinsize`, quantized `{ 256, 512 }` SVG buckets |
| `TerminalApp` unified `CpuGraphicsEngine` | **Done** | `../jam/jam_tui/app/jam_TerminalApp.h:100` | Shared `ImageLoader` lifecycle matching GUI/KANJUT |

### 2.4 Menus, Commands & Interactive Views (`SPEC.md` §5.1, §5.3, §5.5–5.14, §5.16, §6)

| Feature | Status | Codebase Evidence | Notes / Gap |
|---|---|---|---|
| Menu model generation for all 11 modes (`menuNotRepo`..`menuCloneLocation`) | **Done** | `Source/TITProcessor.cpp:setMenu`, `Source/menu.md` | Dynamic items for dirty/timeline/cache-ready/remote/preferences |
| Menu display & `j`/`k`/arrow navigation, `/` config, `Esc` back | **Done** | `Source/MenuView.{h,cpp}`, `Source/TITView.cpp:76-102` | Skips separators; bold shortcuts via `StyleTerminal::drawPopupMenuItem()` |
| Menu `Enter` execution & direct shortcut key dispatch (`SPEC` §6.1–6.3) | **Missing** | `Source/MenuView.cpp:32-47`, `Source/TITView.cpp:76-102` | **Next priority (Stage 3)** |
| Preferences toggles (`autoUpdate`, `updateInterval`, `theme`) | **Missing** | `TITModel::setPreference()`, `setInterval()`, `getThemeNames()` | Model mutators exist; menu activation not wired |
| Quit (`q` / `Ctrl+C`) & confirmation dialogs (`SPEC` §5.16, §6.4) | **Missing** | `Source/TITProcessor.cpp:setFooter` (`isQuitConfirmActive`) | Footer text exists; key handler & confirmation dialog not wired |
| Console View (`SPEC` §5.3) | **Unwired** | `Source/ConsoleView.{h,cpp}` | Legacy component exists; needs `ViewPanel` / mode switching in `TITView` |
| Text Input View (`SPEC` §5.5) | **Unwired** | `Source/InputView.{h,cpp}` | Legacy component exists; needs wiring for commit, branch, URL, email, reword |
| History & File History Browser (`SPEC` §5.11) | **Unwired** | `Source/HistoryView.{h,cpp}` | Legacy component exists; needs wiring for commits/files/diff/search/rewind/time-travel/pin |
| Conflict Resolver (`SPEC` §5.12) | **Unwired** | `Source/ConflictView.{h,cpp}` | Legacy 4-pane component exists; needs wiring for files/base/ours/theirs + pick/abort |
| Branch Picker (`SPEC` §5.7–5.8) | **Unwired** | `Source/BranchView.{h,cpp}`, `Source/TextView.{h,cpp}` | Legacy component exists; needs wiring for switch/create/delete/merge/rebase |
| Interactive Rebase UI (`SPEC` §5.14) | **Missing (UI)** | `TITGitProcessor::{readRebase,setRebaseAction,setRebaseMessage,moveRebaseCommit}` | Backend ready; UI list/reword view not wired |

---

## 3. Divergences from `SPEC.md` (Intentional — Current Design Is the Vision)

1. **Declarative HTML + FlexBox `jam::ViewPanel` layouts** (`Source/layout/PanelLayout.html`, `Source/layout/ViewLayout.html`) replace hand-coded `resized()` container views (`HeaderView` / `FooterView` deleted).
2. **Inline-image + braille fallback seam** lives inside `jam::TerminalGraphicsContext::drawImage()` rather than a `BrailleComponent` widget (`SPEC.md` §5.18 still describes braille-only banner; code supports pixel images on `END`/`iTerm.app`/`WezTerm`/`ghostty` and braille everywhere else).
3. **Unified `jam::CpuGraphicsEngine`** in `jam::TerminalApp` replaces ad-hoc `ImageLoader`/typeface members.
4. **Overlay Theme Config**: `Source/style.css` is the base SSOT and `~/.config/tit/themes/<name>/theme.md` overlays per property (`TITModel::getStyleTree()`).

---

## 4. Recommended Next Sprint Order

1. **Stage 3 — Menu Execution & Command Wiring:** Wire `Enter`, shortcut keys, `CommandManager` dispatch, preferences toggles, quit/clear confirmations, and `NotRepo` init/clone submenus.
2. **Stage 4a — Console & Input Views:** Register and mount `ConsoleView` and `InputView` in `TITView` (declarative layout + `Id::mode` switching) so commit, push, pull, discard, init, clone, and remote flows work end-to-end.
3. **Stage 4b — History, Branch, Conflict & Rebase Views:** Migrate/wire `HistoryView`, `BranchView`, `ConflictView`, and interactive rebase list into the `TITView` mode switch.
4. **Stage 5 — Runtime QC Sweep:** Run `tests/switch-state.sh` across all 34 states and check off `tests/QC-coverage-matrix.md` (94 cases).
