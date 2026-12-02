# PLAN: Stage 4b — Branch Picker, Conflict Resolver, Interactive Rebase, Setup Wizard, and Auto-Update

**RFC:** none — objective from ARCHITECT prompt (`SPEC.md` §5.2, §5.7–5.8, §5.12, §5.14; `carol/TRACKER.md`)
**Date:** 2026-12-02
**BLESSED Compliance:** verified
**Language Constraints:** C++17 / JUCE 8 / JAM (`LANGUAGE.md` C++/JUCE: one object per header + `.cpp`, 30-line function and 3-branch limits unchanged)

## Overview

This plan completes Stage 4b of `tit`. It wires the Branch Picker (`BranchView`), Conflict Resolver (`ConflictView`), Interactive Rebase (`RebaseView`), Setup Wizard (`SetupWizardView`), and idle-gated Auto-Update Timer using the existing `TITGitProcessor` backend, `cast`-generated vocabulary, and `jam` UI contracts. It introduces no new framework patterns and no new semantics.

## Language / Framework Constraints

- One object per `.h` + `.cpp` translation unit (`CODING.md` *TEMPLATE, CONSTEXPR, AND TRANSLATION UNIT PLACEMENT*, `LANGUAGE.md` C++/JUCE).
- Keep all non-template member bodies in `.cpp` files to protect compile time.
- Keep `30` lines per function and `3` branches maximum; replace larger chains with `jam::Function::Map` or `jam::HashMap`.
- Use `not`, `and`, `or`; brace initialization (parentheses for same-container copy/move); `.at()` on STL containers; no bail-out guards; no `==`/`!=` on strings; no comments or Doxygen before the post-audit pass.

## Framework Inventory

### 1. API

| Need | Module | API | Source | Step |
|---|---|---|---|---|
| TUI bordered focus-aware pane container | `jam_gui` | `jam::PaneComponent`, `getContentBounds()` | `../jam/jam_gui/layout/jam_PaneComponent.h`, `Source/TimelinePane.h:22` | 1, 3, 5, 6 |
| Lock-free PTY reader view | `jam_tui` | `jam::ConsoleView`, `jam::RunProcessor` | `../jam/jam_tui/jam_tui.h:35-37`, `Source/ConflictView.h:50` | 3, 4 |
| Read-only text viewer | `tit` | `TextView::setText()` | `Source/TextView.h:33` | 1, 6 |
| Single-line and multi-line text input | `tit` | `InputView::setDocument()`, `getText()` | `Source/InputView.cpp:36-46` | 2, 5, 6 |
| Modal confirmation dialogs | `jam_gui`, `tit` | `TITProcessor::setConfirmation()`, `modalStateFinished()`, `jam::MessageBox` | `Source/TITProcessor.cpp:489-541`, `Source/TITView.cpp:166-198` | 2, 5 |
| Command & key dispatch | `jam_gui` | `jam::CommandManager::invokeKey()`, `setKeyPresses()` | `../jam/jam_gui/commands/jam_CommandManager.cpp:5-68` | 2, 4, 5, 6 |
| Uniform-signature dispatch map | `jam_core` | `jam::Function::Map<Key, capacity, Ret(Args...)>` | `../jam/jam_core/jam_core.h:90`, `Source/TITProcessor.h:168-172` | 1, 2, 3, 4, 5, 6 |
| Hash lookup table | `jam_core` | `jam::HashMap<Key, Value>` | `../jam/jam_core/jam_core.h:58`, `Source/TITProcessor.cpp:380-436` | 2, 4, 5, 6, 7 |
| Scrollable row list widget | `juce_gui_basics` | `juce::ListBox`, `juce::ListBoxModel` | `Source/TimelinePane.h:24`, `Source/MenuView.h` | 1, 3, 5 |
| Multi-channel message-thread timer | `juce_events` | `juce::MultiTimer` | `../jam/jam_core/jam_core.h:47` (`juce_events`) | 7 |
| System clipboard | `juce_gui_basics` | `juce::SystemClipboard::copyTextToClipboard()` | `Source/TITProcessor.cpp:1285` | 6 |
| Branch query & metadata | `tit` | `TITGitProcessor::readBranches()`, `Id::branches` | `Source/TITGitProcessor.cpp:226-241,1041-1079` | 1, 2 |
| Conflict query, preview, resolve, abort | `tit` | `TITGitProcessor::readConflicts()`, `readVersions()`, `getConflictLines()`, `getConflictAbortLines()`, `versions` | `Source/TITGitProcessor.cpp:214-224,261-270,1018-1039,1584-1607` | 3, 4 |
| Interactive rebase query & mutation | `tit` | `TITGitProcessor::readRebase()`, `getRebaseRange()`, `getRebaseLine()`, `setRebaseAction()`, `setRebaseMessage()`, `moveRebaseCommit()`, `setRebaseFiles()` | `Source/TITGitProcessor.cpp:243-259,1609-1700` | 5 |
| Setup environment & SSH key generation | `tit` | `TITGitProcessor::getGitEnvironment()`, `addSshKey()`, `addSshConfig()`, `getPublicKey()` | `Source/TITGitProcessor.cpp:1100-1145,1846-1877` | 6 |
| Background fetch & state refresh | `tit` | `TITGitProcessor::update()` | `Source/TITGitProcessor.h:41`, `Source/TITProcessor.cpp:194` | 6, 7 |
| Generated vocabulary (modes, panes, commands, confirmations, texts) | `tit` | `map::EditorMode`, `map::Pane`, `map::ConflictPane`, `map::SetupStep`, `map::CommandId`, `map::Confirmation`, `text::Branch`, `text::Conflict`, `text::Rebase`, `text::Setup` | `cast/identifiers.md:242-461`, `cast/text.md:319-418`, `../jam/cast/gui.md:290-341` | 1–7 |

### 2. Pattern usage

| Pattern | Exemplar | Use sites | Step |
|---|---|---|---|
| `Model::Component` + `ValueTree::Listener` + `events` LUT | `Source/TimelinePane.cpp:171-215`, `Source/HistoryView.cpp:112-192` | `TimelinePane`, `FilesPane`, `ViewerPane`, `HistoryView`, `TITView`, `TITProcessor` | 1, 3, 5, 6 |
| Focus-gated `juce::ListBox` selection highlight + right scrollbar gap | `Source/TimelinePane.cpp:105-150` | `TimelinePane` | 1, 3, 5 |
| `TITView::setActiveView()` visibility and focus dispatch from `Id::mode` | `Source/TITView.cpp:254-279` | `TITView::resized()`, `TITView::registerEvents()` | 1, 3, 5, 6 |
| Confirmation flow (`confirmations` -> `setConfirmation` -> `modalStateFinished` -> `confirmedCommands`) | `Source/TITProcessor.cpp:489-541,758-918` | `TITProcessor` (`forcePush`, `pullMerge`, `dirtyPullMerge`, `timeTravelReturn`, `unpin`) | 2, 5 |
| Mode-gated command activation (`isCommandActive` LUT) | `Source/TITProcessor.cpp:378-449` | `TITProcessor::isCommandActive()` | 2, 4, 5, 6 |
| Mode-scoped key bindings (`commandModes[]` + `Source/settings.md`) | `Source/TITModel.cpp:181-331` | `TITModel::getKeysTree()` | 2, 4, 5, 6 |
| Footer hint LUT (`hints` + `alternates` `Function::Map`) | `Source/TITProcessor.cpp:115-161` | `TITProcessor::setFooter()` | 2, 4, 5, 6 |
| `InputView` single-line `prompt` vs multi-line `insert` handoff + `inputCommands` | `Source/TITView.cpp:226-231,281-309`, `Source/TITProcessor.cpp:231-242,1296-1336` | `TITView`, `TITProcessor` (`commit`, `remoteUrl`, `repositoryUrl`) | 2, 5, 6 |
| Activity timestamp write on input | `Source/TITView.cpp:115-119`, `Source/TITModel.cpp:31` | `TITView::keyPressed()` (`Id::lastActivity`) | 7 |

### 3. Names

| Family | Members | Intent | Step |
|---|---|---|---|
| `TITProcessor::get*Getters()` / `get*Events()` / `get*Chains()` | `getConsoleGetters()`, `getConsoleEvents()`, `getPatchGetters()`, `getPatchEvents()` (`Source/TITProcessor.h:47-67`) | Pure accessor returning owned `jam::RunProcessor` interface to `TITView` | 3 |
| `TITProcessor::register*Commands()` | `registerModeCommands()`, `registerConfirmations()`, `registerConfirmedCommands()`, `registerHistoryCommands()` (`Source/TITProcessor.h:122-129`) | Registers `jam::Function::Map` command tables during construction | 2, 4, 5, 6 |
| View components | `MenuView`, `BannerView`, `InputView`, `HistoryView`, `BranchView`, `ConflictView`, `TextView` (`Source/`) | Stateless view components mounted in `TITView`; new views join as `RebaseView` and `SetupWizardView` | 1, 3, 5, 6 |
| Pane components | `TimelinePane`, `FilesPane`, `ViewerPane` (`Source/`) | `jam::PaneComponent` children; internal list/detail panes inside `BranchView` and `ConflictView` keep `setContent()` / `setFocus()` / `moveSelection()` | 1, 3, 5 |
| `map::CommandId` Stage 4b entries | `branchPickerEnter`, `branchPickerAdd`, `branchPickerMerge`, `branchPickerDelete`, `branchPickerRebase`, `newBranchNameSubmit`, `conflictSpace`, `conflictEnter`, `rebaseInteractive`, `rebaseSquash`, `rebaseFixup`, `rebaseReword`, `rebaseDrop`, `rebaseMoveDown`, `rebaseMoveUp`, `rebaseApply`, `rewordSubmit`, `emailSubmit`, `setupWizardEnter` (`cast/identifiers.md:359-392`) | Existing generated command IDs; zero new command IDs needed | 2, 4, 5, 6 |
| `map::Confirmation` Stage 4b entries | `branchSwitchDirty`, `branchDelete`, `mergeBranch`, `mergeBranchDirty`, `rebaseBranch`, `rebaseBranchDirty`, `rebaseInteractive` (`cast/identifiers.md:447-458`) | Existing generated confirmation dialog indices | 2, 5 |
| `map::SetupStep` entries | `welcome`, `prerequisites`, `email`, `generate`, `displayKey`, `complete`, `error` (`cast/identifiers.md:308-314`) | Existing generated setup wizard phase enum | 6 |

### 4. Synthesis

| Rule | Established form | Exemplar |
|---|---|---|
| No `==` / `!=` on strings | Dispatch by `juce::Identifier` or `int` enum key in `jam::Function::Map` / `jam::HashMap`; use `juce::String::compare (…) == 0` when text compare is required | `Source/TITProcessor.cpp:117-160`, `Source/TITGitProcessor.cpp:1650` |
| Uniform signature in the type | `jam::Function::Map<juce::Identifier, jam::Function::pointerCapacity, void (juce::ValueTree&)>` | `Source/TITProcessor.h:168-172` |
| Consume the event payload | `events.add (Id::selectedIndex, [this] (const juce::Identifier&, juce::ValueTree& tree) { ... })` checks `tree.hasType (...)` | `Source/TITProcessor.cpp:945-961` |
| No bail-out guards; positive nesting and result returns | `if (valid) { ... }` or immediate result return when answer is determined | `Source/TITProcessor.cpp:526-541`, `Source/TimelinePane.cpp:105-150` |
| No magic numbers; narrowest scope | `static constexpr int` inside the function or class that uses it | `Source/TITView.cpp:69`, `Source/TITProcessor.h:164-165` |
| Owner first, narrowest scope, configure only the difference | Reuse `TITGitProcessor::*`, `map::*`, `text::*`, and `jam::StyleCustom` tokens without restating defaults | `Source/TITProcessor.cpp:717-725` |
| One object, one translation unit | Each new view (`RebaseView`, `SetupWizardView`) is one `.h` and one `.cpp` | `Source/TimelinePane.{h,cpp}`, `Source/InputView.{h,cpp}` |

### 5. Absence

| Need | Query | Result |
|---|---|---|
| Existing interactive rebase view component | `ls -la Source/` (`Source/` listing) | Absent — no `RebaseView.{h,cpp}` exists; create `Source/RebaseView.{h,cpp}` following `TimelinePane.{h,cpp}` |
| Existing setup wizard view component | `ls -la Source/` (`Source/` listing) | Absent — no `SetupWizardView.{h,cpp}` exists; create `Source/SetupWizardView.{h,cpp}` following `jam::PaneComponent` |
| `setup wizard enter` key entry in `Source/settings.md` | `saw_read find setup Source/settings.md` | Absent — `setupWizardEnter` exists in `cast/identifiers.md:392`, not yet listed in `Source/settings.md` or `TITModel.cpp:commandModes[]`; add row to `Source/settings.md` and `TITModel.cpp` |
| `TITProcessor` accessor for `git.versions` | `saw_read page Source/TITProcessor.h` | Absent — `getConsoleGetters/Events` and `getPatchGetters/Events` exist; add `getConflictVersions()` returning `std::array<jam::RunProcessor, TITGitProcessor::numVersions>&` |

## Validation Gate

Each step is validated by CONDUCTOR before proceeding to the next — against
`MANIFESTO.md` (BLESSED), `NAMES.md`, `CODING.md`, and the locked PLAN decisions
(no deviation, no scope drift). `@Auditor` runs ONCE — never per step — after ARCHITECT's
runtime report (or at once after the final code step under explicit `no gate`).

## Steps

### Step 1: Branch Picker UI (`BranchView`) and `TITView` Mount
**Scope:** `Source/BranchView.h`, `Source/BranchView.cpp`, `Source/TITView.h`, `Source/TITView.cpp`
**Action:**
1. Extend `BranchView` to own a left `juce::ListBox` (implementing `juce::ListBoxModel`) bound to `Id::branches` and the existing right `TextView details` (split 40/60 or `StyleCustom` pane borders, matching `TimelinePane` row painting: focus-gated `popupMenuHighlightedBackgroundColourId`, bold current mark `Id::attribute`, right scrollbar gap `getScrollBarContentGap()`).
2. Handle `j`/`k`/`Up`/`Down` in `BranchView::keyPressed()` to move selection in `Id::branches` (`Id::selectedIndex`), and sync `details.setText()` on `Id::selectedIndex`, `Id::mode`, and child updates in `Id::branches`.
3. Update `BranchView::setFocus()` to focus the branch list when `Id::focusedPane == map::Pane::records` and `details` otherwise.
4. Mount `BranchView` in `TITView`: size it to `contentBounds` in `resized()`, show and focus it in `setActiveView()` when `Id::mode == map::EditorMode::branchPicker`, and set `Id::focusedPane = map::Pane::records` on entering `branchPicker`.
**Inventory:** `jam::PaneComponent`, `juce::ListBox`/`ListBoxModel`, `TextView`, `Id::branches`, `map::Pane`, `TimelinePane` focus-gated highlight pattern, `TITView::setActiveView()` pattern.
**Validation:** Check `MANIFESTO.md` (no shadow state, `Id::branches` is SSOT), `CODING.md` (no bail-out guards, `not`/`and`/`or`, brace init, no comments), `NAMES.md` Rule -1, and `TITView` visibility/focus transitions.

### Step 2: Branch Picker Commands and Confirmations (`TITProcessor`, `TITModel`)
**Scope:** `Source/TITProcessor.h`, `Source/TITProcessor.cpp`, `Source/TITModel.cpp`
**Action:**
1. In `TITProcessor::isCommandActive()`, activate `branchPickerEnter`, `branchPickerAdd`, `branchPickerMerge`, `branchPickerDelete`, `branchPickerRebase`, and `historyTab` when `Id::mode == map::EditorMode::branchPicker` (gating `merge`/`delete`/`rebase` off when selected branch has `Id::isCurrent != 0`).
2. Add `"branchPicker"` to `history tab` modes in `Source/TITModel.cpp:commandModes[]`.
3. Register Branch Picker commands in `TITProcessor`:
   - `historyTab` in `branchPicker` mode: toggle `Id::focusedPane` between `map::Pane::records` and `map::Pane::text`.
   - `branchPickerEnter`: if selected branch is current, return to `menuConfig`; else if `WorkingTree::dirty`, open `map::Confirmation::branchSwitchDirty` (3-button: Stash, Discard, Cancel); else run `git switch <name>` (or `getReturnLines` when detached).
   - `branchPickerAdd`: enter `map::EditorMode::branchName`; on `newBranchNameSubmit`, run `git check-ref-format --branch <name>` + `git checkout -b <name>`, then reopen `branchPicker` (`git.readBranches()`).
   - `branchPickerMerge`: open `mergeBranch` (clean) or `mergeBranchDirty` (dirty, 3-button), confirmed command runs `git merge <selected>` (or `getDirtyLines` / `getDiscardLines`).
   - `branchPickerRebase`: if selected branch `Id::pushedCount > 0`, write `text::Footer::pushedCommitsCannotRebase` (or existing `cast/text.md` message) to `Id::message` and return; else open `rebaseBranch` (clean) or `rebaseBranchDirty` (dirty, 3-button), confirmed command runs `git rebase <selected>` (or `getDirtyLines` / `getDiscardLines`).
   - `branchPickerDelete`: open `branchDelete` confirmation, confirmed command runs `git branch -D <selected>` and refreshes `branchPicker`.
4. Ensure `cancelMode()` in `branchPicker` returns to `menuConfig` (or `startup` when opened from detached return), and `branchName` returns to `branchPicker`.
**Inventory:** `TITProcessor::confirmations`, `confirmedCommands`, `inputCommands`, `setConfirmation()`, `TITGitProcessor::getDirtyLines()`, `getDiscardLines()`, `getDirtyMarkerLines()`, `map::Confirmation::branchSwitchDirty/branchDelete/mergeBranch/mergeBranchDirty/rebaseBranch/rebaseBranchDirty`.
**Validation:** Check `SPEC.md` §5.7–5.8 parity, `CODING.md` (3-branch max via lookup maps, `== 0` string compares only), no new command IDs or confirmation IDs invented.

### Step 3: Conflict Resolver UI (`ConflictView`) and `TITView` Mount
**Scope:** `Source/ConflictView.h`, `Source/ConflictView.cpp`, `Source/TITProcessor.h`, `Source/TITProcessor.cpp`, `Source/TITView.h`, `Source/TITView.cpp`
**Action:**
1. Add `std::array<jam::RunProcessor, TITGitProcessor::numVersions>& getConflictVersions() noexcept;` on `TITProcessor`.
2. Extend `ConflictView` with a left-hand `juce::ListBox` (`juce::ListBoxModel`) bound to `Id::conflict` showing each conflicted file's `Id::value` path and `Id::attribute` chosen mark (`[ ]` or version label), with `j`/`k`/`Up`/`Down` updating `Id::conflict`'s `Id::selectedIndex` and focus-gated selection highlight.
3. Lay out the file list pane on the left (~28% width) and the three version columns (`BASE`, `OURS`, `THEIRS`) with their labels on the right.
4. Update `ConflictView::setFocus()` to focus the list when `Id::focusedPane == map::ConflictPane::files` and `versions.at (pane - map::ConflictPane::base)` otherwise.
5. Mount `ConflictView` in `TITView`: size to `contentBounds`, show and focus when `Id::mode == map::EditorMode::conflictResolve`, reset `Id::focusedPane = map::ConflictPane::files` on entry.
**Inventory:** `jam::ConsoleView`, `TITGitProcessor::versions`, `map::ConflictPane`, `Id::conflict`, `Id::version`, `ConflictView` existing scaffold, `TimelinePane` list pattern.
**Validation:** Check `MANIFESTO.md` (bound ownership, no raw owning pointers), `CODING.md` (`.at()`, `not`/`and`/`or`, brace init), `SPEC.md` §5.12 layout.

### Step 4: Conflict Resolver Commands and Lifecycle (`TITProcessor`, `TITModel`)
**Scope:** `Source/TITProcessor.cpp`, `Source/TITModel.cpp`
**Action:**
1. Add `"conflictResolve"` to `history tab` modes in `Source/TITModel.cpp:commandModes[]`.
2. In `TITProcessor::isCommandActive()`, activate `conflictSpace`, `conflictEnter`, and `historyTab` in `map::EditorMode::conflictResolve`.
3. On entering `map::EditorMode::conflictResolve` (in `events.add (Id::mode, ...)`): build the 3 version labels per `SPEC.md` §5.12 table (`isMerging`, `isRebasing`, dirty stash, branch switch) using `text::Conflict::*` and call `git.readConflicts (labels)`.
4. On `Id::selectedIndex` change on `Id::conflict` (and when `Id::conflict` populates): gather the 3 `Id::patch` properties from the selected file's 3 `Id::version` children and call `git.readVersions (patchLines)`.
5. Register `historyTab` in `conflictResolve` mode to cycle `Id::focusedPane` (`(pane + 1) % ConflictView::numPanes`).
6. Register `conflictSpace`: when `Id::focusedPane != map::ConflictPane::files`, write `versionIndex = pane - map::ConflictPane::base` to selected file's `Id::selectedIndex` and its label to `Id::attribute`, and set footer toast `Marked: {file} → {version}`.
7. Register `conflictEnter`: verify every child of `Id::conflict` has `Id::selectedIndex != TITGitProcessor::noVersion`; if any is unmarked, set `Id::message` to the mark-all hint; else call `runGit (TITGitProcessor::getConflictLines (getGitTree(), conflict))`.
8. In `cancelMode()` when `mode == map::EditorMode::conflictResolve`: call `runGit (TITGitProcessor::getConflictAbortLines (getGitTree()))`.
**Inventory:** `TITGitProcessor::readConflicts()`, `readVersions()`, `getConflictLines()`, `getConflictAbortLines()`, `noVersion`, `text::Conflict::*`, `map::ConflictPane`.
**Validation:** Check `SPEC.md` §5.12 end-to-end, `CODING.md` (consume event payload, no bail-out guards, no magic numbers).

### Step 5: Interactive Rebase UI (`RebaseView`) and Commands (`TITView`, `TITProcessor`, `TITModel`)
**Scope:** `Source/RebaseView.h`, `Source/RebaseView.cpp`, `Source/TITView.h`, `Source/TITView.cpp`, `Source/TITProcessor.cpp`, `Source/TITModel.cpp`
**Action:**
1. Create `Source/RebaseView.{h,cpp}` (`jam::PaneComponent` + `juce::ListBox` + `juce::ListBoxModel` + `juce::ValueTree::Listener` bound to `Id::rebase`), painting each commit's action (`Id::attribute`), short hash (`Id::id`), and subject (`Id::value`), with `j`/`k`/`Up`/`Down` updating `Id::rebase`'s `Id::selectedIndex`.
2. Mount `RebaseView` in `TITView` for `map::EditorMode::rebaseList`; when entering `map::EditorMode::rebaseReword`, prefill `InputView::setDocument()` with the selected rebase commit's `Id::text` in `map::EditorMode::insert`.
3. In `TITProcessor::isCommandActive()`, activate `rebaseInteractive` in `history` mode and `rebaseSquash`, `rebaseFixup`, `rebaseReword`, `rebaseDrop`, `rebaseMoveDown`, `rebaseMoveUp`, `rebaseApply` in `rebaseList` mode.
4. Register rebase commands in `TITProcessor`:
   - `rebaseInteractive`: guard `Operation::pinned`, `WorkingTree::dirty` (`Commit or discard changes first`), and no unpushed commits (`No unpushed commits to rewrite`); otherwise call `git.readRebase (TITGitProcessor::getRebaseRange (getGitTree()))` and set `Id::mode = map::EditorMode::rebaseList`.
   - `rebaseSquash` / `rebaseFixup` / `rebaseDrop`: call `git.setRebaseAction (text::Rebase::squash / fixup / drop)`.
   - `rebaseReword`: set `Id::mode = map::EditorMode::rebaseReword`; `rewordSubmit` calls `git.setRebaseMessage (value)` and sets `Id::mode = map::EditorMode::rebaseList`.
   - `rebaseMoveDown` / `rebaseMoveUp`: call `git.moveRebaseCommit (1 / -1)`.
   - `rebaseApply`: open `map::Confirmation::rebaseInteractive` with commit count; confirmed command calls `git.setRebaseFiles()` and `runGit ({ TITGitProcessor::getRebaseLine (getGitTree()) })`.
5. In `cancelMode()`: `rebaseReword` returns to `rebaseList`; `rebaseList` returns to `history`.
**Inventory:** `TITGitProcessor::readRebase()`, `getRebaseRange()`, `getRebaseLine()`, `setRebaseAction()`, `setRebaseMessage()`, `moveRebaseCommit()`, `setRebaseFiles()`, `text::Rebase::*`, `map::Confirmation::rebaseInteractive`, `InputView`.
**Validation:** Check `SPEC.md` §5.14 parity, `CODING.md` (one object per `.h`/`.cpp`, no duplicate structs, no bail-out guards).

### Step 6: Setup Wizard UI (`SetupWizardView`) and Startup Gate (`TITView`, `TITProcessor`, `TITModel`, `Source/settings.md`)
**Scope:** `Source/SetupWizardView.h`, `Source/SetupWizardView.cpp`, `Source/TITView.h`, `Source/TITView.cpp`, `Source/TITProcessor.cpp`, `Source/TITModel.cpp`, `Source/settings.md`
**Action:**
1. Create `Source/SetupWizardView.{h,cpp}` (`jam::PaneComponent` + `juce::ValueTree::Listener` bound to `Id::setupStep` and `Id::git`), painting the active `map::SetupStep` (`welcome`, `prerequisites`, `generate`, `displayKey`, `complete`, `error`) using `text::Setup::*` and `TITGitProcessor::getPublicKey()`.
2. Mount `SetupWizardView` in `TITView` for `map::EditorMode::setupWizard`.
3. Add `setup wizard enter` (`return`) to `Source/settings.md` and `Source/TITModel.cpp:commandModes[]` (`"setupWizard"`), and activate `setupWizardEnter` in `TITProcessor::isCommandActive()` for `setupWizard` mode.
4. Update `TITProcessor::setModeFromOperation()`: when `Id::gitEnvironment != map::GitEnvironment::ready`, set `Id::setupStep` (`prerequisites` for `missingGit`/`missingSsh`, `welcome` for `needsSetup`) and set `Id::mode = map::EditorMode::setupWizard`.
5. Wire `setupWizardEnter`:
   - `welcome` -> `prerequisites` (or directly `email` when `gitEnvironment == needsSetup`).
   - `prerequisites` -> re-run `git.update()`; if `needsSetup` -> `email`; if `ready` -> exit wizard.
   - `displayKey` -> `complete`.
   - `complete` -> `git.update()` and `setModeFromOperation()`.
   - `error` -> `email`.
6. Wire `emailSubmit` in `inputCommands`: validate `@` (`text::Setup::emailMark`) and `.` (`text::Setup::domainMark`); if invalid, set `Id::message = text::Setup::emailInvalid`; else set `Id::setupStep = generate`, `Id::mode = setupWizard`, call `git.addSshKey (value)` + `git.addSshConfig()`. On completion (`Id::isRunning` becomes false during `generate`), copy `TITGitProcessor::getPublicKey()` to clipboard via `juce::SystemClipboard::copyTextToClipboard()` and advance to `displayKey` (or `error` on non-zero `Id::exitCode`).
7. In `cancelMode()`: `email` returns to `setupWizard` (`welcome`), `setupWizard` (`error`) returns to `email`.
**Inventory:** `TITGitProcessor::getGitEnvironment()`, `addSshKey()`, `addSshConfig()`, `getPublicKey()`, `map::SetupStep`, `map::GitEnvironment`, `text::Setup::*`, `map::CommandId::setupWizardEnter`, `emailSubmit`.
**Validation:** Check `SPEC.md` §5.2.1–5.2.2 and §5.2.8 parity, `CODING.md` (dispatch table over switch > 3 cases, no magic strings), `TIT_TEST_SETUP=1` test path.

### Step 7: Auto-Update Timer (`TITProcessor`)
**Scope:** `Source/TITProcessor.h`, `Source/TITProcessor.cpp`
**Action:**
1. Change `TITProcessor` inheritance from `private juce::Timer` to `private juce::MultiTimer` with `static constexpr int confirmTimerId { 1 };` and `static constexpr int autoUpdateTimerId { 2 };` (plus `pollIntervalMs { 10000 }`, `idleThresholdMs { 30000 }`, `msPerMinute { 60000 }`).
2. Route existing confirmation/toast timeout calls to `startTimer (confirmTimerId, confirmTimeoutMs)` / `stopTimer (confirmTimerId)`.
3. Start `startTimer (autoUpdateTimerId, pollIntervalMs)` in `prepare()` and stop both timers in `releaseResources()`.
4. Track `lastAutoUpdateMs` (`juce::int64`) initialized in `prepare()`. On `timerCallback (autoUpdateTimerId)`: check `Id::autoUpdate` enabled, not `Id::isRunning`, not `Id::isUpdating`, `Id::remote == map::Remote::hasRemote`, `Id::mode` is an operation menu (`operationMenus`), `now - lastActivity >= idleThresholdMs`, and `now - lastAutoUpdateMs >= intervalMinutes * msPerMinute`. When all hold, update `lastAutoUpdateMs = now` and call `git.update()`.
**Inventory:** `juce::MultiTimer`, `Id::lastActivity` (`Source/TITView.cpp:117`), `Id::autoUpdate` and `Id::updateInterval` (`Source/settings.md:12-13`), `TITGitProcessor::update()`.
**Validation:** Check `SPEC.md` §5.2.7 parity, `MANIFESTO.md` (bound timer teardown in `releaseResources()`, positive nesting, no magic numbers).

## BLESSED Alignment

- **B — Bound:** All new views (`RebaseView`, `SetupWizardView`) and timers (`juce::MultiTimer`) are owned by `TITView` and `TITProcessor` with RAII lifetime and explicit listener/timer teardown.
- **L — Lean:** Each view is one focused `.h`/`.cpp` unit; command, confirmation, footer, and wizard step routing use `jam::Function::Map` and `jam::HashMap` lookup tables (<= 3 branches).
- **E — Explicit:** All constants are `static constexpr`, all conditions use positive nesting, and all strings come from `cast/text.md` / `cast/identifiers.md`.
- **S — Single Source of Truth:** `TITModel::state` (`Id::branches`, `Id::conflict`, `Id::rebase`, `Id::setupStep`, `Id::lastActivity`, `Id::focusedPane`) is the sole state owner; views hold zero shadow state.
- **S — Stateless:** Views render directly from `TITModel::state` and forward user actions via `CommandManager` or `ValueTree` properties.
- **E — Encapsulation:** `TITProcessor` owns all git logic and confirmation routing; views never invoke git commands directly; `TITGitProcessor` remains unaware of views.
- **D — Deterministic:** Identical `ValueTree` state produces identical layout, footer, and command availability across all Stage 4b modes.

## Risks / Open Questions

- None — all Stage 4b behaviors, texts, confirmations, and backend git builders are specified in `SPEC.md` (§5.2, §5.7–5.8, §5.12, §5.14) and already present in `cast/identifiers.md`, `cast/text.md`, and `Source/TITGitProcessor.{h,cpp}`.
