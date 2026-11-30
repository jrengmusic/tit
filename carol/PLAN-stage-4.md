# PLAN — Stage 4: Lock-Free `ConsoleView`, `InputView`, and Universal Keyboard-First Git History Explorer

- **Status:** Draft (Awaiting ARCHITECT `go`)
- **Target Repos:** `/Users/jreng/Documents/Poems/dev/tit`, `/Users/jreng/Documents/Poems/dev/jam`
- **Build Command:** `cast cast/spell.md --debug` (always `cast`, never `ninja` directly)
- **Specs & Contracts:** Locked RFC (`Universal Keyboard-First Git History Explorer`), `MANIFESTO.md` (BLESSED), `CODING.md`, `NAMES.md`, `ARCHITECTURE.md`, `SPEC.md`
- **Scope:**
  1. **Part A — Lock-Free `ConsoleView` & `InputView` Wiring** (complete end-to-end execution for `commit`, `push`, `pull`, `reset`, `merge`, `rebase`, `init`, `clone`, `remote`).
  2. **Part B — Universal Keyboard-First Git History Explorer** (2-pane vertical sliding window on `jam::MatrixComponent` + `jam::PaneComponent`, `juce::ListBox`, `juce::TreeView`, `jam::TextEditor` ANSI viewer, `jam_fuzzy` fzf-v2 filter, modals, yank, and 6-level `Esc` stack).

---

## 1. Verified Building-Block Inventory (Zero Reinvention)

Every component maps directly to an existing JUCE 8 / JAM native contract verified in the codebase:

| Surface | Existing JUCE / JAM Building Block | Verified Source | Terminal / Stage 4 Delta |
|---|---|---|---|
| **Lock-free PTY Console & Diff Viewer** | `TITRunProcessor` (`jam::TerminalTTY` → `jam::TerminalProcessor` → `jam::TerminalBuffer` → `jam::TerminalSwap` + `juce::AbstractFifo liveSlots` + `jam::ByteFIFO input` on `jam::VirtualDevice`) + `ConsoleView` (`jam::TextEditor::bindToProcessor()` / `bindToEvents()`) | `Source/TITRunProcessor.{h,cpp}`, `Source/ConsoleView.{h,cpp}`, `eve/Source/EVETerminalProcessor.{h,cpp}`, `eve/Source/EVEView.cpp:306` | Collapse double `restart()` (`clearHistory()` + `run()`) into one atomic reset; trigger continuous swap drain; mount in `TITView` for `map::EditorMode::console`; reuse `TITGitProcessor::patch` chain for History `ViewerPane`. |
| **Modal / Inline Text Input** | `InputView` (`jam::TextEditor` with `jam::AnsiDocument`, `setLiveBlock()`, `insert`/`normal` vim modes) | `Source/InputView.{h,cpp}` | Mount in `TITView` for `input`, `remoteUrl`, `initialBranchName`, `repositoryName`, `repositoryUrl`, `branchName`, `email`, `rebaseReword`; dock at bottom of focused History pane for `/`. |
| **2-Pane Sliding Split Container** | `jam::MatrixComponent` + `jam::PaneComponent` | `../jam/jam_gui/layout/jam_MatrixComponent.h`, `jam_PaneComponent.h`; reference: `end/Source/ui/TabView.{h,cpp}`, `EditorView.{h,cpp}`, `ENDLookAndFeel.cpp:449-458` | Implement cell-grid `drawPaneBackground()` and `drawPaneOutline()` in `jam::StyleTerminal` using `Chars::box*` box-drawing borders + active/inactive `PaneComponent::ColourIds` + top-border title; clamp divider to `[minLeftWidth, width - minRightWidth - chrome]` and add Zoom (`z` / `Ctrl-w z`). |
| **`Timeline` Pane** | `juce::ListBox` + `juce::ListBoxModel` inside `jam::PaneComponent` | Same virtualized 1-cell row contract as `Source/MenuView.{h,cpp}` | Render rows via `jam::AttributedString` (left-anchored 7-char SHA + subject + relative time + `Current` badge; synthetic index `0` `Unsaved Changes` when dirty). |
| **`Files` Pane** | `juce::TreeView` + `juce::TreeViewItem` + pinned 1–2 row summary `juce::Label` inside `jam::PaneComponent` | Native JUCE `TreeView` + `Viewport` scroll | Add `StyleTerminal::drawTreeviewPlusMinusBox()` (`▸`/`▾`) + `[A]`/`[M]`/`[D]`/`[R]` colour-coded badges + folder stat counts (`+2 ~3 -1`). |
| **Fuzzy Filter (`/`)** | `jam_fuzzy` module (`jam_FuzzyAlgoV2`, `jam_FuzzyPattern`, `jam_FuzzyScoring`, `jam::Fuzzy::Search`) | `../jam/jam_fuzzy/jam_fuzzy.h`, `finder/jam_FuzzyAlgoV2.cpp` (fzf-v2 over `std::string_view`), `search/jam_Search.h` | Add `jam_fuzzy` to `tit/project-info.md`; rank 4–40 hex SHA-prefix matches first in `Timeline`, prune non-matching branches in `Files`. |
| **Commit Inspect (`K`) & Help (`?`) Modals** | Floating centered overlay `juce::Component` with scrollable `jam::TextEditor` (`reader` mode) / `juce::Viewport` | Driven unidirectionally from `TITModel` (`Id::activeModal`), matching Stage 3 `TITView::showMessageBox()` and `eve/Source/EVEView.cpp:8-40` | Dim underlying panes; close on `Esc`/`q`/`K` (or `?`). |
| **Vim/tmux Layers & Sequences** | `jam::CommandManager::invokeKey()` (`Id::layer`, 2-char sequences with `sequenceTimeout`) | `../jam/jam_gui/commands/jam_CommandManager.h:65` | Declare `ctrl+w` layer (`h`/`l`/`w`/`<`/`>`/`=`/`z`) and 2-key sequences (`gg`, `yc`, `]c`, `[c`) in `Source/user.md` + `TITModel::getKeysTree()`. |

---

## 2. Lock-Free `ConsoleView` & `TITRunProcessor` Concurrency Architecture (EVE Parity)

Legacy Go TIT suffered from blocking stdout pipes and UI stalls under bursty `git` output (`push --progress`, large `diff`, `clone`). Our JAM pipeline eliminates blocking by contract:

```text
[PTY fd / ConPTY]  ──(dispatch_source / IOCP, non-blocking)──▶  jam::TerminalTTY
                                                                      │
[VirtualDevice Thread — Lock-Free Hot Path, Zero Alloc, Zero Locks]   ▼
  TITRunProcessor::process() noexcept:
    1. tty->write (input)                         ◀── jam::ByteFIFO input (SPSC from Message Thread)
    2. terminalProcessor.process (*tty, terminalBuffer, swap, images, liveSlots, ...)
         ├── Hot ANSI cells ──▶ jam::TerminalBuffer (lock-free SPSC ring)
         └── Cold overflow  ──▶ juce::AbstractFifo liveSlots + jam::TerminalSwap (spill file)
    3. On EOF / exit ──▶ model.storeValue (tag, Id::shellExited, 1) + Id::numShellExits (atomic)
                                                                      │
[Message Thread — VBlank Pull Only (60 Hz, Never Blocks)]             ▼
  ConsoleView (jam::TextEditor::bindToProcessor + VBlankAttachment):
    - Pulls ready frames from TerminalSwap + liveSlots on vblank tick
    - Paints dirty cells through TerminalGraphicsContext → TerminalDisplay
```

### Concrete `TITRunProcessor` & `ConsoleView` Hardening Steps
1. **Single atomic reset on command launch:** Fold `clearHistory()` into `TITRunProcessor::run()` so launching a git command performs **one** `restart()` instead of two back-to-back device stop/starts (`TITGitProcessor::run()` no longer calls `console.clearHistory()` separately).
2. **Non-blocking output drain:** Trigger `triggerAsyncUpdate()` from `TITRunProcessor::process()` whenever `terminalBuffer` has pending rows so `swap.writeFromTerminalBuffer()` drains into the swap file continuously even under multi-megabyte `git clone`/`git diff` bursts, preventing ring backpressure.
3. **Zero `ValueTree` byte traffic:** Command output never touches `juce::ValueTree`; only atomic scalars (`Id::isRunning`, `Id::shellExited`, `Id::numShellExits`, `Id::winsize`) cross the thread boundary via `TITModel::storeValue()`.
4. **Mode lifecycle:** Starting a foreground command sets `Id::mode = map::EditorMode::console`; while `Id::isRunning == true`, `Esc` calls `git.cancel()` (closing PTY and draining pending queue); once `Id::isRunning == false`, `Esc` / `Enter` returns to the active operation menu (`setModeFromOperation()`).

---

## 3. Phased Implementation Plan

### Phase 4.1 — `jam` Terminal LookAndFeel (`StyleTerminal`) + `jam_fuzzy` Wiring
**Scope (`../jam/` & `tit`):**
1. Add `jam_fuzzy` to `tit/project-info.md` (`## userModules`) so `cast` links `jam_fuzzy` cleanly.
2. Add box-drawing constants (`boxVertical`, `boxTopLeft`, `boxTopRight`, `boxBottomLeft`, `boxBottomRight`, `boxTeeRight`, `boxCornerUpRight`) to `../jam/cast/core.md` (`Chars` table) and run `cast cast/spell.md` in `../jam`.
3. Implement terminal cell-grid overrides in `../jam/jam_terminal/style/jam_StyleTerminal.{h,cpp}`:
   - `drawPaneBackground()` and `drawPaneOutline()` using `PaneComponent::ColourIds` (active = bright accent border/title; inactive = dimmed border/title).
   - `drawTreeviewPlusMinusBox()` rendering crisp `▸`/`▾` glyphs in cell units.
4. Add `--PaneComponent--*` colours and layout metrics (`minLeftWidth: 24`, `minRightWidth: 30`, `minSplitDiffWidth: 100`) to `Source/style.css`.
5. **Gate:** `cast cast/spell.md --debug` exits `0`, zero warnings.

### Phase 4.2 — Mount Lock-Free `ConsoleView` & `InputView` in `TITView`
**Scope (`Source/TITRunProcessor.{h,cpp}`, `Source/TITGitProcessor.{h,cpp}`, `Source/ConsoleView.{h,cpp}`, `Source/InputView.{h,cpp}`, `Source/TITView.{h,cpp}`, `Source/TITProcessor.{h,cpp}`):**
1. Harden `TITRunProcessor::run()` (single atomic reset + continuous `triggerAsyncUpdate()` drain).
2. Register `ConsoleView` and `InputView` in `TITView` (`Id::mode` switches visible view inside the central area between `editor` menu/banner panel, `ConsoleView`, `InputView`, and `HistoryView` — zero grandchild poking).
3. Wire all `InputView` submission modes in `TITProcessor::registerCommands()`:
   - `commit` / `commitPush` → writes `.git/COMMIT_EDITMSG` via `git.setCommitMessage()` and runs `git commit` (+ `git push` on `commitPush`) in `ConsoleView`.
   - `remoteUrl` (`addRemote` / `switchRemote`), `initialBranchName` (`initHere`), `repositoryName` (`initSubdir` / `cloneSubdir`), `repositoryUrl` (`cloneHere`).
   - Clear-input two-press confirmation (`isClearConfirmActive` + existing 2s `juce::Timer`).
4. Wire `ConsoleView` live execution for `push`, `pushAutoSync`, `forcePush`, `pullMerge`, `pullRebase`, `dirtyPullMerge`, `replaceLocal`, `resetDiscardChanges`, `finalizeMerge`, `abortMerge`, `rebaseContinue`, `rebaseAbort`, `dirtyContinue`, `dirtyAbort`, `removeRemote`, `timeTravelReturn`, `unpin`.
5. **Gate:** `cast cast/spell.md --debug` exits `0`; live `commit`, `push`, `pull`, and `reset` stream into `ConsoleView` and return cleanly on `Esc`.

### Phase 4.3 — History Explorer Data Contract (`TITModel` + `TITGitProcessor`)
**Scope (`Source/TITGitProcessor.{h,cpp}`, `Source/TITModel.{h,cpp}`, `Source/parameters.md`, `cast/{identifiers,text}.md`):**
1. **Commit records (`TITGitProcessor::addCommits`):** Parse full 40-char `hash`, 7-char `shortHash`, `parents`, `author`, `email`, `isoDate`, `relativeDate`, `refs`, `subject`, `body`, `hasBody`, `filesChanged`, `insertions`, `deletions`.
2. **Synthetic `Unsaved Changes` row:** When `WorkingTree::dirty`, pin index `0` in `Id::history` with staged + unstaged + untracked files (untracked marked `[A]`); diff target = `HEAD` vs live working tree.
3. **File records (`TITGitProcessor::addFiles`):** Parse status (`A`/`M`/`D`/`R`), `oldPath` (renames), `+added`/`-removed`, and binary marker (`-` in `--numstat`).
4. **Explorer queries (on `juce::ThreadPool`, debounced ~40 ms with monotonic `std::atomic<uint64_t> requestId` cancellation):**
   - `readAllFiles (rev)` (`git ls-tree -r --name-only <rev>` merged with changed file status badges for `t` toggle).
   - `readCompare (hash)` (`C` vs `Unsaved` when dirty, else `C` vs `HEAD`, for `c` toggle).
   - `readFileHistory (path)` (`git log --follow -- <path>` for `H` toggle).
   - `readFilePreview (hash, path, mode, ignoreWhitespace, isSplit, width)`:
     - Pre-check binary (NUL / `--numstat -`) and size (`> 1 MB` or `> 20,000` lines) via `git cat-file -s` / `juce::File::getSize()` → populate `Id::metadataStub` (path, type/ext, badge `[BINARY FILE]` / `[LARGE FILE]`, `oldSize → newSize`) without spawning `patch` PTY.
     - Otherwise stream colourised diff (word-diff, optional `-w`, root-commit `--root`, split L/R when `width >= minSplitDiffWidth` or inline when `< minSplitDiffWidth`) or full file (`git show <hash>:<path>` / live disk file) into `TITGitProcessor::patch`.
5. **Gate:** `cast cast/spell.md --debug` exits `0`; `Id::history` tree carries complete commit/file/stub metadata.

### Phase 4.4 — 2-Pane Vertical Sliding Window (`HistoryMatrix`, `TimelinePane`, `FilesPane`, `ViewerPane`)
**Scope (`Source/HistoryView.{h,cpp}`, `Source/TimelinePane.{h,cpp}`, `Source/FilesPane.{h,cpp}`, `Source/ViewerPane.{h,cpp}`):**
1. **`HistoryMatrix : public jam::MatrixComponent`:**
   - Hosts exactly two `jam::PaneComponent` slots (`Left | Right`) separated by a draggable 1-col divider.
   - Clamps divider ratio strictly to `[minLeftWidth, width - minRightWidth - chrome]` on every `resized()` and on `Ctrl-w <` / `Ctrl-w >` (step: 4 cols) / `Ctrl-w =` (50/50) / mouse drag.
   - Supports Zoom (`z` / `Ctrl-w z`), expanding focused pane to 100% width and restoring prior ratio on toggle.
   - Slides between **State 1 (`TimelinePane | FilesPane`)** and **State 2 (`FilesPane | ViewerPane`)**, preserving `FilesPane` selection and scroll offset across transitions.
2. **`TimelinePane : public jam::PaneComponent, private juce::ListBoxModel`:**
   - Virtualized `juce::ListBox` (`1`-cell fixed row height, right-edge clipping, zero wrapping).
   - Paints left-anchored 7-char SHA + subject + relative time + `Current` badge via `jam::AttributedString` (SHA stays visible at `70x20`).
   - Supports `j`/`k`/`Down`/`Up`, `gg`/`G`, `Ctrl-d`/`Ctrl-u`, `Enter`/`l` (focus `FilesPane`), right-click (`CommitInspectModal`), mouse click & wheel.
3. **`FilesPane : public jam::PaneComponent`:**
   - Pinned 1–2 row commit summary header at top in State 1 (`<short_sha> <subject> (<author>, <relative_time>)` + `[K: Full Message...]` when `hasBody`).
   - `juce::TreeView` with compacted single-child directories (`src/db/`), folder summary badges (`+2 ~3 -1`), and colour-coded `[A]`/`[M]`/`[D]`/`[R]` leaf rows; fixed 1-cell row height, right-edge clip.
   - Supports `j`/`k`, `h`/`l` (collapse/expand or open → State 2), `Enter` (toggle folder or open file → State 2 `ViewerPane` focused), `t` (`Changed Files` ↔ `All Files`), `H` (filter `Timeline` by selected file history with persistent banner), double-click to inspect.
4. **`ViewerPane : public jam::PaneComponent`:**
   - Pinned header showing `sha:path` (or `UNSAVED:path`), `[Compare: ...]` badge when active, and `[Split Diff | v: Full File]` / `[Inline Diff]` badge.
   - Hosts `ConsoleView` (`jam::TextEditor` in `reader` mode bound to `TITGitProcessor::patch`) for ANSI diffs and full files (soft-wrapped), plus centered metadata stub card when `Id::metadataStub` is active.
   - Auto-adapts Split L/R (`viewerInnerWidth >= 100`) ↔ Inline (`< 100`) synchronously on `resized()`; supports `v` (Diff ↔ Full File), `s` (manual Split ↔ Inline when width permits), `w` (ignore whitespace), `]c`/`[c` (next/prev hunk), `n`/`N` (search matches).
5. **Gate:** `cast cast/spell.md --debug` exits `0`; State 1 ↔ State 2 transitions, clamped resize, zoom, and `70 ↔ 140` col Split/Inline reflow work cleanly.

### Phase 4.5 — Modals (`K`, `?`), Contextual `jam_fuzzy` Filter (`/`), Yank (`y`/`Y`/`yc`), & 6-Level `Esc` Stack
**Scope (`Source/CommitInspectModal.{h,cpp}`, `Source/HelpModal.{h,cpp}`, `Source/TITView.{h,cpp}`, `Source/TITProcessor.{h,cpp}`, `Source/user.md`):**
1. **Modals:**
   - `CommitInspectModal` (`K` / right-click): centered bordered overlay over dimmed panes; scrollable full 40-char SHA (`[y: Copy]`), parents, author + email, ISO + relative date, refs, word-wrapped body, diffstat; closes on `Esc`/`q`/`K`.
   - `HelpModal` (`?`): centered bordered keymap reference; closes on `Esc`/`q`/`?`.
2. **Contextual Inline Filter (`/`):**
   - Docks `InputView` at bottom of focused pane.
   - `Timeline`: `jam_fuzzy` fzf-v2 across hash prefix (4–40 hex exact-prefix boost), subject, author, refs; `Enter` locks filter (jumping directly on single match).
   - `Files`: `jam_fuzzy` fzf-v2 over relative paths, pruning non-matching directories (works in both `Changed Files` and `All Files`).
   - `Viewer`: in-file text search with match highlight and `n`/`N`.
3. **One-Key Yank & Toast:**
   - `y` / `Y` / `yc` / header SHA left-click → `juce::SystemClipboard::copyTextToClipboard()` + 2s non-blocking footer toast (`Copied <value>`).
4. **Vim/tmux Bindings & Deterministic 6-Level `Esc` Stack:**
   - Bind `ctrl+w` layer (`h`/`l`/`w`/`<`/`>`/`=`/`z`), `gg`, `G`, `Ctrl-d`/`Ctrl-u`, `]c`/`[c`, `t`, `v`, `s`, `w`, `c`, `H`, `K`, `/`, `n`/`N`, `y`/`Y`/`yc`, `?` in `Source/user.md` + `TITModel::getKeysTree()`.
   - Enforce strict `Esc` unwind order in `TITProcessor::cancelMode()`:
     1. Active modal (`CommitInspectModal` / `HelpModal`)
     2. Active `/` filter typing mode
     3. Locked pane filter or `H` file-history filter
     4. Compare-With-Current mode (`c`)
     5. Pane Zoom (`z`)
     6. State 2 (`Files | Viewer`) → State 1 (`Timeline | Files`) → Main Menu.
5. **Gate:** `cast cast/spell.md --debug` exits `0`.

### Phase 4.6 — Edge-Case Verification, Dual-Subagent Audit, Doxygen & Sprint Log
1. Verify all 10 RFC §9 acceptance cases:
   - Empty / unborn repo (`No commits yet` + `Unsaved Changes` if untracked)
   - Root commit (`[A] Added`, no `C~1` error)
   - Dirty working tree (staged + unstaged + untracked merged under `Unsaved Changes`)
   - Compare-With-Current (`c` targeting `Unsaved` when dirty, `HEAD` when clean)
   - Renamed files (`[R]`, `old -> new` banner, `H` `--follow`)
   - Binary & large files (`> 1 MB` / `> 20,000` lines metadata stub, zero binary bytes to ANSI buffer)
   - `70x20` minimum viewport (clamped divider, Inline diff, left-anchored SHA readable)
   - Dynamic `70 ↔ 140` col resize across Split/Inline threshold
   - Strict 6-level `Esc` stack unwinding
   - Rapid 500-commit `j`/`k` scrubbing (debounced + `requestId` cancellation, zero stale flicker)
2. Spawn two unbiased read-only audit subagents (`tit` + `jam`), filter findings against CONTRACT, remediate, run header Doxygen pass on all touched headers, update `ARCHITECTURE.md` / `SPEC.md` / `carol/TRACKER.md`, and log Sprint 27.

---

## 4. BLESSED Alignment
- **Bound:** `TITView` owns `ConsoleView`, `InputView`, `HistoryView`, and overlay modals; `HistoryMatrix` owns its two `PaneComponent` slots; `TITRunProcessor` owns its `VirtualDevice`, `TerminalTTY`, `TerminalBuffer`, `TerminalSwap`, and `ByteFIFO`.
- **Lean:** Zero custom scroll engine (`juce::ListBox`/`juce::TreeView`/`juce::Viewport`), zero custom ANSI parser (`jam::TextEditor`), zero custom fuzzy matcher (`jam_fuzzy`), zero custom split engine (`jam::MatrixComponent`), zero custom key-sequence engine (`jam::CommandManager`).
- **Explicit:** All colours, metrics, commands, and texts live in `Source/style.css`, `Source/user.md`, `cast/identifiers.md`, and `cast/text.md`.
- **SSOT:** `TITModel::state` (`ValueTree`) is the single state source; `TITRunProcessor` lock-free swap is the single cold-byte source.
- **Stateless:** Views hold no domain state machines; modals and active panes react to `ValueTree`.
- **Encapsulation:** Unidirectional MVP (`View → Processor → Model → View`); zero layer poking; zero `ValueTree` access from background threads.
- **Deterministic:** Monotonic `requestId` cancellation and strict 6-level `Esc` precedence guarantee deterministic state transitions.
