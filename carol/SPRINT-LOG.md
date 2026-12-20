# SPRINT-LOG.md

**Project:** tit  
**Repository:** /Users/jreng/Documents/Poems/dev/tit  
**Started:** 2026-03-01

**Purpose:** Long-term context memory across sessions. Tracks completed work, technical debt, and unresolved issues. Written by PRIMARY agents only when ARCHITECT explicitly requests.

---

## 📖 Notation Reference

**[N]** = Sprint Number (e.g., `1`, `2`, `3`...)

**Sprint:** A discrete unit of work completed by one or more agents, ending with ARCHITECT approval ("done", "good", "commit")

---

## ⚠️ CRITICAL RULES

**AGENTS BUILD CODE FOR ARCHITECT TO TEST**
- Agents build/modify code ONLY when ARCHITECT explicitly requests
- ARCHITECT tests and provides feedback
- Agents wait for ARCHITECT approval before proceeding

**AGENTS NEVER RUN GIT COMMANDS**
- Write code changes without running git commands
- Agent runs git ONLY when user explicitly requests
- Never autonomous git operations
- **When committing:** Always stage ALL changes with `git add -A` before commit
  - ❌ DON'T selectively stage files (agents forget/miss files)
  - ✅ DO `git add -A` to capture every modified file

**SPRINT-LOG WRITTEN BY PRIMARY AGENTS ONLY**
- **COUNSELOR** or **SURGEON** write to SPRINT-LOG
- Only when user explicitly says: `"log sprint"`
- No intermediate summary files
- No automatic logging after every task
- Latest sprint at top, keep last 5 entries

**NAMING RULE (CODE VOCABULARY)**
- All identifiers must obey project-specific naming conventions (see NAMING-CONVENTION.md)
- Variable names: semantic + precise (not `temp`, `data`, `x`)
- Function names: verb-noun pattern (initRepository, detectCanonBranch)
- Struct fields: domain-specific terminology (not generic `value`, `item`, `entry`)
- Type names: PascalCase, clear intent (CanonBranchConfig, not BranchData)

**BEFORE CODING: ALWAYS SEARCH EXISTING PATTERNS**
- ❌ NEVER invent new states, enums, or utility functions without checking if they exist
- ✅ Always grep/search the codebase first for existing patterns
- ✅ Check types, constants, and error handling patterns before creating new ones
- **Methodology:** Read → Understand → Find SSOT → Use existing pattern

**TRUST THE LIBRARY, DON'T REINVENT**
- ❌ NEVER create custom helpers for things the library/framework already does
- ✅ Trust the library/framework - it's battle-tested

**FAIL-FAST RULE (CRITICAL)**
- ❌ NEVER silently ignore errors (no error suppression)
- ❌ NEVER use fallback values that mask failures
- ❌ NEVER return empty strings/zero values when operations fail
- ❌ NEVER use early returns
- ✅ ALWAYS check error returns explicitly
- ✅ ALWAYS return errors to caller or log + fail fast

**⚠️ NEVER REMOVE THESE RULES**
- Rules at top of SPRINT-LOG.md are immutable
- If rules need update: ADD new rules, don't erase old ones

---

## Quick Reference

### For Agents

**When user says:** `"log sprint"`

1. **Check:** Did I (PRIMARY agent) complete work this session?
2. **If YES:** Write sprint block to SPRINT-LOG.md (latest first)
3. **Include:** Files modified, changes made, alignment check, technical debt

### For User

**Activate PRIMARY:**
```
"@CAROL.md COUNSELOR: Rock 'n Roll"
"@CAROL.md SURGEON: Rock 'n Roll"
```

**Log completed work:**
```
"log sprint"
```

**Invoke subagent:**
```
"@oracle analyze this"
"@engineer scaffold that"
"@auditor verify this"
```

**Available Agents:**
- **PRIMARY:** COUNSELOR (domain specific strategic analysis), SURGEON (surgical precision problem solving)
- **Subagents:** Pathfinder, Oracle, Engineer, Auditor, Machinist, Librarian

---

<!-- SPRINT HISTORY STARTS BELOW -->
<!-- Latest sprint at top, oldest at bottom -->
<!-- Keep last 5 sprints, rotate older to git history -->

## SPRINT HISTORY

## Sprint 41: Clean-Room JUCE Removal (Stage 4), Amend Force-With-Lease, 2×2 Conflict Resolver, and Adversary Audit ✅

**Date:** 2026-12-20
**Duration:** Multi-session

### Agents Participated
- **CONDUCTOR (main session, agy):** Authored and executed `PLAN-tit-juce-free.md` Parts A–E, diagnosed and fixed Debug `--ResizableWindow--backgroundColourId` (`C1`), validated all 150 adversary findings (`F1`–`F150`) under the Design by Contract Filter, verified all 53 conformance cases on Debug and Release, ran the Doxygen hygiene pass, updated grand-scheme trackers, and logged the sprint.
- **ORACLE (adversary session, gemini-web / Gemini):** Audited 103 hand-authored files in 18 slices across `tit` and `jam` and emitted `F1`–`F150` in `ADVERSARY-tit-juce-free.md`.
- **Engineer (`5971c39a`, `3b273820`, `942f2639`):** Built the zero-JUCE C++ conformance suite (`test/`), migrated all `tit` sources, tables, and help generator to `<jam.h>` and `jam/cast/jam.cast`, implemented amend force-with-lease and the 2×2 Ours/Theirs conflict resolver, detached pulled-in JAM modules, and implemented all 132 accepted audit resolutions.
- **Housekeeper (`caroline --mcp`):** Executed `git-status` evidence checks, post-audit Doxygen generation, and git `commit-push`.
- **Instrumentalist (`caroline --mcp`):** Executed all `cast` Debug and unsigned Release verification builds (0 errors, 0 warnings).

### Files Modified (122 modified, 1 deleted, plus `test/` suite and regenerated `docs/xml/*`)
- `project-info.md`, `cast/{spell.md,cmake.cast,source.cast,files.md}`, `CMakeLists.txt`, `RELEASE.md` — removed all JUCE dependencies, switched to `<jam.h>` and `jam/cast/jam.cast`, wired `## modules`, `## help binary`, and `## app binary`.
- `Source/*.{h,cpp}`, `help/HelpFrames.cpp`, `Source/generated/*` — migrated all 24 `tit` headers and sources to clean-room `jam::*`, `jam::CommandTarget`, `jam::ThreadPool`, `jam::FixedSizeFunction`, `jam::Array`, `jam::Svg::getAttributedGraphics` + `jam::CpuGraphicsEngine`, `EXPECT`, and `JAM_DECLARE_NON_COPYABLE` (zero `juce::`, `JUCE_`, or `JuceHeader`).
- `SPEC.md`, `cast/{identifiers.md,text.md}`, `Source/{style.css,settings.md,TITProcessor.cpp,TITGitProcessor.{h,cpp},TITView.cpp,ConflictView.{h,cpp}}` — unified `amend` with `editCommitMessage` to always force-with-lease push when a remote exists; rebuilt `ConflictView` as a 2-row × 2-column Ours/Theirs layout (top file lists, bottom previews, `Space` selection in file lists, `BASE` removed); added `--ResizableWindow--backgroundColourId: var(--blank);` (`C1`).
- `test/{project-info.md,cases.md,cast/*,Source/{Main,Harness,ScreenNormalizer,CaseRunner,BaselineStore}.{h,cpp},baseline/*}`, `tests/switch-state.sh` — added zero-JUCE C++ PTY conformance harness covering 53 cases (35 git states, 10 CLI cases, 8 fuzzy/fullwidth/Unicode cases).
- `ARCHITECTURE.md`, `README.md`, `Doxyfile`, `carol/TRACKER.md`, `docs/{tagfile.xml,xml/*}` — updated docs for JAM clean room and regenerated Doxygen XML with `WARN_AS_ERROR = YES` (0 warnings).
- Deleted completed ephemeral files: `carol/PLAN-stage-4.md`, `PLAN-tit-juce-free.md`, `ADVERSARY-tit-juce-free.md`.

### Alignment Check
- [x] BLESSED principles followed
- [x] NAMES.md adhered
- [x] MANIFESTO.md principles applied
- [ ] Windows build and signed macOS Release cutover (`G7–G8`) remain open.

### Problems Solved
- **100% JUCE-free `tit` (Stage 4 Parts A–E):** Removed every JUCE module, header, macro, and build block from `tit`, `help/`, `cast/`, and `test/`.
- **Amend force-with-lease and 2×2 Conflict Resolver (ARCHITECT 2026-12-20 directive):** `amend` immediately force-with-lease pushes to any remote instead of creating divergence; `ConflictView` renders 2 rows × 2 columns (Ours | Theirs file lists over previews) with `Space` selection on file lists and `BASE` removed.
- **Adversary Audit (`F1`–`F150`, plus `C1`–`C2`):** Resolved all 132 validated findings plus `C1` (`Source/style.css:106` `--ResizableWindow--backgroundColourId`) and `C2` (`jam_FuzzyFinder.h:69` `JAM_DECLARE_NON_COPYABLE`); rejected 18 findings with file:line citations (`F2`, `F6`, `F11`, `F14`, `F23`, `F25`, `F30`, `F31`, `F32`, `F34`, `F51`, `F54`, `F57`, `F76`, `F83`, `F85`, `F134`, `F138`).
- **Verification and Conformance:** Debug (`cast cast/spell.md --debug`) and unsigned Release (`cast cast/spell.md --no-sign`) build with 0 errors and 0 warnings; `tit_test` passes **53 of 53** on both unsigned Release (zero stripping) and Debug (`--debug-banner`) with 0 assertions and 0 `LeakDetector` leaks (`/tmp/jam-leaks.log` absent); `doxygen Doxyfile` (`WARN_AS_ERROR = YES`) exits 0 with 0 warnings across all 24 headers.

### State for Continuation
- Signed macOS Release cutover (`G7–G8`: `cast cast/spell.md`) awaits ARCHITECT's explicit cutover instruction; `~/.local/bin/tit` remains untouched until cutover.
- Windows compilation of `tit` and `tit_test` remains open for the Windows pass.

### Debts Paid
- None

### Debts Deferred
- None

## Sprint 40: Force-With-Lease Auto-Push on Edit Commit Message ✅

**Date:** 2026-12-14
**Duration:** Not measured.

### Agents Participated
- CONDUCTOR: Gemini — Scoped force-with-lease auto-push on `editCommitMessage`, applied `@Engineer` patch, ran independent `@Auditor` pass, fixed the missing `Id::hasUpstream` gate, and logged the sprint.
- ENGINEER: Cloud `@Engineer` — Authored the 5-file `saw patch` adding `text::Git::forceWithLease`, `TITGitProcessor::getForceWithLeasePushLine()`, and `editCommitMessage` push chaining.
- AUDITOR: Independent Post-Code `@Auditor` — Audited all 5 changed files; caught the missing `Id::hasUpstream` guard that would have published local-only branches on commit-message edit.

### Files Modified (5 total)
- `cast/git.md:50` — Added `forceWithLease` (`--force-with-lease`) push option to the git text table.
- `Source/generated/Text.h:331` — Added `text::Git::forceWithLease` constant matching `cast/git.md`.
- `Source/TITGitProcessor.h:208-213` — Declared `TITGitProcessor::getForceWithLeasePushLine()` with Doxygen.
- `Source/TITGitProcessor.cpp:1549-1552` — Implemented `TITGitProcessor::getForceWithLeasePushLine()` composing `getPushLine()` and `text::Git::forceWithLease`.
- `Source/TITProcessor.cpp:1548-1557` — Updated `editCommitMessage` in `inputSubmit` to append `getForceWithLeasePushLine()` when both `Id::remote == map::Remote::hasRemote` and `Id::hasUpstream` are true; left `amend` local-only.

### Alignment Check
- [x] BLESSED principles followed
- [x] NAMES.md adhered
- [x] MANIFESTO.md principles applied

### Problems Solved
- Automatically force-with-lease pushes amended HEAD commit messages when a tracked remote upstream exists, while preventing unintended publication of local-only branches when `Id::hasUpstream` is false.

### State for Continuation
- All 5 files audited and Doxygen-verified; uncommitted in working tree and ready for ARCHITECT commit.

### Debts Paid
- None

### Debts Deferred
- None
## Sprint 39: History Source Cleanup, Amend Changes, and Edit Commit Message ✅

**Date:** 2026-12-14
**Duration:** Not measured.

### Agents Participated
- CONDUCTOR: Gemini — Audited `viewChanges`/`readChanges` redundancy, diagnosed `incomingOutgoing` `Id::source` binding, specified `amend` and `editCommitMessage` workflows with end-of-text caret positioning, coordinated `@Engineer` patches and independent `@Auditor` pass, verified Doxygen, and logged the sprint.
- ENGINEER: Cloud `@Engineer` — Authored exact `saw patch` edits for `viewChanges`/`readChanges` removal, `incomingOutgoing` `Id::source` wiring, `amend`/`editCommitMessage` commands, `TITGitProcessor::getHeadCommitMessage()`, and `InputView::setDocument()` end-of-text cursor placement.
- AUDITOR: Independent Post-Code `@Auditor` — Audited Sprint 39 changes across `InputView`, `TITGitProcessor`, `TITProcessor`, config tables, and generated headers (PASS, 0 violations, 0 bugs).

### Files Modified (10 total)
- `Source/TITProcessor.cpp:376,764,848,884,1541` — Removed redundant `viewChanges` menu/command; wired `Id::source` to `Id::reading` on `incomingOutgoing` and reset to `Id::history` on History entry/exit; added `amend` (dirty + `hasHead`) and `editCommitMessage` (clean + `hasHead`) with `HEAD` message pre-fill and `inputSubmit` dispatch.
- `Source/TITGitProcessor.{h,cpp}:55,181` — Removed dead `readChanges()` and added `getHeadCommitMessage()` reading `git log -1 --format=%B` with trailing whitespace trimmed.
- `Source/InputView.{h,cpp}:41,50` — Placed cursor at `(lastLine, editor.getCells (lastLine).size())` in `setDocument()` when `initialText` is non-empty and updated Doxygen.
- `Source/menu.md:12`, `Source/settings.md:44` — Removed `view changes`; added `amend` (`a`) and `edit commit message` (`e`) in `menuNormal`.
- `cast/identifiers.md:434`, `Source/generated/Identifiers.h:534,637` — Removed `viewChanges`; added `CommandId::amend` (`0x4a0006d`) and `CommandId::editCommitMessage` (`0x4a0006e`).
- `cast/git.md:136`, `Source/generated/Text.h:417` — Added `amendCommitFile` (`git commit --amend -F .git/COMMIT_EDITMSG`) and `headCommitMessage` (`git log -1 --format=%B`).

### Alignment Check
- [x] BLESSED principles followed
- [x] NAMES.md adhered
- [x] MANIFESTO.md principles applied

### Problems Solved
- Removed redundant `View changes` menu item and dead `TITGitProcessor::readChanges()` now that History Explorer covers working-tree changes.
- Fixed `Incoming / outgoing` sharing `HistoryView` without switching `Id::source` to `Id::reading` (and resetting back to `Id::history` on exit or normal History entry).
- Added `Amend changes` (`a`, dirty tree + `hasHead`) and `Edit commit message` (`e`, clean tree + `hasHead`) independent of remote state, with `HEAD`'s full commit message pre-filled and caret positioned at the end in insert mode.

### State for Continuation
- Sprint 37, Sprint 38, and Sprint 39 changes are uncommitted in working tree; ready for ARCHITECT commit.
- Untracked completed plan files (`PLAN-tit-jam-properties-migration.md`, `PLAN-tit-runtime-regression-fixes.md`) remain at repo root.

### Debts Paid
- None

### Debts Deferred
- None
## Sprint 38: Runtime Regression Fixes for `jam` Message Loop, Flat Header Rows, `Spinner`, and `MenuView` ✅

**Date:** 2026-12-14
**Duration:** Not measured.

### Agents Participated
- CONDUCTOR: Gemini — Investigated runtime regressions against `jam` and `cast`, authored `PLAN-tit-runtime-regression-fixes.md`, coordinated pre-plan Goldfish `@Auditor`, `@Engineer` patch implementation, Verification Build #1 and #2 (`ninja -C Builds/Release`), dual-slice post-code `@Auditor` review, DCF validation, post-audit Doxygen pass, and sprint logging.
- AUDITOR: Goldfish Pre-plan Auditor + Post-Code Auditors (Slice 1: processor/git; Slice 2: `Spinner`/`MenuView`) — Caught `jam::ThreadPool` constructor signature, stale non-repo header rows, `CallbackTimer` destructor safety, function-local static `jam::Identifier` teardown, `MenuView` paint/timer `isCacheReady` parity, early-exit in `setSpinner()`, and `childRemoved()` symmetry.
- ENGINEER: Runtime Regression Engineer — Authored exact `saw patch` edits for Steps 1–4 and all 6 validated post-code audit fixes.

### Files Modified (7 total)
- `Source/TITProcessor.h:24` — Replaced `juce::MultiTimer` and `juce::AsyncUpdater` with `jam::AsyncUpdater` and nested `CallbackTimer final : public jam::Timer` (`confirmTimer`, `autoUpdateTimer`).
- `Source/TITProcessor.cpp:178` — Defined `CallbackTimer` ctor/dtor/`timerCallback()`, migrated all timer call sites, wrote header rows flat onto `model->getProperties()` in `setHeader()` (clearing stale rows when `not isRepo`), and matched root header row additions in `childAdded()`.
- `Source/TITGitProcessor.h:18` — Replaced `juce::AsyncUpdater` with `jam::AsyncUpdater` and `juce::ThreadPool` (`pool`, `fetchPool`) with `jam::ThreadPool { threadCount }`.
- `Source/Spinner.h:18` — Removed custom `jam::Value value` member and `getValueObject()` override to use `jam::Component`'s `Id::value` property.
- `Source/Spinner.cpp:8` — Initialized `Id::value` to `false`, attached/detached `jam::Value::Listener` on `getProperties().getValue (Id::value)`, and hid spinner by default (`setVisible (false)`).
- `Source/MenuView.h:80` — Added `setSpinner()` declaration with Doxygen.
- `Source/MenuView.cpp:73` — Gated `MenuView::spinner` timer and History row draw on `not isCacheReady` and a disabled `map::CommandId::history` item, added `list.repaint()` on `Id::isCacheReady` change, and mirrored `childAdded()` in `childRemoved()`.

### Alignment Check
- [x] BLESSED principles followed
- [x] NAMES.md adhered
- [x] MANIFESTO.md principles applied

### Problems Solved
- Background git queries and periodic timers never fired under `START_JAM_APPLICATION` because `TITProcessor` and `TITGitProcessor` still inherited `juce::AsyncUpdater` / `juce::MultiTimer` / `juce::ThreadPool` instead of `jam::AsyncUpdater` / `jam::Timer` / `jam::ThreadPool`.
- Header remained permanently blank because `TITProcessor::setHeader()` and `childAdded()` looked for a removed `Id::header` intermediate node instead of flat root properties bound by `jam_ViewPanel`.
- Header Braille spinners stayed stuck visible at top-left because `Spinner` held an invalid default-constructed `jam::Value` skipped by `ViewPanel` parameter binding and never called `setVisible (false)`.
- Menu banner flickered continuously and churned PNG placements every 80 ms in `notRepo` because `MenuView::spinner` ran whenever `isCacheReady` was `false` regardless of whether a disabled History row existed.

### State for Continuation
- Release binary rebuilt cleanly (`ninja -C Builds/Release`, exit 0, zero warnings/errors). Ready for ARCHITECT runtime verification and commit (Sprint 37 + Sprint 38 remain uncommitted in working tree).

### Debts Paid
- None

### Debts Deferred
- None

## Sprint 37: Unified `jam::Properties`, `jam::Model`, and `jam::File` Migration ✅

**Date:** 2026-12-14
**Duration:** Not measured.

### Agents Participated
- CONDUCTOR: Gemini — Investigated `jam` commit `3b6f4a39f` breaking changes, authored `PLAN-tit-jam-properties-migration.md`, executed Steps 1–5 across 41 files, ran Verification Build #1 and #2 (`ninja -C Builds/Release`), ran DCF validation on all `@Auditor` slice findings, applied confirmed fixes, and completed the post-audit Doxygen pass.
- @Auditor: 6 narrow slices (`c_c09cd330698fd009`, `c_8688cdf5cdbfceed`, `c_f3560836e3f72679`, `c_536bfe41bcc83d91`, `c_1fb7973e6bbff2ec`, `c_b7fc2d0de0a695a0`) — Audited all migrated view, modal, pane, model, and config files against `MANIFESTO.md`, `CODING.md`, `NAMES.md`, and the locked PLAN.

### Files Modified (41 total)
- `CMakeLists.txt`, `project-info.md` — Removed retired `jam_juce_wrapper` module reference and updated build configuration.
- `Source/Main.cpp` — Migrated application entry macro to `START_JAM_APPLICATION`.
- `Source/TITModel.{h,cpp}`, `Source/ConfigModel.{h,cpp}` — Migrated from `juce::ValueTree` / `jam::Model::state` / `jam::Parameter<T>` to `jam::Properties`, `jam::Model::getProperties()`, `jam::Parameters`, `jam::PropertyValue`, and `jam::File`; fixed `const char*` -> `bool` `std::variant` trap on `globalQuitKey` (`ConfigModel.cpp:60`) and removed `.toStdString()` string-boundary violation (`ConfigModel.cpp:20`).
- `Source/TITGitProcessor.{h,cpp}`, `Source/TITProcessor.{h,cpp}` — Migrated all tree reads/writes, `jam::Properties::Listener` overrides (`propertyChanged`, `childAdded`), `jam::PropertyConvert` accessors, `jam::Parameters::load<T>`, and `model.storeValue`.
- `Source/BranchView.{h,cpp}`, `Source/CommitInspectModal.{h,cpp}`, `Source/ConflictView.{h,cpp}`, `Source/FilesPane.{h,cpp}`, `Source/HelpModal.{h,cpp}`, `Source/HistoryView.{h,cpp}`, `Source/InputView.{h,cpp}`, `Source/MenuView.{h,cpp}`, `Source/RebaseView.{h,cpp}`, `Source/SetupWizardView.{h,cpp}`, `Source/Spinner.{h,cpp}`, `Source/TITView.{h,cpp}`, `Source/TimelinePane.{h,cpp}`, `Source/ViewerPane.{h,cpp}`, `Source/BannerView.cpp`, `Source/TITStyle.cpp` — Migrated views, panes, and modals to `jam::Properties` / `jam::Properties::Listener`, `jam::Value`, `std::min`/`std::max`/`jam::clip`, explicit `double` casts for `Id::proportions`, removed unused header includes (`TITModel.h`, `Generated.h`), and updated stale Doxygen comments.

### Alignment Check
- [x] BLESSED principles followed
- [x] NAMES.md adhered
- [x] MANIFESTO.md principles applied

### Problems Solved
- Resolved full build break against `jam` commit `3b6f4a39f` after retirement of `juce::ValueTree`, `jam::Model::state`, `jam::Parameter<T>`, `jam::Model::Object`, and `jam::Math::{min,max,clip}`.
- Caught and fixed critical C++17 `std::variant` implicit `const char*` -> `bool` bug on `globalQuitKey` in `Source/ConfigModel.cpp:60` by wrapping as `jam::String { globalQuitKey }`.
- Removed `.toStdString()` boundary violation in `Source/ConfigModel.cpp:20`, explicitized `double` casts in `Source/HistoryView.cpp:312,319`, renamed loop counter `count` to `index` in `Source/CommitInspectModal.cpp:102`, and pruned 10 unused header includes.

### State for Continuation
- Verification Build #2 (`ninja -C Builds/Release`) passed with exitCode 0, 0 warnings, signed, notarized (`22e2dbbf-886c-46af-99c5-ee378adcc8af`, Accepted), and stapled to `../Release/tit v0.0.1 macOS.pkg`.
- Deprecated-token sweep (`ValueTree|toJuceIdentifier|jam::Math|ParameterText|getValueTree|juce::var|Model::Object|TITModel::state|juce::Value`) across `Source/` returned 0 hits.
- Note: `doxygen Doxyfile` aborts on pre-existing undocumented `Source/TITStyle.h:5` (`WARN_AS_ERROR`); not in scope for this sprint.

### Debts Paid
None

### Debts Deferred
None

## Sprint 36: History Cache Ready Fix, One `jam::Spinner`, and Config getOrCreate Contract ✅

**Date:** 2026-12-08
**Duration:** Not measured.

### Agents Participated
- CONDUCTOR: Claude — Found the History regression and the config segfault. Wrote and executed `PLAN-history-cache-spinner-ssot.md`. Validated each Engineer return by its own read. Ruled on the 12 Auditor findings. Synced SPEC.md and ARCHITECTURE.md. Wrote and corrected the doxygen blocks.
- Engineer: implemented PLAN steps 2-7, the config fixes, and the accepted audit fixes.
- Auditor: one wholesale audit over the tit and JAM files of the sprint. 12 findings and one bug.
- Housekeeper (caroline): read the `jam_tui` include rows of `jam/user-modules-info.md`. Wrote the `jam_Spinner.h` doxygen patch.
- Instrumentalist (caroline): verification builds 1 and 2, and git-diff evidence.

### Files Modified (24 total)
- `Source/TITGitProcessor.cpp:398-411` — the history feed completion stores `isCacheReady` 1 and flushes. No code set it back to 1 before this, so History stayed `History...`.
- `Source/TITGitProcessor.cpp:181-212` — `addJob` captures `directoryGeneration`, and writes its records only when the generation is still current. This is the same check as `update()` (:77, :86).
- `jam/jam_tui/view/jam_Spinner.h/.cpp` — new `jam::Spinner`: the frame index, the 80 ms `juce::TimedCallback`, and the `StyleCustom::drawSpinner()` call with `consoleSpinnerColourId`. It is the one spinner (ARCHITECT: "all spinner must be SSOT, the one that ConsoleView use").
- `jam/jam_tui/view/jam_ConsoleView.h/.cpp` — owns one `jam::Spinner`. Its own frame and timer members are gone.
- `Source/Spinner.h/.cpp` — the header spinner owns one `jam::Spinner`. `start` and `stop` are private.
- `Source/MenuView.h/.cpp` — the History row paints one `jam::Spinner` while the row is inactive. The constructor and `valueTreePropertyChanged` share one start or stop decision.
- `jam/jam_terminal/style/jam_StyleTerminal.h:25-26/.cpp` — public `popupMenuItemInsetCells`, read by `drawPopupMenuItem()` and the MenuView overlay.
- `jam/jam_style/jam_StyleCustom.h/.cpp` — `getSpinnerFrame` is private and does not wrap the index again. `jam::Spinner` owns the range.
- `Source/menu.md:26`, `Source/style.css`, `cast/identifiers.md` — the fixed `⠋` glyph and `spinnerInterval` are gone.
- `jam/user-modules-info.md:6301-6302` — the `jam_Spinner` include rows, before ConsoleView. The cast spell writes `jam_tui.h/.cpp` from these rows.
- `jam/jam_markdown/document/jam_ConfigDocument.cpp:1053-1073` — `getOrCreateFileDocument` writes the default text when the file is missing, then checks the version (ARCHITECT: "if config not found on disk, means virgin. write. then check version, etc.").
- `jam/jam_markdown/document/jam_ConfigDocument.cpp:166-176`, `jam_ConfigValidator.cpp` — alias keys no longer need to be in `map::ColourId` or `map::FontId`. The writer and the reader shape the key by text only, and the default document decides validity (ARCHITECT: "why asking to hardcode any logic?").
- `jam/jam_markdown/document/jam_ConfigDocument.h/.cpp` — `isFaceKey` and `isColourKey` replace three copies of the face and colour row tests.
- `ARCHITECTURE.md:43, :48, :82, :89`, `SPEC.md` — one `jam::Spinner`, the `jam_tui` listing, and no File(s) history (Ruling 40).

### Alignment Check
- [x] BLESSED principles followed
- [x] NAMES.md adhered
- [x] MANIFESTO.md principles applied

### Problems Solved
- History stuck at `History...`: nothing set `isCacheReady` back to 1. The history feed completion now sets it.
- `rm -rf ~/.config/tit/` then `tit` gave a segfault. Sprint 196 of JAM moved the terminal colour ids out of `map::ColourId`. Then the default theme text failed the `alias` rule, `ConfigDocument::getOrCreate (files::theme, …)` returned null (`ConfigModel.cpp:114`), and `getVersion()` dereferenced it.
- The build failed with `no type named 'Spinner'`: the `jam_Spinner` include lines were in the generated headers, not in `user-modules-info.md`.
- Auditor findings F1, F2, F5-F9, F12 and the stale-job bug are resolved. F3, F4, F10 and F11 are rejected: F3 by `jam_ConfigValidator.h:37` (the `window` rule keeps CssWriter output valid), F4 by `jam_Document.h:1325-1328` (no second copy exists), F10 because the carried default is the contract fallback, and F11 by ARCHITECT's "write. then check version".

### State for Continuation
- Verification build 2: `cast cast/spell.md` exit 0, no errors, no warnings.
- After the alias-key change there is no runtime report. Remove `~/.config/tit/` before the next run. A `theme.md` written before the change has terminal keys in long form, and they fail `failUnknownKey`.
- The JAM doxygen XML is not regenerated: `ninja doxygen` has no `build.ninja` in the JAM root. Housekeeper patched `jam_Spinner.h` only. CONDUCTOR wrote the other blocks.
- ling only indexes JAM and tit. The changes to `jam::ConsoleView`, `jam::StyleTerminal`, `jam::StyleCustom` and the config path reach every JAM app. Those apps are not checked.
- `PLAN-history-cache-spinner-ssot.md` is complete and deleted. `PLAN-stage-4b.md` status is not checked.

### Debts Paid
- None

### Debts Deferred
- None

## Sprint 35: TITModel Decomposition into Lean Runtime Model and ConfigModel ✅

**Date:** 2026-12-04
**Duration:** 03:30

### Agents Participated
- CONDUCTOR: Gemini — Diagnosed `TITModel` god-object smells against `end` and `eve`, built 5-layer Framework Inventory, authored and executed `PLAN-tit-model-refactor.md`, filtered Auditor findings, validated Doxygen pass, and synced `ARCHITECTURE.md`.
- ENGINEER: Gemini (`carol_worker`) — Implemented all 5 plan steps, resolved runtime `QUIT` duplicate-key bug and validated Auditor findings, synced `ARCHITECTURE.md`, removed `PLAN-tit-model-refactor.md`, and finalized zero-warning Doxygen blocks.
- AUDITOR: Gemini Neon (`carol_worker`) — Audited sprint files against `MANIFESTO.md`, `CODING.md`, and `NAMES.md`, catching the `prompt` mode-shadowing bug on `left`/`right`/`delete backward`, duplicate `minUpdateInterval` literal, and formatting gaps.
- HOUSEKEEPER / INSTRUMENTALIST (`caroline --mcp`) — Performed JAM UMI discovery, ran `cast` regeneration and Debug builds, and ran initial Doxygen pass.

### Files Modified (13 total)
- `Source/settings.md` — Added `mode` column to `## keys` (109 commands + 3 `prompt` rows), keeping `version: 0.0.1`.
- `Source/parameters.md` — Expanded `## model` (31 rows) and added `## git` (28 rows) and `## chain` (3 rows) parameter tables.
- `cast/identifiers.md`, `cast/spell.md`, `Source/generated/*` — Added `Id::chain`, `Id::quit`, and `map::Chain` (`@bimapIdentifier`).
- `Source/TITModel.h`, `Source/TITModel.cpp` — Slimmed from 429 lines to 109 lines of pure runtime state driven by `Source/parameters.md` and `map::Chain`, plus `resetGit()`; removed all hardcoded key/git/chain arrays and config I/O.
- `Source/ConfigModel.h`, `Source/ConfigModel.cpp` — Added dedicated `jam::Model` owning `~/.config/tit/settings.md` and `~/.config/tit/theme.md` loading, validation, mode-aware `jam::TextEditor::getDefaultKeys()` merge (`hasOverlappingMode`), `jam::Model::setValuesFrom`/`addChildrenFrom` theme overlay, and preference persistence.
- `Source/TITProcessor.h`, `Source/TITProcessor.cpp` — Wired `jam::SharedInstance<ConfigModel> config`, moved `setInterval` clamping (`minUpdateInterval` at class scope) into `TITProcessor`, and replaced `TITModel::toKeyType` with `jam::Format::toScreamingSnakeCase`.
- `Source/TITView.cpp`, `Source/TITGitProcessor.cpp` — Switched config watch/reload and preference reads to `ConfigModel`, and replaced manual git reset loops with `model.resetGit()`.
- `ARCHITECTURE.md` — Synced module map, `ConfigModel` ownership, `settings.md` `mode` column, and `parameters.md` tables.
- `PLAN-tit-model-refactor.md` — Deleted after completion.

### Alignment Check
- [x] BLESSED principles followed
- [x] NAMES.md adhered
- [x] MANIFESTO.md principles applied
- [x] `doxygen Doxyfile` passes with 0 warnings (`WARN_AS_ERROR=YES`)

### Problems Solved
- Eliminated 429-line `TITModel` god-object, 109-row hardcoded `commandModes[]` table, `getDefaultGitValues()`, `getGitTexts()`, `setStyleTree()`, and `toKeyType()` in favor of markdown tables (`settings.md`, `parameters.md`), `map::Chain`, and JAM APIs (`ModelLayout`, `ConfigDocument::getValueTree`, `Model::setValuesFrom`/`addChildrenFrom`, `Format::toScreamingSnakeCase`).
- Fixed `jam::ConfigValidator` `duplicate key: QUIT` rejection by keeping a single `quit` row in `settings.md` and appending global `Id::quit` (`globalQuitKey`) in `ConfigModel::getUserTree()`.
- Fixed `ConfigModel::getUserTree()` mode-shadowing bug where `prompt` rows for `left`, `right`, and `delete backward` dropped `TextEditor`'s `insert`/`normal`/`visual` default bindings.

### State for Continuation
- Run `cast cast/spell.md --debug` once `caroline` is idle to compile the final post-audit fixes (`hasOverlappingMode`, `globalQuitKey`, `minUpdateInterval`, `StringArray` paren-init, `settings.md` `version: 0.0.1`).

### Debts Paid
- None

### Debts Deferred
- None

## Sprint 34: Init & Remote UX Overhaul, Input Labels, Modal Validation Alerts & Menu Shortcut SSOT ✅

**Date:** 2026-12-03
**Duration:** 01:45

### Agents Participated
- CONDUCTOR: Gemini — Diagnosed init/remote/input UX defects, planned and implemented dual-field init form, modal validation alerts, console-mode routing, empty-remote/unborn-branch handling, menu shortcut SSOT, audit remediation, and Doxygen pass.

### Files Modified (15 total)
- `cast/text.md`, `Source/generated/Text.h` — Added SSOT strings (`remoteNoCommits`, `ok`, `invalidInput`, `commitMessage`, `rewordCommit`, `branchNameInvalid`, `inputDual`, `remoteUrlOptional`).
- `cast/identifiers.md`, `Source/generated/Identifiers.h`, `Source/generated/Generated.cpp` — Removed duplicate `Id::source` owned by `jam/cast/core.md:198`.
- `Source/InputView.h`, `Source/InputView.cpp` — Parameterized `textPropertyId` (default `Id::text`) and let `Tab`/`↑`/`↓` bubble out of `prompt` mode.
- `Source/TITView.h`, `Source/TITView.cpp` — Wired `jam::PaneComponent::setTopLeftLabel` across all input modes, added stacked `remoteInputView` in `initialBranchName` mode with `Tab`/`↑`/`↓` focus switching, and extended `showMessageBox()` with `jam::MessageBox::showScopedAlert`.
- `Source/TITProcessor.h`, `Source/TITProcessor.cpp` — Added `setAlert()`, `getInputError()`, and `getShortcut()` reading menu shortcuts directly from `model->state[Id::keys]`; routed `init` and `clone` through `runGit()`; added unborn-branch header status and `getPushLine` fallback for `addRemote` when `Id::headHash` is non-empty.
- `Source/TITGitProcessor.h`, `Source/TITGitProcessor.cpp` — Split `setGitIgnore()`/`getInitLines()` and `setCloneDirectory()`/`getCloneLines()`, added `isValidBranchName()`, and gated `setHeadAuto`/`setUpstreamOrigin` on non-empty `Id::headHash`.
- `Source/menu.md`, `Source/settings.md` — Removed duplicate `shortcut` column from `menu.md`; updated `init here` to `d` and `init subdir` to `s`.

### Alignment Check
- [x] BLESSED principles followed
- [x] NAMES.md adhered
- [x] MANIFESTO.md principles applied

### Problems Solved
- Eliminated unlabeled `InputView` prompts and silent failures by wiring `PaneComponent::setTopLeftLabel`, prefilling `main` for `initialBranchName`, validating all submits with `jam::MessageBox::showScopedAlert`, and routing `init`/`clone` through `runGit()` into console mode.
- Collapsed repository init into a single two-field form (required branch + optional remote) with `d`/`s` location shortcuts.
- Fixed `addRemote` failing with `Cannot determine remote HEAD` on unborn repos and fixed header displaying `No remote configured.` when a remote exists.
- Eliminated menu shortcut drift by deriving all menu shortcut badges from `model->state[Id::keys]` SSOT and removing the duplicate `shortcut` column from `Source/menu.md`.

### State for Continuation
- None — sprint fully closed, nothing open.

### Debts Paid
- None

### Debts Deferred
- None

## Sprint 33: Stage 4b Views, BLESSED Contract Audit, PaneComponent Border Labels, Native Arrow Scrollbars & ValueTree FileTreeComponent ✅

**Date:** 2026-12-02
**Duration:** 02:30

### Agents Participated
- CONDUCTOR: Gemini — Implemented Stage 4b (`BranchView`, `ConflictView`, `RebaseView`, `SetupWizardView`, `MultiTimer` auto-update), full BLESSED contract remediation, btop-style `PaneComponent` border labels, native JUCE arrow scrollbars, and `Model::Component` `FileTreeComponent` redesign across `tit` and `jam`.
- AUDITOR (`JAM Contract Auditor`, `TIT Contract Auditor`) — Independent unbiased audits of `jam` and `tit` diffs; validated findings resolved before build and Doxygen sign-off.

### Files Modified
- `Source/BranchView.{h,cpp}`, `Source/ConflictView.{h,cpp}`, `Source/RebaseView.{h,cpp}`, `Source/SetupWizardView.{h,cpp}`, `Source/ListNavigation.{h,cpp}` — Stage 4b views on `jam::MatrixComponent` / `jam::PaneComponent`, encapsulated `Getters`/`Events` channels (no `RunProcessor` or `TITGitProcessor.h` leaks), shared `ListNavigation::getRowDelta()`, and `TITStyle` row/header/text helpers.
- `Source/TITProcessor.{h,cpp}`, `Source/TITView.{h,cpp}`, `Source/TITGitProcessor.cpp`, `Source/TITModel.cpp`, `Source/TITStyle.{h,cpp}`, `Source/FilesPane.{h,cpp}`, `Source/TimelinePane.{h,cpp}`, `Source/BannerView.{h,cpp}`, `Source/CommitInspectModal.{h,cpp}`, `Source/HelpModal.cpp`, `Source/MenuView.cpp`, `Source/ViewerPane.{h,cpp}`, `Source/Main.cpp` — Moved 12 hardcoded metrics to `Source/style.css`, moved `conflictMarkAll` to `cast/text.md`, eliminated raw char literals in favour of `Chars::*`, converted `cancelMode()` and `getActionColourId()` to LUTs, renamed `handleAutoUpdate()` to `pollRemoteUpdate()`, and completed zero-warning Doxygen pass across all 24 headers.
- `../jam/cast/{core,style}.md`, `../jam/jam_gui/layout/jam_PaneComponent.{h,cpp}`, `../jam/jam_gui/widgets/jam_FileTreeComponent.{h,cpp}`, `../jam/jam_style/jam_StyleCustom.{h,cpp}`, `../jam/jam_terminal/style/jam_StyleTerminal.{h,cpp}` — Added `IconId` arrows/triangles, `PaneComponent` renderer-agnostic edge labels (`╭─┐label┌─╮` / `╰─┘label└─╯`), CSS-driven `paneComponentPadding`, native JUCE 1-cell arrow scrollbars (thumb-only), and stateless `Model::Component` `FileTreeComponent` over `ValueTree` with `AsyncUpdater` coalescing and `StyleCustom::drawFileTreeItem()`.
- `ARCHITECTURE.md` — Updated module inventory and status through Stage 4b.

### Alignment Check
- [x] BLESSED principles followed (verified by two independent Auditor subagents)
- [x] `doxygen Doxyfile` zero warnings across all 24 `tit` headers
- [x] Universal Release build (`cast cast/spell.md`) clean

## Sprint 32: History Pane Focus Consistency and Bare Escape Dispatch Fix ✅

**Date:** 2026-12-02
**Duration:** 00:18

### Agents Participated
- CONDUCTOR: Gemini — Traced pane focus asymmetry across `TimelinePane`, `FilesPane`, and `ViewerPane`, traced bare `Esc` buffering in `jam::TerminalAppProcessor`, and applied fixes in `jam` and `tit`.

### Files Modified (3 total)
- `../jam/jam_tui/processor/jam_TerminalAppProcessor.cpp:119-128` — Start `endsWithStrictPrefix()` at `minPrefixLength { 2 }` (`\x1b[`) so bare `Esc` (`\x1b`) dispatches immediately instead of waiting for a split CSI/paste/SGR prefix.
- `Source/TimelinePane.cpp:94-98` — Remove `l` and `Right` from pane-focus switch; keep `Return` to enter `FilesPane`.
- `Source/FilesPane.cpp:154-158` — Keep `h` and `Left` bound only to `fileTree.collapseOrSelectParent()`, and keep `Return` bound to `fileTree.toggleOrActivateSelected()`. `ctrl+h`, `ctrl+l`, and `Tab` own pane focus across all History panes.

### Alignment Check
- [x] BLESSED principles followed
- [x] NAMES.md adhered
- [x] MANIFESTO.md principles applied

### Problems Solved
- Bare `Esc` in History Explorer did not return to menu because `endsWithStrictPrefix()` matched length `1` (`\x1b`) against `\x1b[200~` and `\x1b[<`, keeping `hasMoreInput` true in `TerminalKeyboard::getKeyLength()`. Fixed by requiring `minPrefixLength { 2 }`.
- `l` in `TimelinePane` moved focus to `FilesPane` while `h` in `FilesPane` collapsed folders first and `h` in `ViewerPane` never moved focus left. Fixed by restricting pane focus changes to `ctrl+h`, `ctrl+l`, and `Tab`, with `Return` entering `FilesPane` or `ViewerPane`.

### State for Continuation
- Changes are edited on disk and not yet rebuilt or committed (`tit`: `Source/TimelinePane.cpp`, `Source/FilesPane.cpp`; `jam`: `jam_tui/processor/jam_TerminalAppProcessor.cpp`).
- Verify `Esc` returns from History Explorer to menu and `ctrl+h`/`ctrl+l`/`Tab` switch panes after rebuilding `tit`.

### Debts Paid
- None

### Debts Deferred
- None

---
## Sprint 31: Native JUCE Ellipsis Truncation, DEC 2026 Sync-Output Fix, Parallel Subsecond Init, Dedicated Fetch Lane, Coalesced Flushes, Vivid Green Palette & Dual-Subagent Audit ✅

**Date:** 2026-12-01  
**Role:** TELECASTER (+ 2 independent unbiased Diff Auditor subagents for `jam` and `tit`)  
**Status:** Complete — Release built & installed to `~/.local/bin/tit`, Doxygen clean (`0` warnings)

### Changes Made

- **`jam` (`/Users/jreng/Documents/Poems/dev/jam`):**
  - `patch/juce-attributed-text-hook.patch`: Added `bool useEllipsesIfTooBig = false` to `LowLevelGraphicsContext::drawAttributedText(...)` and forwarded `useEllipsesIfTooBig` from `Graphics::drawText`.
  - `jam_terminal/graphics/jam_TerminalGraphicsContext.{h,cpp}`: Implemented `setTruncatedCells()` inside `drawJustifiedCells()` to clamp bounded draws (`quantized.width > 0`), preserve wide/`spacerTail` atoms cleanly, and emit `…` (`U+2026`) when `useEllipses` is true. Updated `@param useEllipses` Doxygen on both declarations.
  - `jam_gui/windows/jam_TerminalComponentPeer.cpp`: Added missing DEC 2026 `syncOutput` close (`map::CSI::resetMode`) before `write (frame)` — eliminating the 2000 ms terminal sync-output freeze on every menu switch and paste — and removed duplicate nested `if (auto* editor ...)` check.
  - `jam_tui/processor/jam_TerminalAppProcessor.cpp`: Replaced `hasIncompleteSgrTail()` with `hasIncompleteSequence()` + `endsWithStrictPrefix()` to hold incomplete bracketed paste sequences (`\x1b[200~` without `\x1b[201~`), scan SGR only after completed pastes, and handle split prefix chunk boundaries.
- **`tit` (`/Users/jreng/Documents/Poems/dev/tit`):**
  - `Source/TimelinePane.cpp`: Sized `shaArea` dynamically (`juce::jmax (shaWidth, sha.length()) + shaGap`) so 8+ char hashes always keep a 1-cell gap before the subject.
  - `Source/style.css`: Boosted `--sage` to `#2EE86C` and routed `--Ansi--colour2ColourId` and `--Console--successColourId` to `var(--sage)` alongside `--TextEditor--addedColourId` and `--Console--diffAddedColourId`.
  - `cast/git.md` (+ `cast` regen): Updated `status` to `git status --porcelain=v2 --branch`, collapsing 6 serial subprocesses into 1.
  - `Source/TITGitProcessor.{h,cpp}`: Cached `git --version` / `ssh -V` once per process against `userHomeDirectory`, parallelized `setRepositoryGit()` / `addJob()` / `addUnsavedChanges()`, derived `currentHash` from `head`, gated `commitDate` to detached mode, added dedicated `fetchPool` handing off post-fetch refresh to single-writer `pool` under `directoryGeneration` ABA guard, explicitly drained both pools in `~TITGitProcessor()`, chunked `setRecords()` (`maxRecordsPerTick = 64` + `juce::AsyncUpdater` + Release-safe `terminator == end` / `consumedEnd`), and removed dead `hasUpstream()` / `isLfsReady()`.
  - `Source/TITProcessor.{h,cpp}`: Coalesced `Id::git` property flushes through `juce::AsyncUpdater::handleAsyncUpdate()`.
  - `ARCHITECTURE.md`, `carol/TRACKER.md`: Updated concurrency rules, revision history, and live verification metrics.

### Verification

- **Build & Docs:** `tit` Release built and installed to `~/.local/bin/tit`; `doxygen Doxyfile` clean (`0` warnings).
- **Live PTY Benchmarks:** `MENU_READY: 217–257 ms` Release, Down-arrow menu highlight switch `0–3 ms` (DEC 2026 `\x1b[?2026l` confirmed), `Cmd+V` bracketed paste `0 ms` delta, `jam` Timeline `HAS_ELLIPSIS: 1` and `HAS_8CHAR_HASH_GAP: 1`.
- **Dual-Subagent Audit:** All CRITICAL/HIGH/MEDIUM contract findings filtered against BLESSED/CODING/NAMES and resolved (wide-char truncation, SGR-inside-paste & split-prefix framing, single-writer `fetchPool` → `pool` handoff, `directoryGeneration` ABA guard, explicit pool drain on teardown, Release-safe FIFO `consumedEnd`, dead `hasUpstream`/`isLfsReady` removal, Doxygen `@param` parity). Fake-carrier struct suggestions rejected per MANIFESTO.

---
## Sprint 30: History Explorer Polish, `jam::FileTreeComponent`, `jam::SearchBar`, Cast NF PUA `IconId`, SGR Mouse, Palette & Shortcut SSOT, `settings.md` / `tit` Rename & Independent Dual-Subagent Audit ✅

**Date:** 2026-12-01
**Duration:** not recorded

### Agents Participated
- TELECASTER: `jam` + `tit` design and implementation, `PaneComponent` LookAndFeel border/padding contract, `jam::FileTreeComponent` and `jam::SearchBar` extraction, SGR mouse pipeline, palette realignment (`jreng-filter-strip`, no `--safflower`), bold hash & shortcut SSOT, `user.md` → `settings.md`, `titc` → `tit`, audit filtering and remediation, header Doxygen pass, and doc sync.
- Two unbiased read-only audit subagents (**JAM Contract Auditor**, **TIT Contract Auditor**): independent contract audits against `MANIFESTO.md`, `CODING.md`, `NAMES.md`, `SPEC.md`, and `ARCHITECTURE.md`.

### Key Changes
**JAM (`~/Documents/Poems/dev/jam/`):**
- `cast/style.md`, `cast/spell.md`, `generated/jam_Style.{h,cpp}` — cast-generated `map::IconId` (NF PUA file/folder glyphs, subtle single-cell git status `+`/`~`/`-`/`R`/`?`/`!`, `ellipsis`) and `map::fileExtensionIcon` (64 filename/extension entries); zero hardcoded PUA bytes in C++.
- `jam_style/jam_StyleCustom.{h,cpp}`, `jam_terminal/style/jam_StyleTerminal.{h,cpp}` — added `getIcon()`, `getFileIconId()`, `getPaneBorderSize()`, and `getScrollBarContentGap()` (`1` cell in `StyleTerminal`); moved `SharedInstance<map::IconId>` to `StyleCustom` member.
- `jam_gui/widgets/jam_FileTreeComponent.{h,cpp}` (NEW) — renderer-agnostic file tree for `tit` (TUI) and `eve` (GUI); open/closed folder icons replace disclosure triangles, subtle status glyphs sit tight against file icons with distinct contrast, `+n`/`-n`/`~n` anchor right while filenames truncate with `…`, `moveHalfPage()` scales by `cellHeight`, RAII `std::make_unique<Item>`, and focus-gated selection highlight.
- `jam_gui/widgets/jam_SearchBar.{h,cpp}` (NEW) — absorbed `tit::SearchBar` into `jam::SearchBar : public jam::TextEditor` (direct focus without `focusGained` bounce, `lastSyncedText` race guard, `juce::Value` binding).
- `jam_terminal/mouse/jam_TerminalMouse.{h,cpp}`, `jam_gui/windows/jam_TerminalComponentPeer.cpp`, `jam_tui/processor/jam_TerminalAppProcessor.{h,cpp}`, `jam_tui/app/jam_TerminalApp.{h,cpp}` — enabled DEC SGR (1006) mouse reporting, strict digit/semicolon SGR decoder (`LookupTable` + horizontal-wheel guard), cleared `heldMouseButtons` on `Type::move`, extracted `setMouseInput()`.

**TIT (`~/Documents/Poems/dev/tit/`):**
- `Source/style.css` — realigned `:root` to `jreng-filter-strip` (no `--safflower`), added `--sage: #52D17A` for `--TextEditor--addedColourId` and `--Console--diffAddedColourId`.
- `Source/TITStyle.{h,cpp}`, `Source/FilesPane.{h,cpp}`, `Source/TimelinePane.{h,cpp}`, `Source/HistoryView.{h,cpp}`, `Source/TITView.cpp` — default History focus on `TimelinePane`, focus-gated highlights with guarded `Id::focusedPane` sync, hidden horizontal scrollbars, right scrollbar gap, bold `consoleHashColourId` hashes everywhere, bold `popupMenuShortcutTextColourId` shortcuts everywhere (`drawShortcutFooter` + `TITStyle::drawBracketedShortcut`), migrated `FilesPane` to `jam::FileTreeComponent` and `HistoryView` to `jam::SearchBar`, qualified all 29 `juce::Component::FocusChangeType` occurrences.
- `Source/TITProcessor.{h,cpp}`, `Source/TITModel.{h,cpp}`, `Source/menu.md`, `Source/settings.md`, `Source/Main.cpp`, `Source/Logo.cpp` — fixed missing `else` in `cancelMode()` (console Esc abort bug), resolved `x` collision (`reset discard changes` = `x`, `replace local` = `X`), added `"quit"` to `commandModes[]`, removed dead `isTerminalInput()`/`isTerminalOutput()`, added `jassert (drawable != nullptr)`, renamed `user.md` → `settings.md`, eliminated all `titc` references, untracked `.cache/` and `.project` and added to `.gitignore`.
- `SPEC.md`, `ARCHITECTURE.md`, `tests/QC-coverage-matrix.md`, `carol/TRACKER.md` — synced shortcuts, `settings.md`, `tit` naming, `jam::FileTreeComponent`, `jam::SearchBar`, and `--PopupMenu--shortcutTextColourId: var(--poseidonJr)`.

### Verification
- `cast cast/spell.md --debug` (`x86_64` + `arm64`): exit `0`, zero warnings.
- `doxygen Doxyfile` in `tit` (`WARN_AS_ERROR=YES`) and targeted `doxygen -` on all touched `jam` headers (`WARN_AS_ERROR=YES`): exit `0`, zero warnings.

---

## Sprint 29: Console Overhaul, EVE Cursor Hardening, `map::EditorMode::prompt` One-Liner SSOT, Remote/Repo URL Validator, Independent Audit Remediation & `tit` Doxygen ✅

**Date:** 2026-11-30
**Duration:** not recorded

### Agents Participated
- TELECASTER: Implemented `ConsoleView` 1-cell rounded border (`consolePane`) + `ConsoleDocument` zero-copy LAF highlighting + chain echo/finish banners, fixed phantom startup `shellExited`, hardened EVE `TerminalProcessor` cursor restore on `OSC 133 A`, added `config` (`/`) mode, unified all single-line inputs and `SearchBar` onto `jam::TextEditor` `map::EditorMode::prompt`, implemented SSOT remote/repository URL validation with live footer feedback and Enter lock, fixed `prompt` cursor end-of-line clamping, filtered and remediated all independent audit findings across `tit` and `jam`, created `Doxyfile` and completed zero-warning Doxygen across all 24 `tit` headers + touched `jam` headers, and synced `ARCHITECTURE.md` and `SPEC.md`.
- Independent read-only Auditor subagents (**TIT Code Auditor**, **JAM Code Auditor**): Unbiased contract audit against `MANIFESTO.md`, `CODING.md`, `NAMES.md`, `SPEC.md`, and `ARCHITECTURE.md` across all touched `tit` and `jam` files.

### Files Modified (29 total across `tit` and `jam`)
- `jam/cast/{core,gui,style,terminal}.md` (+ regenerated `jam/generated/jam_{Core,Gui,Style}.h`) — added rounded box corners (`boxRound*`, sorted alphabetically), `EditorMode::prompt = 36`, `console*ColourId` (`0x4a00020..0x4a0002b`), and `deleteBackward` `prompt` binding.
- `jam/jam_terminal/processor/jam_TerminalProcessor.{h,cpp}` — added `write()` (with `reply` drain, `syncOutput` gate, `Id::cursor`/`Id::isWrapPending` publish, and `jassert`), restored `cursorVisible` + `defaultShape` on `OSC 133 A`.
- `jam/jam_terminal/style/jam_StyleTerminal.cpp` — switched `drawPaneOutline()` to rounded box corners.
- `jam/jam_gui/widgets/jam_TextEditor.{h,cpp}` — added `map::EditorMode::prompt` (direct typing, bar caret, hidden `statusBar`, `Id::text` sync at `InsertLine`/`Id::mode` boundaries, `setText()` helper, `isTextInputActive()` end-of-line cursor clamp) and updated Doxygen.
- `jam/jam_gui/windows/jam_TerminalComponentPeer.cpp` — routed hardware steady-bar cursor via `editor->isTextInputActive()`.
- `tit/Source/ConsoleDocument.{h,cpp}`, `tit/Source/TITStyle.{h,cpp}`, `tit/Source/style.css` — added `ConsoleDocument` (`jam::CodeDocument`) + zero-copy `TITStyle::getLineGraphics()` highlighting (`applyToCodepoints`, `HashMap` keyword colours, `headerColours`/`tintColour` naming), plus `paneBorderCells`/`singleLineInputRows` metrics.
- `tit/Source/TITRunProcessor.{h,cpp}`, `tit/Source/TITGitProcessor.{h,cpp}` — added `addOutput()`, once-per-chain buffer clear, `$ <command>` echo, finish/abort banners, `cancel()`/`setShellExit()` race fix, and table-driven `isValidUrl()` SSOT validator.
- `tit/Source/InputView.{h,cpp}`, `tit/Source/SearchBar.{h,cpp}`, `tit/Source/TITView.{h,cpp}`, `tit/Source/TITProcessor.{h,cpp}`, `tit/Source/TITModel.cpp` — unified single-line inputs and `SearchBar` on `jam::TextEditor::setText()` + `prompt` mode, mirrored live `Id::text`, added `config` (`/`) mode, gated `remoteUrlSubmit`/`repositoryUrlSubmit` on `isValidUrl()` in `isCommandActive()`/`performInput()`/`getFooterHint()`, renamed `inputHandlers` → `inputCommands`, deduplicated `isInputMode()`, and removed double `setActiveView()`.
- `tit/Doxyfile`, `tit/Source/{BranchView,ConflictView,ConsoleView,Separator,Spinner,TextView}.h`, `tit/cast/{identifiers,text,spell}.md`, `tit/ARCHITECTURE.md`, `tit/SPEC.md` — initialized `tit` Doxygen (`WARN_AS_ERROR=YES`, 0 warnings, `docs/xml/` + `docs/tagfile.xml`), cleaned dead `cast/text.md` entries, and synced docs.

### Alignment Check
- [x] BLESSED principles followed
- [x] NAMES.md adhered
- [x] MANIFESTO.md principles applied

### Problems Solved
- Prevented broken TUI subprocesses from leaving EVE terminal with a hidden cursor (`OSC 133 A` cursor restore).
- Eliminated phantom startup `✗ Failed (exit 1)` (`Id::shellExited` init) and `cancel()`/`setShellExit()` duplicate finish-line race.
- Fixed `TextEditor::setCursor()` clipping `prompt` mode cursor at `cells.size() - 1` after arrow navigation.
- Fixed `TerminalProcessor::write()` reply FIFO leak and `TITStyle::getCellLengthBytes()` per-cell heap allocation + `widthClass` bug.

### State for Continuation
- Verify `tit` build (`cmake --build Builds/Debug -j8`) and Doxygen (`doxygen Doxyfile`) both exit `0`; working trees in `tit` and `jam` are uncommitted awaiting ARCHITECT commit.
- Next sprint: review provisional two-pane History Explorer UX (`Source/HistoryView.*`, `SPEC.md` §5.11, `ARCHITECTURE.md`) with ARCHITECT.

### Debts Paid
- None

### Debts Deferred
- None

---
**Status:** Complete & Audited (`cast cast/spell.md --debug` exit `0`, Doxygen `WARN_AS_ERROR=YES` exit `0`)

### Work Completed
1. **Crash & Focus Fixes (`tit`):**
   - Fixed `SIGBUS` on startup (`TITView::valueTreePropertyChanged` hitting uninitialized `events`) by ordering `events`/`navigation` before child components in `Source/TITView.h` and `Source/HistoryView.h`.
   - Fixed `ctrl+h`/`ctrl+l` stuck on left pane + `juce_Component.cpp:3036` assert by keying `HistoryView::setFocus()` on `map::Pane::*` (static zero-allocation target map), syncing `resized()` on `Id::focusedPane` change for zoom mode, and deduplicating `HistoryView::isLeftPaneFocused()`.
2. **CSS-Driven `StyleCustom::getMonoMetrics()` Seam (`jam`, preserving EVE):**
   - Reverted hardcoded `StyleTerminal::getMonoMetrics()` override that broke GUI-mode EVE pixel metrics.
   - Implemented `StyleCustom::getMonoMetrics()` using `StyleManager::getWidthClass (sheet) == AttributedChar::narrow` (matching `StyleMarkdown`): `fontSize: 1em` sheets (`tit`, `TerminalPage`) resolve to `{ 1.0f, 1.0f, 1.0f }`; pixel sheets (EVE, GUI apps) keep `Typeface` pixel metrics.
3. **`InputView` & `jam::TextEditor` Full Core Parity (`tit` & `jam`):**
   - Registered `TextEditor` commands once in `TextEditor::TextEditor()` (seeding default keys when empty, removing dead `setLiveBlock()` registration) and added arrow-key bindings (`"cursor left/down/up/right"`) for `insert normal visual` in `TextEditor::getDefaultKeys()`.
   - Updated `CommandManager::setKeyPresses()` to unquote only double-quoted multi-word tokens (preserving Vim `'` / `"` bindings).
   - Added Kitty `CSI u` decoding (`TerminalKeyboard::decodeCsiU()`, handling `:3` release events, `:shiftedCodepoint`, PUA rejection, and `Ctrl`/`Alt`/`Cmd` text suppression).
   - Merged `jam::TextEditor::getDefaultKeys()` with `Source/user.md` (overlaying disk `user.md` onto embedded defaults in O(N) via `TITModel::getKeysTree()`): `Enter` submits, `Shift+Return` / `Ctrl+J` inserts newline (`split line`), `Esc` transitions `INSERT → NORMAL` and returns to menu from `NORMAL`.
   - Styled `InputView` with `StyleCustom::drawPaneBackground`/`drawPaneOutline`, `focusOfChildComponentChanged()` repaint, all 8 `--TextEditorStatusBar--*` colour IDs, and high-contrast selection (`dolphin` on `mediterranea`, removing dead `--terminalText`).
4. **Hardware Terminal Cursor & Safe Selection Highlight (`jam`):**
   - Added `TerminalEncoder::writeCursorPosition()` (`CUP`) and `writeCursorShape()` (`DECSCUSR`) with precondition assertions.
   - Wired `TerminalComponentPeer::performAnyPendingRepaintsNow()` to emit native `DECSCUSR` (`steadyBar` in `INSERT`, `steadyBlock` in `NORMAL`/`VISUAL`/`TERMINAL`) + `CUP` + `DECTCEM` clipped to peer & editor bounds, restoring `defaultShape` on exit.
   - Added `AttributedString::setBackground()` (in-place `bgColourId` update preserving grapheme clusters, wide-char `spacerTail`, and OSC 8 hyperlinks) and used it in `TerminalGraphicsContext::fillCells()` (`shouldTintText = true` for `fillRect`, `false` for `fillPath`) so `VISUAL` / `V-BLOCK` selection renders over text cleanly.
5. **Dual Independent Read-Only Audits, Doxygen & Docs:**
   - Spawned independent read-only Auditors for `tit` and `jam`; filtered and fixed all critical/major contract violations, code smells, and Doxygen gaps.
   - Updated `SPEC.md` §5.5, `ARCHITECTURE.md`, `carol/TRACKER.md`, and `carol/SPRINT-LOG.md`. History UX review remains scheduled for next sprint.

---

## Sprint 27: Stage 4 — Lock-Free `ConsoleView`/`InputView`, Two-Pane `HistoryView`, 1-Cell Scrollbar, `< 1s` Startup (`scout`), Independent Audit Remediation & Doxygen Pass ✅
**Date:** 2026-11-30
**Duration:** not recorded

### Agents Participated
- TELECASTER: Stage 4 implementation (`ConsoleView`/`InputView` wiring, two-pane `jam::MatrixComponent` `HistoryView`, `TimelinePane`, `FilesPane`, `ViewerPane`, `SearchBar`, `CommitInspectModal`, `HelpModal`), 1-cell `StyleTerminal` scrollbar fix, `scout` startup profiling and `< 1s` optimization, contract filtering of independent Auditor findings, full remediation, comprehensive header Doxygen pass (0 warnings), and `ARCHITECTURE.md`/`SPEC.md`/`TRACKER.md` updates.
- Independent read-only Auditor subagent (**CAROL Contract Auditor**): unbiased contract audit against `MANIFESTO.md`, `CODING.md`, `NAMES.md`, `SPEC.md`, and `ARCHITECTURE.md` across all Stage 4 `tit` and `jam` files.

### Files Modified
**JAM (`~/Documents/Poems/dev/jam/`):**
- `cast/core.md` (+ regenerated `generated/jam_Core.h`) — added box-drawing and disclosure glyphs (`boxTopLeft`, `boxTopRight`, `boxBottomLeft`, `boxBottomRight`, `boxVertical`, `boxTeeRight`, `triangleRight`, `triangleDown`).
- `jam_gui/layout/jam_PaneComponent.{h,cpp}` — added `focusOfChildComponentChanged()` -> `repaint()` so focus-aware pane outlines update immediately on keyboard focus transitions.
- `jam_terminal/style/jam_StyleTerminal.{h,cpp}` — implemented `drawPaneBackground()`, `drawPaneOutline()`, `drawTreeviewPlusMinusBox()`, `getDefaultScrollbarWidth()` (`1`), `getMinimumScrollbarThumbSize()` (`1`), and `drawScrollbar()` (paints 1-cell thumb first on blank cells, then track outside thumb span).

**TIT (`~/Documents/Poems/dev/tit/`):**
- `project-info.md`, `cast/{identifiers,git,text,spell}.md` (+ regenerated `Source/generated/*`), `Source/style.css`, `Source/user.md` — linked `jam_fuzzy`, added `HistoryState` (`browse`/`inspect`), `HistoryModal`, `commitFiles`/`isLoaded`/`previewCommand`, metadata-only `historyLog`, on-demand `commitFiles`, History CSS metrics & `--PaneComponent--*` colours, and Vim History bindings (`ctrl+h`, `ctrl+l`, `ctrl+w <`/`>`/`=`/`w`, `]c`/`[c`, `n`/`N`, `t`/`v`/`s`/`w`/`c`/`H`/`K`/`?`).
- `Source/TITRunProcessor.{h,cpp}` — collapsed double reset into `resetBuffer()`, added continuous `triggerAsyncUpdate()` drain in `process() noexcept`, and lazy `prepare()` on first `run()`.
- `Source/TITGitProcessor.{h,cpp}` — switched `historyLog` to metadata-only + on-demand cached `readCommitFiles()`, batched `flushRecords()`, removed `patch`/`versions` eager startup `prepare()`, removed fake-carrier `PreviewRequest` and `onSplitAnsi` `callAsync` in favor of single `ByteFIFO` -> `feedCompletion` routing, enforced both `maxPreviewBytes` and `maxPreviewLines`, replaced non-portable `cat -- ` with cross-platform `juce::File::loadFileAsString()`, fixed `readChanges()` to reuse `addUnsavedChanges()`, aligned all verb names (`setShellExit`, `runNextCommandLine`, `setRecords`, `addFileEntries`, `getFileEntries`, `getPreviewLine`, `getSizeText`, `getSplitDiff`), replaced raw `[]`/`it`/`.second`/`[&]`/raw ANSI-UTF8 literals, and added comprehensive header Doxygen.
- `Source/TITProcessor.{h,cpp}` (deleted `Source/TITProcessorHistory.cpp`) — consolidated into one translation unit per `CODING.md`, replaced `performInput()` and `cancelMode()` chains with `inputHandlers` `Function::Map` and ordered step array, moved `pendingInputCommand` into `TITModel` (`Id::command`), removed `StyleManager::getConfig()` from `setHeader()`, gated footer/preview updates to eliminate State 1 header flicker, wired `historyNextHunk`/`historyPrevHunk`/`historyNextMatch`/`historyPrevMatch`, and completed header Doxygen.
- `Source/TITModel.{h,cpp}` — added SSOT `getActiveCommit()` and `getActiveFile()`, removed dead `menuModesText`/`allMenuModesText` and duplicate `tables.removeChild()`, fixed `getKeysTree()` `UPPER_SNAKE_CASE` identifier conversion, and completed header Doxygen.
- `Source/HistoryView.{h,cpp}`, `Source/TimelinePane.{h,cpp}`, `Source/FilesPane.{h,cpp}`, `Source/ViewerPane.{h,cpp}`, `Source/SearchBar.{h,cpp}`, `Source/CommitInspectModal.{h,cpp}`, `Source/HelpModal.{h,cpp}`, `Source/TITView.{h,cpp}` — refactored to stateless `jam::MatrixComponent` + `jam::PaneComponent` (`END` pattern) with `StyleCustom::getMetric()` split clamping (`minLeftWidth`/`minRightWidth`), `juce::Value`-bound `SearchBar`, `jam::HashMap` status colour lookup, bounds-checked `.at()`, structured bindings, `.compare()` text checks, and zero-warning Doxygen.
- `ARCHITECTURE.md`, `SPEC.md`, `carol/TRACKER.md` — synced to Stage 4 codebase SSOT and documented the provisional History Explorer design (from superseded Stage 4 plan) slated for next-sprint design discussion.

### Alignment Check
- [x] BLESSED principles followed — single `ByteFIFO` -> `feedCompletion` async pipeline, zero fake-carrier structs, zero `callAsync`, zero manual state outside `TITModel`, one-object-one-TU restored.
- [x] NAMES.md & CODING.md adhered — verb contract (`set*`/`get*`/`add*`/`run*`), `.at()` bounds checking, structured bindings, `jam::HashMap` / `jam::Function::Map` dispatch, explicit lambda captures, `Chars::*` vocabulary.
- [x] Performance verified (`scout`) — startup to ready menu reduced from `1499ms` to `731ms` (Debug build, `< 1s` target met); `diffcore_rename_extended` and `builtin_diffstat` eliminated from startup path.
- [x] Doxygen verified — `doxygen` with `WARN_AS_ERROR=YES` exits `0` with zero warnings across all 12 touched headers.

### Problems Solved
- **Missing 1-cell scrollbar:** `TerminalGraphicsContext::fillCells()` only writes blank cells; drawing the vertical track before the thumb caused the thumb `fillRect()` to be dropped. Painting the thumb first and track outside the thumb span restored crisp 1-cell scrollbars.
- **Slow startup (`1499ms -> 731ms` Debug):** `scout` profiling pinpointed `git log -M --raw --numstat` (`diffcore_rename_extended` + `builtin_diffstat` + `git_inflate`), 5× eager `TerminalBuffer::prepare()` (65k rows each), and per-record `Id::numRecords` wakeups. Switching to metadata-only `historyLog` + cached on-demand `readCommitFiles()`, lazy `patch`/`versions` prepare, and batched `flushRecords()` cut startup in half.
- **Header flicker & delayed focus borders:** Gated `requestFilePreview()` to `map::HistoryState::inspect`, skipped no-op `Id::footer` writes, and added `jam::PaneComponent::focusOfChildComponentChanged()` -> `repaint()`.
- **13 independent Auditor findings resolved:** Merged `TITProcessorHistory.cpp`, removed `PreviewRequest`/`onSplitAnsi`/`callAsync`, clamped split bounds via `minLeftWidth`/`minRightWidth`, added `ctrl+w <` and `]c`/`[c`/`n`/`N`, replaced `"cat -- "`, fixed `readChanges()` blank rows, and cleared all DRY/naming/bounds/branch-chain violations.

### State for Continuation
- `cast cast/spell.md --debug` passes cleanly (exit `0`, zero warnings, installed to `~/.local/bin/tit`).
- Next sprint: review and refine the provisional History Explorer UX design with ARCHITECT, then proceed to **Stage 4b** (`BranchView`, `ConflictView`, interactive rebase UI, setup wizard, clear-input confirm, auto-update timer) and **Stage 5** (Runtime QC matrix).
- Uncommitted working-tree changes span `tit` and `jam`; ARCHITECT to commit manually.

### Debts Paid
- Removed `StyleManager::getConfig()` layer violation in `TITProcessor::setHeader()` (deferred from Sprint 26).
- Consolidated `TITProcessor` into a single translation unit and unified all async worker results onto `ByteFIFO` -> `feedCompletion`.
- Completed comprehensive zero-warning Doxygen across all 12 touched `tit` headers.

### Debts Deferred
- Clear-input confirmation (`isClearConfirmActive`) → Stage 4b.
- Auto-update background poll timer (`SPEC` §5.2.7) → Stage 4b.
- `TITView` `panel->findChildWithID()` (Stage 1 pre-existing; awaits declarative `ViewPanel` visibility binding).

---

## Sprint 26: Stage 3 — Menu Execution, Shortcuts, Scoped `MessageBox`, Confirmations, Preferences, Audit & Doxygen ✅

**Date:** 2026-11-30
**Duration:** not recorded

### Agents Participated
- TELECASTER: Stage 3 design, implementation, JUCE-aligned naming refactor, separator polish, unbiased audit filtering, audit remediation, comprehensive header Doxygen pass, and `ARCHITECTURE.md`/`SPEC.md`/`TRACKER.md` updates.
- Two unbiased read-only audit subagents (**TIT Stage 3 Auditor**, **JAM Stage 3 Auditor**): independent contract audits against `MANIFESTO.md`, `CODING.md`, `NAMES.md`, `ARCHITECTURE.md`, and `SPEC.md`.

### Files Modified (26 total)
**JAM (`~/Documents/Poems/dev/jam/`):**
- `jam_gui/windows/jam_TerminalMessageBox.{h,cpp}` (deleted), `jam_gui/jam_gui.{h,cpp}`, `user-modules-info.md` — deleted redundant `TerminalMessageBox`; unified scoped `AlertWindow` APIs into `jam::MessageBox`.
- `jam_gui/windows/jam_MessageBox.{h,cpp}` — added `showScopedAlert`, `showScopedYesNoBox`, and `showScopedYesNoCancelBox` taking `std::string_view` (converting once via `Strings::fromView()` at the JUCE boundary); fixed missing `buttonYes` in legacy `showYesNoBox()`; switched `#ifdef _WIN32` to `#if JUCE_WINDOWS`; updated header Doxygen.
- `jam_tui/processor/jam_TerminalAppProcessor.{h,cpp}`, `jam_tui/app/jam_TerminalApp.cpp` — added virtual `systemRequestedQuit()` (default calls `JUCEApplicationBase::quit()`), guarded `window->getPeer()` with `jassert` + explicit `!= nullptr`, replaced `.inSeconds() * 1000.0` with `.inMilliseconds()`, deduplicated `readDisplay` lambda, named desktop/content constants, and added full header Doxygen.
- `cast/core.md` (+ regenerated `generated/jam_Core.h`), `jam_terminal/style/jam_StyleTerminal.{h,cpp}` — added `Chars::boxHorizontal` (`U+2500`), painted menu separators in `juce::PopupMenu::headerTextColourId`, refactored `drawPopupMenuItem()` with `std::array<int, 4>` foreground LUT and named constants, and added Doxygen for all 11 LookAndFeel overrides.

**TIT (`~/Documents/Poems/dev/tit/`):**
- `Source/MenuView.{h,cpp}` — replaced `keyPressed` branch chain and magic `'j'`/`'k'` with `jam::Function::Map` LUT (`Chars::lowerJ`/`lowerK`, `juce::KeyPress::*`), aligned names to JUCE (`updateContent`, `selectNextRow`, `returnKeyPressed override`), narrowed `valueTreeChildAdded` to `Id::menu`, removed `dynamic_cast` and redundant `setOutlineThickness (0)`, and added full header Doxygen.
- `Source/TITView.{h,cpp}` — implemented `juce::ApplicationCommandTarget` over `map::CommandId`, removed duplicate `quit` registration (fixing `juce_ApplicationCommandManager.cpp:75` assert), added focus forwarding via `createKeyboardFocusTraverser()`, reacted to `Id::mode == confirmation` via `ValueTree::Listener` (`showMessageBox()` calling `showScopedYesNoBox` / `showScopedYesNoCancelBox`), aligned names (`setHeaderRowsVisible`, `showMessageBox`, `messageBox`), and added full header Doxygen.
- `Source/TITProcessor.{h,cpp}` — added `isCommandActive`, `perform`, `modalStateFinished`, `systemRequestedQuit` (2s `juce::Timer` + running-operation guard), `getCommandId` (overloaded `p`/`r`), `getGitTree`, split `registerCommands` into `registerModeCommands`/`registerConfirmations`/`registerConfirmedCommands`, added 3-way `secondaryResult` handling on all 5 dual-action confirmations, eliminated per-call `HashMap` in `getFooterHint()`, switched `addMenuItem` to `getTableValueView` + `std::string`, removed `File(s) history`, removed dead `getGit()` / `requestClearConfirm()`, and added full header Doxygen.
- `Source/TITModel.{h,cpp}` — dropped multi-theme (`themes/<name>/`, `getThemeNames()`), loaded single `~/.config/tit/theme.md`, reloaded immediately in `setPreference()`, moved `getInstance()` out of header, promoted `setChild()` to public, renamed `mergeStyleTree` → `setStyleTree`, converted `commandModes` to `std::array`, and added full header Doxygen.
- `Source/TITRunProcessor.{h,cpp}` — fixed `std::out_of_range` crash on Push by falling back to `Id::terminal` `Id::winsize` in `getWinsize()` and preparing `terminalBuffer` before `tty->open()`; replaced `.inSeconds() * 1000.0` with `.inMilliseconds()`; added full header Doxygen.
- `Source/menu.md`, `Source/user.md`, `Source/style.css`, `cast/{files,identifiers,spell,text}.md` (+ regenerated `Source/generated/*`) — replaced 104 flat confirmation constants with 4 aligned `cast` LUTs (`map::Confirmation`, `@confirmationText`), updated shortcuts (`push` → `p`, `force push` → `f`), removed `File(s) history` and unused `checkingRemote`, aligned `--HeaderView--separatorColourId` to `var(--mediterranea)`.
- `ARCHITECTURE.md`, `SPEC.md`, `carol/TRACKER.md` — documented Stage 3 completion, single `theme.md`, and the Single Hierarchical History Browser decision (Ruling 40).

### Alignment Check
- [x] BLESSED principles followed — unidirectional MVP confirmations, zero `juce::String` in transit on new paths, `cast` LUTs for confirmations and menu keys, single `jam::MessageBox` API.
- [x] NAMES.md adhered — aligned `MenuView`, `TITView`, `TITProcessor`, `TerminalAppProcessor`, and `MessageBox` to JUCE native families (`returnKeyPressed`, `updateContent`, `perform`, `modalStateFinished`, `systemRequestedQuit`, `showScoped*`).
- [x] MANIFESTO.md principles applied — unbiased dual-subagent audit executed, findings filtered against CONTRACT, all accepted CRITICAL/HIGH/MEDIUM/LOW items remediated, comprehensive header Doxygen pass completed.

### Problems Solved
- **`juce_ApplicationCommandManager.cpp:75` assertion:** Removed duplicate `StandardApplicationCommandIDs::quit` registration from `TITView`; routed quit through `TerminalAppProcessor::systemRequestedQuit()`.
- **Push to remote `std::out_of_range` crash:** `TITRunProcessor` opened PTY with unallocated `terminalBuffer` when `ConsoleView` was unmounted (`winsize == 0x0`). Fixed via `Id::terminal` `winsize` fallback and lazy `prepare (winsize)`.
- **Silent drop of secondary destructive confirmation actions:** Caught by unbiased audit; added `showScopedYesNoCancelBox` (`1` = primary, `2` = secondary, `0` = Cancel/Esc) and handled `secondaryResult` in `TITProcessor::registerConfirmedCommands()`.
- **Missing Yes button in legacy `jam::MessageBox::showYesNoBox`:** Caught by unbiased audit; fixed with `juce::MessageBoxOptions::makeOptionsYesNo`.
- **Barely visible header separator & blank menu separator:** Aligned `--HeaderView--separatorColourId` to `var(--mediterranea)` and drew `Chars::boxHorizontal` in `StyleTerminal::drawPopupMenuItem()`.

### State for Continuation
- `cast cast/spell.md --debug` passes cleanly (exit code 0, zero warnings, installed to `~/.local/bin/tit`).
- Stage 3 complete; next sprint is **Stage 4a** (mount `ConsoleView` and `InputView` in `TITView` + design single hierarchical `History` browser UI).
- Uncommitted working-tree changes span `tit` and `jam`; ARCHITECT to commit manually.

### Debts Paid
- Deleted `jam::TerminalMessageBox`, removed multi-theme dead paths, removed legacy `File(s) history` carry-over, started comprehensive Doxygen across `tit` headers.

### Debts Deferred
- `TITProcessor::setHeader()` `descriptionIndent` lookup via `StyleManager` (Stage 1 pre-existing; move to `TITStyle::drawLabel` in Stage 4).
- `TITView` `panel->findChildWithID()` (Stage 1 pre-existing; awaits declarative `ViewPanel` visibility binding).
- Clear-input confirmation (`isClearConfirmActive`) → Stage 4a (`InputView`).
- Auto-update background poll timer (`SPEC` §5.2.7) → Stage 4a.

---

**Date:** 2026-11-29
**Duration:** not recorded

### Agents Participated
- TELECASTER: solo design, implementation, startup profiling, full BLESSED contract audit, violation fixes, and post-audit header doxygen pass across `jam` and `tit`.

### Files Modified (16 total)
**JAM (`~/Documents/Poems/dev/jam/`):**
- `jam_graphics/svg/jam_Svg.h:123-134`, `jam_graphics/svg/jam_SvgDrawing.cpp:25-78` — added `jam::Svg::drawBraille (juce::Graphics&, juce::Rectangle<int>, const juce::Image&)` with positive nesting (no bail-out guard) and header doxygen.
- `jam_terminal/buffers/jam_TerminalBuffer.h:196-205`, `jam_terminal/buffers/jam_TerminalBuffer.cpp:280-288` — exposed `isUsingInlineImages() const noexcept` (out-of-line definition + header doxygen) so `TerminalGraphicsContext` queries buffer capability without reading host environment variables.
- `jam_terminal/graphics/jam_TerminalGraphicsContext.cpp:488-509` — routed `drawImage()` through `buffer.isUsingInlineImages()` to emit OSC 1337 inline image placements when supported or fall back to `jam::Svg::drawBraille()`.
- `jam_terminal/style/jam_StyleTerminal.cpp:63-95` — replaced bail-out guard with positive nesting `if (not isSeparator)`.
- `jam_gui/windows/jam_TerminalComponentPeer.h:186-197`, `jam_gui/windows/jam_TerminalComponentPeer.cpp:179-190` — replaced hardcoded inline-image flag with `shouldUseInlineImages()` checking `TERM_PROGRAM` against known inline-image hosts (`END`, `iTerm.app`, `WezTerm`, `ghostty`).
- `jam_gui/widgets/jam_BrailleComponent.{h,cpp}` (deleted), `jam_gui/jam_gui.{h,cpp}`, `user-modules-info.md` — removed `jam::BrailleComponent` widget now that braille rendering lives in `jam::Svg::drawBraille()` behind `TerminalGraphicsContext::drawImage()`.
- `jam_tui/app/jam_TerminalApp.h:1-112`, `jam_tui/app/jam_TerminalApp.cpp:13-33` — unified graphics ownership onto `jam::CpuGraphicsEngine& graphicsEngine { jam::CpuGraphicsEngine::getOrCreate() }` (resolving null `ImageLoader` segfault), moved 4 non-template member definitions out of header, and added full header doxygen.

**TIT (`~/Documents/Poems/dev/tit/`):**
- `Source/Logo.h:1-21`, `Source/Logo.cpp:1-15` — parameterized `getLogo (int width = 0, int height = 0)` for intrinsic or quantized raster sizes and added header doxygen.
- `Source/BannerView.h:1-47`, `Source/BannerView.cpp:1-54` — rendered logo via pure `g.drawImage`, centered using true cell pixel aspect from `TerminalWinsize`, quantized rasterization to `{ 256, 512 }` buckets, removed shadow `imageBounds` member and bail-out guard, extracted `getImageBounds()`, and added header doxygen.
- `Source/Main.cpp:45-56` — updated `writeHelp()` to call `jam::Svg::drawBraille()` directly.

### Alignment Check
- [x] BLESSED principles followed — single seam in `TerminalGraphicsContext::drawImage()`, unified `CpuGraphicsEngine::getOrCreate()` lifecycle, no shadow state, positive nesting throughout.
- [x] NAMES.md adhered — renamed `supportsInlineImages()` → `shouldUseInlineImages()`, named `defaultCellWidth` / `defaultCellHeight` / `smallRasterSize` / `largeRasterSize`.
- [x] MANIFESTO.md principles applied — deleted `BrailleComponent` cleanly, zero inline non-template bodies in headers, header-only doxygen with zero warnings on all touched symbols.

### Problems Solved
- **Null `ImageLoader` crash (`tit-2026-11-29-155629.ips`):** `TerminalApp` lacked a `CpuGraphicsEngine` owner when `TerminalBuffer::addInlineImagePlacement()` encoded PNGs via `ImageLoader::getOrEncode()`. Fixed by binding `TerminalApp::graphicsEngine` to `jam::CpuGraphicsEngine::getOrCreate()`.
- **Blurry / top-aligned inline cherry:** Fixed 128×128 SVG rasterization and 1:1 cell-space placement ignored ~1:2 terminal cell pixel aspect. Fixed via `TerminalWinsize` cell pixel aspect calculation and `{ 256, 512 }` quantized SVG raster buckets in `BannerView`.
- **Startup lag investigation:** Profiled `tit` with `sample` + `expect` PTY harness (`tests/repo/`, `TERM_PROGRAM=END`). Cold post-relink launch = `2129 ms` (~1680 ms macOS `syspolicyd`/AMFI scan); warm Debug `-O0` runs = `441 ms` header+image / `472 ms` menu (`BannerView` + `getLogo` + `encodePng` = 3/355 samples).
- **Audit violations:** Fixed 6 contract violations across `jam_SvgDrawing.cpp`, `jam_TerminalBuffer.{h,cpp}`, `jam_TerminalComponentPeer.{h,cpp}`, `jam_TerminalApp.{h,cpp}`, `jam_StyleTerminal.cpp`, and `BannerView.{h,cpp}`.

### State for Continuation
- `ninja -C Builds/Debug` passes cleanly (exit code 0, zero warnings, installed to `~/.local/bin/tit`).
- Header doxygen verified with zero warnings on all 6 touched headers (`jam_Svg.h`, `jam_TerminalBuffer.h`, `jam_TerminalComponentPeer.h`, `jam_TerminalApp.h`, `Source/BannerView.h`, `Source/Logo.h`).
- Uncommitted working-tree changes span both `tit` and `jam` repositories; ARCHITECT to commit manually.

### Debts Paid
- None

### Debts Deferred
- None

---

## Sprint 24: Declarative HTML Panel & View Layout, `TITStyle`, Footer, Menu, and Banner ✅

**Date:** 2026-11-29
**Duration:** not recorded

### Agents Participated
- TELECASTER: solo implementation across `jam` and `tit` — promoted universal `ViewManager`/`ViewPanel` into `jam_gui`, folded `jam_tui_bootstrap` into `jam_tui`, built `TITStyle`, replaced hand-coded `HeaderView`/`FooterView` with declarative `PanelLayout.html`, wired `ViewLayout.html` with `MenuView` and `BannerView`, added `popupMenuShortcutTextColourId`, fixed style tree overlay merge, updated `tests/switch-state.sh` to use `tests/remote/`, and verified debug builds.

### Files Modified (29 total)
**JAM (`~/Documents/Poems/dev/jam/`):**
- `jam_gui/view/jam_ViewManager.{h,cpp}`, `jam_gui/view/jam_ViewPanel.{h,cpp}`, `jam_gui/jam_gui.{h,cpp}` — promoted universal HTML + FlexBox `ViewManager`/`ViewPanel` (`emUnit = 1.0f`, guarded `#if JUCE_MODULE_AVAILABLE_jam_web && ! JUCE_MODULE_AVAILABLE_jam_plugin_bootstrap`); added `setLabelStyle()`, `getLength()`, `getContentExtent()` (auto-sizing nested flex containers with `flex-grow: 0`), visibility filtering in `addFlexItems()`, and `ComponentListener` relayout + `data-parameter` binding in `ViewPanel`.
- `jam_tui/` (`jam_TerminalApp`, `jam_TerminalAppProcessor`, `jam_TerminalView`) — folded `jam_tui_bootstrap` into `jam_tui` (deleted `jam_tui_bootstrap/`); aligned `TerminalView` with `PluginEditor` (`jam::File::Watcher::Listener`, `std::unique_ptr<jam::StyleTerminal>`).
- `jam_style/jam_StyleCustom.{h,cpp}` — added `getMetric (const juce::Identifier& metricId) const` delegating directly to `StyleManager::getMetrics<int> (sheet, metricId)`.
- `jam_terminal/style/jam_StyleTerminal.cpp:25-88` — `getLabelFont()` checks JUCE native `label.getFont().isBold()`; `drawPopupMenuItem()` draws shortcut text bold (`getPopupMenuFont().boldened()`) using `map::ColourId::popupMenuShortcutTextColourId` (falling back to `highlightedTextColourId` when highlighted).
- `cast/core.md`, `cast/gui.md`, `cast/style.md:287`, `generated/jam_Style.h:343,1138` — aligned flex Cast IDs (`center`, `spaceAround`, `spaceBetween`, `textAlign`) and added `popupMenuShortcutTextColourId` (`0x4a0001b`).

**TIT (`~/Documents/Poems/dev/tit/`):**
- `Source/TITStyle.{h,cpp}` — new `jam::StyleTerminal` subclass owning 100% of header and footer `ColourId` resolution via `jam::Function::Map` on row type. Deleted hand-coded `Source/HeaderView.{h,cpp}` and `Source/FooterView.{h,cpp}`.
- `Source/layout/PanelLayout.html`, `Source/layout/ViewLayout.html` — new W3C-compliant HTML layouts for `#HEADER` + `#FOOTER` and 50-50 `#menu` + `#banner` (auto-hiding `#banner` on narrow overflow via `min-width: 24em`).
- `Source/Separator.{h,cpp}` — new separator component registered for `PanelLayout.html`.
- `Source/MenuView.{h,cpp}` — new `juce::ListBox` + `juce::ListBoxModel` menu delegating painting to `StyleTerminal::drawPopupMenuItem()`, centering vertically to row count and horizontally to `menuWidth` metric, handling `↑`/`↓`/`j`/`k` navigation skipping separators.
- `Source/BannerView.{h,cpp}` — new `jam::BrailleComponent` wrapper rendering `getLogo()` with `bannerPadding` metric inner inset.
- `Source/TITView.{h,cpp}` — registers `Label`, `Spinner`, `Separator`, `MenuView`, `BannerView`; builds `panel` (`PanelLayout.html`) and `editor` (`ViewLayout.html`); owns `File::Watcher`; routes `keyPressed` to `#menu` and `/` / `Escape` mode transitions.
- `Source/TITModel.cpp:250-268` — fixed `mergeStyleTree()` to overlay `theme.md` properties onto `getDefaultStyleTree()` via per-property `setProperty()` rather than `copyPropertiesFrom()`, keeping `style.css` defaults intact for new or omitted keys.
- `Source/TITProcessor.{h,cpp}` — removed all `ColourId` logic; added `setFooter()`, `setModeFromOperation()`, and `setMenu()` reading `Source/menu.md` for all 11 menu modes.
- `Source/style.css:16,79,163-165` — added `--PopupMenu--shortcutTextColourId: var(--preciousPersimmon)` (core `gfx` palette) and `.metrics` entries `menuWidth: 42` and `bannerPadding: 6`.
- `Source/menu.md:23-31` — added emojis for `view changes` (`🔍`), `incoming outgoing` (`🔀`), `pull rebase` (`📥`), and `unpin` (`📌`).
- `Source/parameters.md`, `cast/identifiers.md`, `cast/files.md`, `project-info.md` — added `footer` parameter, `Id::banner`, `Id::menuWidth`, `Id::bannerPadding`, `files::panelLayout`, `files::viewLayout`; removed `Id::leftColour`/`Id::rightColour`.
- `tests/switch-state.sh:6`, `.gitignore:37` — pointed test harness remote to `tests/remote/` covering all 34 git matrix states.

### Alignment Check
- [x] BLESSED principles followed
- [x] NAMES.md adhered
- [x] MANIFESTO.md principles applied

### Problems Solved
- Blank render after `PanelLayout.html` migration: fixed `ViewManager::getContentExtent()` for `flex-grow: 0` nested containers and removed the `state.getChildWithName().isValid()` guard in `ViewPanel::attachPanelComponents()`.
- Inline CSS `color:var(--lagoon)` on footer in `PanelLayout.html` shadowed `TITStyle` on `theme.md` reload: removed inline colour so `TITStyle::drawLabel()` resolves `footerViewTextColourId` hierarchically.
- Stale `~/.config/tit/themes/gfx/theme.md` caused magenta shortcut sentinel and `jam_StyleManager.h:151` assertion on `Id::menuWidth` because `ValueTree::copyPropertiesFrom()` wiped keys missing from disk: replaced with an explicit property overlay loop in `mergeStyleTree()`.
- Inverted 35/65 menu/banner split caused by asymmetric `min-width: 30em` vs `flex-basis: 0`: balanced `#menu` (`flex-basis:24em;flex-grow:1`) and `#banner` (`flex-grow:1;min-width:24em`) with `menuWidth` and `bannerPadding` metrics.

### State for Continuation
- `cast cast/spell.md` (`jam`) and `cast cast/spell.md --debug` (`tit`) pass with exit code 0, zero warnings, installed to `~/.local/bin/tit`.
- Stage 1 (Header + Footer) and Stage 2 (`ViewLayout.html` + `MenuView` + `BannerView` visual layout and navigation) verified by ARCHITECT.
- Next stage: wire menu item execution (`Return`/`Space` and direct shortcut keys) and sub-views (`ConsoleView`, `InputView`, `HistoryView`, `ConflictView`, `BranchView`, `TextView`) into `TITView` / `TITProcessor`.
- Verify `jam_plugin_bootstrap` / KANJUT build remains untouched when modifying `jam_gui` or `jam_style`.

### Debts Paid
- None (no `DEBT.md` at project root)

### Debts Deferred
- None

---

## Sprint 23: TIT Part 6 — Insert Mode and the Edit Operators of `jam::TextEditor` ✅

**Date:** 2026-11-16
**Duration:** not recorded

### Agents Participated
- COUNSELOR: Claude Opus — Read the tracker, Part 6, today's editor, and the owner APIs: `Document` link API, `Document::Index`, `TextBlock::setRows`, `jam::Function::Map` (`pointerCapacity`), `juce::UndoManager`, `juce::TextInputTarget`, `ComponentPeer::refreshTextInputTarget`, and JUCE `TextEditor`. Corrected the plan from the reads. Wrote each brief, validated each return, and filtered the audit. Resolved the last three audit items from MANIFESTO, CODING, and NAMES after ARCHITECT's direction. Validated the doxygen blocks.
- Pathfinder: Haiku — Dumped the old bodies at JAM `3585cb66d` and EVE `ViewLayout.md` at `df24a978d`. Read the cast generation rules. Did the doxygen pass of `jam_TextEditor.h` and `jam_TextEditorStatusBar.h`, and two JAM XML regenerations.
- Engineer: Sonnet — Plan Step 1 (cast tables and generation), Steps 2 and 3 (primitives, undo actions, edit actions), Steps 4 to 6 (insert input, caret, status bar, `juce::TextInputTarget`, public `setLiveBlock`), and the audit corrections.
- Auditor: Opus — One sweep, 27 findings. Fixed: 1, 2, 4 (mode part), 5, 8, 9, 11, 19, 20; 23 in the doxygen pass; 3 by an entry assert. Rejected with reads: 4 (destructor part), 6, 7, 10, 12, 13, 14, 15, 16, 17, 18, 21, 22, 24, 25, 26, 27.

### Files Modified (16 total)
**JAM (`~/Documents/Poems/dev/jam/`):**
- `cast/gui.md` — `## EditorMode` row `insert 6`, so the keys 0 to 4 that EVE cites stay. 16 `@id` rows for the edit commands.
- `cast/terminal.md` — `## TextEditorCommandId` rows `0x4800022`–`0x4800031`. One row for each in `textEditorKeys mac`, `textEditorKeys windows`, `textEditorModes`, and `textEditorLayers`. A normal or visual edit command has no default key: EVE's history stays read-only, and the owner's sheet binds the edit keys. The insert keys are `escape`, `return`, and `backspace`.
- `cast/style.md` — `textEditorStatusBarInsertColourId 0x470000b`.
- `cast/spell.md:138-140` — the three `textEditor…` lookup tables are size 49 (33 + 16). This was a plan gap: the size equals the row count.
- `generated/jam_Gui.h`, `generated/jam_Gui.cpp`, `generated/jam_Style.h` — regenerated with `cast cast/spell.md`. The JAM spell has no `## toolchain`, so the run built nothing.
- `jam_gui/widgets/jam_TextEditor.h`:
  - The `public juce::TextInputTarget` base and its 11 overrides.
  - `struct InsertLine` and `struct RemoveLine`.
  - `setLine`, `addLine`, `removeLine`, `addText`.
  - The private helpers `getCharIndex` and `getCellForCharIndex`.
  - `juce::UndoManager undoManager`, after `live`, so the actions destroy before the document they reference.
  - `setLiveBlock (std::unique_ptr<Document>)` is public (ruling 32).
  - Doxygen for all of these. The class, `setCursor`, `getKeyInputs`, `getCarets`, `getActions`, the swap `setLiveBlock`, and `valueTreePropertyChanged` blocks are corrected.
- `jam_gui/widgets/jam_TextEditor.cpp`:
  - The old helpers and the edit actions in `getActions()`, in today's form: `Id::…` keys, `getMode`/`setMode`, `getVisualMode`, `getCells`, `numRepeats`. The table `erasures` is a typed `Function::Map`.
  - `shapes` regains `deleteAction` and `change` as line rows. Without them, `dd` and `cc` cancel.
  - The insert key input: `invokeKey` first, then a text character of at least space.
  - The insert caret is a bar. `caretThickness` and `getBar` moved to the outer lambda.
  - `setCursor` lets the column reach the cell count in insert mode.
  - The `TextInputTarget` bodies use the row offset and the content limit of the mouse path. `insertTextAtCaret` reads the text with `Strings::getView`.
  - `isTextInputActive` tests the mode only. `setHighlightedRegion` asserts an empty range.
  - The mode reaction calls `peer->refreshTextInputTarget()`.
  - Both `setLiveBlock` overloads clear the undo history.
  - The constant `newlineLength`.
- `jam_gui/widgets/jam_TextEditorStatusBar.h:34`, `.cpp:24` — `insertColourId` and its `modeColours` row. The label `INSERT` comes from the mode name.
- `jam_terminal/processor/jam_TerminalProcessor.h:50-56` — `reset` documents `@param events` and the final `applyEvents()` call. This was the last doxygen warning of the JAM run.
- `docs/html`, `docs/xml` — regenerated: exit 0, zero warnings.

**TIT:**
- `PLAN-tit-6-text-editor-insert.md` — the read corrections, the audit corrections, the contract resolutions, and Step 7 (build) deleted.
- `PLAN-tit-10-views.md:1305` — removed `editor.setReadOnly (false);` in `InputView::setDocument`. This follows the Part 6 owner contract.
- `PLAN-tit-0-tracker.md` — Status row 6.

### Alignment Check
- [x] BLESSED principles followed:
  - B: the editor owns the `UndoManager`, and the manager owns each action. The history clears whenever `live` is replaced.
  - S: the mode is the one truth of "the editor takes text". `newlineLength` is named once.
  - E: an empty-range assert at `setHighlightedRegion`, and no copy of a pasted text in transit.
  - Materialisation: each line action replaces the full layout with `setBlocks()`.
- [x] NAMES.md adhered — every restored name is the old name. Conformed names: `numRepeats`, `Id::…`. New names come from families: `insertColourId` (`openColourId`), `getCharIndex` and `getCellForCharIndex` (JUCE `getCharIndexForPoint`), `newlineLength` (`escapeKeyLength`), `refreshTextInputTarget` (JUCE `ComponentPeer`).
- [x] MANIFESTO.md principles applied — no comment before the audit. The doxygen pass came after it.

### Problems Solved
- The plan grew the command tables to 49 rows. The `LookupTable` sizes in `cast/spell.md:138-140` stayed 33. Corrected.
- The restore missed the old `shapes` rows `deleteAction` and `change` (old `.cpp:829-830`). Without them, `applyOperand` cancels `dd` and `cc`.
- Every undo action holds a `Document::Element&` of `live.document`, and `setLiveBlock` destroyed that document. Both overloads now clear the history (MANIFESTO B).
- The text input positions left out the row offset that `Content::paint` adds. A point above the content reached `history.at` on an empty map. Both now use the form of `applyMouse`.
- The peer target did not follow a mode change. Now the mode reaction refreshes it (JUCE `juce_TextEditor.cpp:329-330`).
- COUNSELOR failure: COUNSELOR asked ARCHITECT three questions that CONTRACT answers. ARCHITECT: *"design by contract. understand the contract comprehensively. design by contract"*. After a re-read of the contract:
  - `isTextInputActive` tests the mode only (MANIFESTO S, D). The owner no longer calls `setReadOnly (false)`, because in JAM that flag selects the terminal view (no wrap, winsize writes).
  - The full relayout on each line edit stays: "the owner replaces the full concrete object" (Materialisation).
  - Insert mode has no selection (YAGNI). The dropped range length is now an assert (E).
- ARCHITECT pasted the remaining doxygen warning (`jam_TerminalProcessor.h:40`, `events` not documented). Fixed. The regeneration has zero warnings.

### State for Continuation
- Nothing is compiled. On the first build that compiles `jam_gui`, check these places:
  - The captures of the `getActions()` lambdas against `Function::pointerCapacity` of 8 bytes. `paste` captures `put` and `eraseSelection` (`jam_TextEditor.cpp:607`).
  - `static const auto erasures (…)` inside `eraseSelection` (`:496-553`).
  - The pointer to member `bool (juce::UndoManager::*step)()` (`:419`).
  - The `TextInputTarget` overrides against JUCE `juce_TextInputTarget.h:61-107`.
- Plan Steps 8 and 9 are hand checks after a build:
  - The edit keys need an owner sheet; TIT's sheet is Part 10.
  - In EVE, `i a I A o O` must return to TERMINAL, and `d c x p P u ctrl+r` must change no line.
- `insertColourId` has no default colour in JAM. A consumer stylesheet must define `--TextEditorStatusBar--insertColourId` before insert mode shows (TIT Part 10).
- The JAM tree held other uncommitted changes that this sprint did not make: `cast/core.md`, `generated/jam_Core.*`, `jam_core/jam_core.*`, `user-modules-info.md`, `jam_core/json/jam_StdioServer.*`.
- The JAM LSP gave declaration-only results this session (Pathfinder's `findReferences` calls). Absence claims on JAM symbols need ARCHITECT to load the JAM project in nvim.
- The scratchpad Doxyfile for the JAM docs (`…/scratchpad/Doxyfile.jam`) is session-local. `<leader>bd` in nvim is the regeneration command.

### Debts Paid
- None (no DEBT.md at project root)

### Debts Deferred
- None

---

## Sprint 22: TIT Part 5 — `TerminalWindow` and `TerminalComponentPeer` ✅

**Date:** 2026-11-16
**Duration:** not recorded

### Agents Participated
- COUNSELOR: Claude Opus — Read the tracker, the Sprint 21 state, and Part 5. Read the owner APIs: JUCE `ComponentPeer` (the 26 pure virtuals, `OptionalBorderSize`, the protected `component`), `Component::addToDesktop`, `setBounds`, `takeKeyboardFocus`, the peer re-creation paths, `TimedCallback`; JAM `TerminalBuffer` (`prepare`, `process`, `read`, the ring size), `TerminalEncoder`, `Colours`, `StyleManager`, `Registry`, `Function::Map`. Corrected the plan from the reads, wrote each brief, validated each return, filtered the audit, and validated each doxygen block against the code.
- Pathfinder: Haiku — Verbatim reads of JAM, JUCE, and EVE. The doxygen pass of the three headers, two correction rounds, and the JAM XML regeneration (exit 0, zero warnings).
- Engineer: Sonnet — Plan Steps 1 to 5, the audit corrections, and `Registry::getTerminalInput`.
- Auditor: Opus — One sweep, 16 findings. Fixed: 1, 2, 8, 9, 10, 12, 13, 14, 16, and 15 for `frame`. Rejected: 3, 4, 5, 6, 7, 11, and 15 for `terminalInput` and `history`.

### Files Modified (11 total)
**JAM (`~/Documents/Poems/dev/jam/`):**
- `jam_gui/windows/jam_TerminalComponentPeer.h`, `.cpp` — new. A `juce::ComponentPeer` that is not an OS window: one unit is one cell. The constructor writes alternate screen on, cursor hidden, bracketed paste on, and starts `vBlankManager` at `CpuGraphicsEngine::getRefreshRateHz()`; the destructor writes the reverse (`.cpp:4-23`). `onVBlank` calls the vblank listeners, then `performAnyPendingRepaintsNow`: the whole component through `handlePaint` into a `TerminalGraphicsContext`, then sync on, erase screen, every row, sync off, then the scoped `read()` that frees the ring (`.cpp:129-172`). `getBounds` reads `component` (`.cpp:44-47`). `isFocused` is true and `grabFocus` is empty (`.cpp:115-122`). One `write (output)` path (`.cpp:174-177`). `shouldUseInlineImages` names the buffer switch (`.h:189-192`). Doxygen in the header.
- `jam_gui/windows/jam_TerminalWindow.h`, `.cpp` — new. A `juce::Component` that owns its content. `createNewPeer` returns a `TerminalComponentPeer` with `make_unique` and `release` (`.cpp:23-28`). `bindToEvents` stores the callable (`.cpp:13-16`). Doxygen in the header.
- `jam_gui/registry/jam_Registry.h:281-284`, `.cpp:92-98` — `static getTerminalInput (callbacks)`: the one body of the `Id::write` callable (audit finding 2, MANIFESTO S "Logic duplicated across two files").
- `jam_gui/widgets/jam_TextEditor.cpp:102-105` — `bindToEvents` calls `Registry::getTerminalInput`.
- `jam_gui/jam_gui.h:125-126`, `jam_gui/jam_gui.cpp:22-23` — the two headers and the two sources, after `jam_Window`.
- `docs/xml/` — regenerated (XML only).

**TIT:**
- `PLAN-tit-5-terminal-window.md` — the read corrections, the audit corrections, finding 2 in Step 4 item 4, the owner contract line on `Colours`; Step 6 (build) deleted.
- `PLAN-tit-0-tracker.md` — Status row 5; the JAM change list names `jam::Registry` and `TextEditor::bindToEvents`.

### Alignment Check
- [x] BLESSED principles followed — S: `getBounds` reads the component, and the peer holds no size; one `write` path; one `getTerminalInput` body. B: JUCE owns the peer (`removeFromDesktop` deletes it), and `vBlankManager` is the last member. E: modes from `map::DEC` and `map::CSI`, the rate from `CpuGraphicsEngine`, `shouldUseInlineImages` named.
- [x] NAMES.md adhered — every new name has a family in the plan: the JUCE override names, `newComponent` and `newStyleFlags` (CODING.md, a distinct constructor parameter name), `write` (`TerminalDisplay::write`, `Id::write`), `privateModes` (`writePrivateMode`), `getTerminalInput` (the `static get…` family of `Registry`, NAMES Rule 7).
- [x] MANIFESTO.md principles applied — no comment before the audit; the doxygen pass after it.

### Problems Solved
- The plan's `grabFocus(): handleFocusGain();` recursed with no end: `takeKeyboardFocus` calls `peer->grabFocus()` before it records the focus (`juce_Component.cpp:2951-2968`), and `handleFocusGain` calls `grabKeyboardFocus()` (`juce_ComponentPeer.cpp:372-375`). `grabFocus` is empty; `isFocused` is true.
- `getBounds() const` cannot call `getComponent()`: no `const` overload (`juce_ComponentPeer.h:151`). It reads the protected `component` (`:683`).
- The base names the `toFront` parameter `takeKeyboardFocus` (`:361`). The constructor parameters had the names of the base members `component` and `styleFlags` (`:683-684`).
- `ling/Source/Help.cpp` no longer exists; the frame citations point to `jam_tui/page/jam_TerminalPage.cpp:21-38`.
- Step 6 (build) is deleted. ARCHITECT, Sprint 21: *"dont fucking give me build any project bullshit, remove from plan"*.
- The audit rejections, each with its read: 3, the member is a `std::function` and owner contract step 7 bounds the reference; 4, MANIFESTO "Creation can use multiple passes"; 5, `StyleManager` owns `Colours` (`jam_StyleManager.h:334`), so an assert in the peer is MANIFESTO D defensive code; 6, JUCE builds a new peer from the window's callable on a style change (`juce_Component.cpp:641-665,805-809,1022-1026`); 7, the JUCE peer form (`juce_Windowing_linux.cpp:490-501`); 11, no caller sets a scale or a transform; 15, NAMES Rule 5.
- Doxygen: six blocks stated what the code does not do (paint on each vblank, paint the pending regions, the parent of `screenPosition`, the contract of `textInputRequired`). Each was rejected with the contradicting file:line and rewritten.

### State for Continuation
- Nothing is compiled. On the first build that compiles `jam_gui`, check: the `noexcept` overrides of the `ComponentPeer` pure virtuals (`jam_TerminalComponentPeer.h`); `OptionalBorderSize { juce::BorderSize<int> {} }` (`.cpp:93`); `std::make_unique<TerminalComponentPeer> (…).release()` (`jam_TerminalWindow.cpp:27`).
- No consumer constructs a `TerminalWindow`. Part 7 does, in the order of the owner contract (`PLAN-tit-5-terminal-window.md`, "The contract with the owner").
- The tracker list "Facts that execution measures first" holds the first run of `addToDesktop` with this peer. Part 7 Step 8 measures it.
- The JAM LSP gave namespace-only results this session (the `.clangd` points at the project nvim loaded last). The references of `getTerminalInput` are confirmed by Read: `jam_TextEditor.cpp:104`, `jam_TerminalWindow.cpp:15`.
- The Sprint 21 doxygen debt is open and outside this sprint: `TerminalKeyboard` new members, the `getModifierCode` block (`jam_TerminalKeyboard.h:420-441`).

### Debts Paid
- None (no DEBT.md at project root)

### Debts Deferred
- None

---

## Sprint 21: TIT Part 4 — Input Bytes to `juce::KeyPress` ✅

**Date:** 2026-11-16
**Duration:** not recorded

### Agents Participated
- COUNSELOR: Claude Opus — Read the tracker, the Sprint 20 state, and Part 4. Read the owner APIs: `jam::Map::getKey`, `AnsiDocument::getToken` / `getCsiParameters` / `getParameterValue`, `Document::Cursor` and `Token`, `Chars`, `map::ansi`, `jam::HashMap::insert`, JUCE `CharPointer_UTF8::getDerefAndIncrement`. Corrected the plan text, wrote each Engineer brief, validated each return, filtered the Auditor findings.
- Pathfinder: Haiku — Verbatim reads of the sprint log, the tracker, and the Part 3 and Part 4 plans. `git status`, `git log`, `git diff` of tit and jam.
- Engineer: Sonnet — Plan Steps 1 and 2, the brace-init correction, the audit corrections, the undo of two relocations.
- Auditor: Opus — One sweep, 17 findings. Fixed: 1, 2, 3, 5, 6, 8, 9, 10, 12, 13 (the lengths 1, 2, 3), 14, 15, 16; 4 in the plan text. Rejected: 7, 11, 17, and the bare `0` of 13.

### Files Modified (4 total)
**JAM (`~/Documents/Poems/dev/jam/`):**
- `jam_terminal/keyboard/jam_TerminalKeyboard.h` — public template `applyKeyPresses (bytes, hasMoreInput, keyCallback, pasteCallback)` (`:119-139`), returns the bytes used; the caller keeps the cut key (MANIFESTO permitted copy 3). `modifierBits`, one table of xterm bit and JUCE flag, the meta row on macOS only (`:321-329`). `backTabFinal` at class scope (`:343`). `escapeKeyLength`, `altKeyLength`, `ss3KeyLength` (`:345-349`). `functionFinalChars`, `functionCodes` (`:415-417`). `editingFinalChars` is `jam::HashMap<int, char>` (`:588`). `getTildeKey` (`:607`). Private template `applyKeyPress` with the `map::ansi` text test (`:609-621`). Decoder declarations (`:623-637`). `finalCharKeyCodes` (`:639`).
- `jam_terminal/keyboard/jam_TerminalKeyboard.cpp` — `functionFinalChars`, `functionCodes` (`:227-245`). `getModifierCode` reads `modifierBits` (`:247-256`). `getFunctionKey` and `getEditingKey` give `getCursorKey` for a final byte and `getTildeKey` for a code (`:334-351`, `:370-387`). `finalCharKeyCodes`: the inverses of `cursorKeys`, `editingFinalChars`, `functionFinalChars` in one map (`:359-368`). `getTildeKey` (`:389-404`). `getKeyLength` (`:406-414`), `getEscapeKeyLength` (`:416-453`), `getKeyPress`, `getTextKeyPress`, `getControlKeyPress`, `getModifierKeys`, `getEscapeKeyPress`, `getCsiKeyPress` (`:455-565`), with the function-local `tildeKeyCodes` (`:532-539`). The local `backTabFinal` of `getSimpleKey` is deleted.

**TIT:**
- `PLAN-tit-4-key-input.md` — the corrections of this sprint and the audit, the rejected findings with their reads, the round trip exclusions, Step 3 (build) deleted.
- `PLAN-tit-0-tracker.md` — Status row 4.

### Alignment Check
- [x] BLESSED principles followed — S: each inverse map comes from the encoder's own tables (`jam::Map::getKey`); `modifierBits` holds each modifier pair once; `getTildeKey` holds the `~` form once. E: the decoder works on views of the caller's bytes; `map::ansi` is the one byte class. L: no split made to meet a count (MANIFESTO L:58, 61-65).
- [x] NAMES.md adhered — every new name has a family in the plan's "New names" lines (`apply…`, `get…KeyPress`, `get…KeyLength`, `get…Key`, `…KeyCodes`, `…Bits`).
- [x] MANIFESTO.md principles applied — no comment and no doxygen before the doxygen pass.

### Problems Solved
- ARCHITECT asked if the doxygen was stale. COUNSELOR had repeated the Sprint 20 claim without a read. The read showed each named block current; only `setWrapped`, `isWrapped`, `wrappedRows` (`jam_TerminalBuffer.h:371,373,486`) have none.
- The plan's `csiKeyConstruction` had no final byte, and its rows repeated the encoder's final bytes as literals. Replaced by `finalCharKeyCodes` and `tildeKeyCodes`, built from the encoder tables.
- ESC ESC waited for more input: `getToken` at a second ESC gives an escape token (`jam_AnsiDocument.cpp:97-105`). The byte after ESC is now one character.
- Seven inverse maps used braces with a container initializer. Parentheses (CODING.md CRITICAL RULES).
- Audit finding 1: `CharPointer_UTF8::operator++` reads each announced continuation byte (`JUCE/modules/juce_core/text/juce_CharPointer_UTF8.h:577-582`). COUNSELOR's plan correction had assumed it reads the lead byte only, a training prior. The length of the character after ESC now comes from a text token of `getToken`, whose last character is complete.
- Audit findings 2 and 3: Alt+`[` gave no key, and `ESC O` with a non-final third byte lost two keys. Both follow the `hasMoreInput` rule of `ESC O` now.
- COUNSELOR failure: MANIFESTO L counts were used as limits. `tildeKeyCodes` went to class scope and `getAltKeyLength` was carved out only to meet them. ARCHITECT: *"WHAT FUCKING LIMIT? DONT GIVE ME BULLSHIT"* and *"why the fuck you never understand the contract? and keep hacking to satisfy bullshit?"*. Both are undone; every plan reason that cited a count is deleted.
- COUNSELOR failure: the build steps of the plans (`ling`, `cast`, `scout`) were handed to ARCHITECT. ARCHITECT: *"dont fucking give me build any project bullshit, remove from plan"*. Part 4 Step 3 is deleted. COUNSELOR also deleted the CAROL.md Build line, which the instruction did not name; it is restored (`PLAN-tit-4-key-input.md:24`).

### State for Continuation
- Nothing is compiled. On the first build that compiles `jam_terminal`, check: `static constexpr std::array modifierBits` with `std::pair` deduction and `#if JUCE_MAC` in the initializer (`jam_TerminalKeyboard.h:321-329`); the lambda initializer of `finalCharKeyCodes` (`.cpp:359-368`); the `jam::Document::Cursor` aggregate (`.cpp:411`).
- `applyKeyPresses` has no caller. Part 7 calls it (`PLAN-tit-4-key-input.md:14`).
- The doxygen pass is due: the new members have no doxygen, and the `getModifierCode` block (`jam_TerminalKeyboard.h:420-441`) still describes `isCommandDown()` while the body reads `modifierBits`.
- Tracker row 3 still reads "Step 9 (build and help comparison) is not run" (`PLAN-tit-0-tracker.md:21`). ARCHITECT, this session: *"no issue with help"*.
- The jam tree holds 14 modified files that this sprint did not change (`git -C ~/Documents/Poems/dev/jam status --short`): `cast/core.md`, `generated/jam_Core.h`, `jam_core/document/jam_Document.*`, `jam_core/jam_core.h`, `jam_core/utilities/jam_Hash.h`, `jam_core/utils/jam_HashMap.h`, six `jam_syntax_tree/document/` files, `user-modules-info.md`.

### Debts Paid
- None (no DEBT.md at project root)

### Debts Deferred
- None

---
<!-- Actual sprint entries go here, written by PRIMARY agents -->

---

**End of SPRINT-LOG.md Template**

Copy this template to your project root as `SPRINT-LOG.md` and customize:
- Project name
- Repository URL/path
- Starting date
- Add project-specific rules to CRITICAL RULES section

Rock 'n Roll!  
**JRENG!**
