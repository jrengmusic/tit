# PLAN: TIT Runtime Regression Fixes (JAM Event Loop, Flat Header Binding, Spinner Attachment, Banner Flicker)

**RFC:** none — objective from ARCHITECT prompt
**Date:** 2026-12-14
**BLESSED Compliance:** verified (pre-plan Goldfish `@Auditor` findings resolved)

## Overview
Restore live repository state detection, header and menu rendering, spinner visibility binding, and flicker-free banner rendering after the Sprint 37 `jam::Properties` / `START_JAM_APPLICATION` migration. Migrate the remaining `juce::AsyncUpdater`, `juce::MultiTimer`, and `juce::ThreadPool` bases to `jam::AsyncUpdater`, `jam::Timer`, and `jam::ThreadPool`, align `TITProcessor` header updates with `jam::ViewPanel`'s flat attachment contract, initialize `Spinner`'s `Id::value` property via `Component::properties`, and gate `MenuView::spinner` to menus containing a disabled History row.

## Framework Inventory

### 1. API

| Need | Module | API | Source | Step |
|---|---|---|---|---|
| Message-thread coalescing async update | `jam_events` | `jam::AsyncUpdater` (`triggerAsyncUpdate`, `cancelPendingUpdate`, `handleAsyncUpdate`) | `jam/jam_events/messages/jam_AsyncUpdater.h:25-39` | Step 1, Step 2 |
| Message-thread periodic and one-shot timers | `jam_events` | `jam::Timer` (`startTimer`, `stopTimer`, `timerCallback`) | `jam/jam_events/timers/jam_Timer.h:24-56` | Step 1 |
| Fixed-size non-allocating callback storage | `jam_core` | `jam::FixedSizeFunction<jam::Function::pointerCapacity, void ()>` | `jam/jam_events/timers/jam_Timer.h:51` | Step 1 |
| Background worker thread pool | `jam_core` | `jam::ThreadPool` (`ThreadPool (int numThreads)`, `addJob (std::function<void ()>)`, `removeAllJobs (bool, int)`) | `jam/jam_core/concurrency/jam_ThreadPool.h:76-120` | Step 2 |
| Flat panel component attachment to root `Properties` | `jam_gui` | `jam::ViewPanel::attachPanelComponents` (`Properties::getOrCreateChildWithName (properties, parentID, nullptr)`) | `jam/jam_gui/view/jam_ViewPanel.cpp:32-63` | Step 1, Step 3 |
| Component default value property backing | `jam_gui` | `jam::Component::setProperty (Id::value, ...)` and `jam::Component::getProperties().getValue (Id::value)` | `jam/jam_gui/components/jam_Component.cpp:181-208` | Step 3 |
| Synchronous listener notification on `Value::referTo` | `jam_data_structures` | `jam::Value::referTo` (`object->callListeners()` when `hadListeners`) | `jam/jam_data_structures/values/jam_Value.cpp:150-156` | Step 3 |

### 2. Pattern usage

| Pattern | Exemplar | Use sites | Step |
|---|---|---|---|
| Terminal app processor inherits `jam::AsyncUpdater` and owns `jam::ThreadPool` | `cast/Source/CastAppProcessor.h:18-22, 114` | `cast/Source/CastAppProcessor.cpp:54, 159, 417` | Step 1, Step 2 |
| Private nested `final` `jam::Timer` helper inside owning class | `jam/jam_gui/layout/jam_Viewport.h:23` | `jam/jam_gui/commands/jam_CommandManager.h:17` | Step 1 |
| Widget binds `Id::value` via `getProperties().getValue (Id::value)` in ctor/dtor (no virtual dispatch) | `jam/jam_gui/widgets/jam_Label.cpp:13-24` | `jam/jam_gui/view/jam_ViewPanel.cpp:34-40` | Step 3 |
| `MenuView` child/property listener refreshes `ListBox` and spinner | `tit/Source/MenuView.cpp:135-167` | `tit/Source/MenuView.cpp:19-21, 144-167` | Step 4 |

### 3. Names

| Family | Members | Intent | Step |
|---|---|---|---|
| Zero-arg `set*` target-write verb family (NAMES.md Rule 1) | `TITProcessor::setHeader()` (`Source/TITProcessor.cpp:1201`), `TITProcessor::setFooter()` (`Source/TITProcessor.cpp:1244`), `TITProcessor::setMenu()` (`Source/TITProcessor.cpp:1395`), `MenuView::setSpinner()` (new) | Writes computed state onto target (`model->getProperties()` or `spinner`); never takes a callable | Step 1, Step 4 |
| Timer members on `TITProcessor` | `confirmTimer`, `autoUpdateTimer` (replacing `confirmTimerId`, `autoUpdateTimerId`) | Names the domain role of each timer without type suffix or magic integer ID | Step 1 |
| Header row Identifiers | `Id::directory`, `Id::remote`, `Id::workingTree`, `Id::workingTreeDescription`, `Id::timeline`, `Id::timelineDescription` | Matches `<div id="...">` in `Source/layout/PanelLayout.html:6-30` via `jam::Identifier::toType` | Step 1 |

### 4. Synthesis

| Rule | Established form | Exemplar |
|---|---|---|
| "Use the framework API fully" | Inherit `jam::AsyncUpdater`, `jam::Timer`, and own `jam::ThreadPool` under `START_JAM_APPLICATION` | `cast/Source/CastAppProcessor.h:18-22, 114` |
| "3 branches max" (MANIFESTO L) | Match the 6 header row types with `static const std::array<jam::Identifier, 6>` + `std::find` (no heap map, no dummy `bool` payload) | `tit/Source/TITProcessor.cpp:1270-1276` |
| "One object, one translation unit" | Declare private nested `CallbackTimer` in `TITProcessor.h` (matching `jam_Viewport.h:23`) and define its constructor and `timerCallback()` in `TITProcessor.cpp` | `jam/jam_gui/layout/jam_Viewport.h:23`, `tit/Source/TITProcessor.h` |
| "No fake-carrier structs" | `CallbackTimer` inherits `jam::Timer` and provides scheduled-timer execution capability, not value-data transport | `jam/jam_events/timers/jam_Timer.h:24` |
| "Bound — deterministic teardown" | `TITProcessor::releaseResources()` stops `confirmTimer` and `autoUpdateTimer` and calls `cancelPendingUpdate()` (`~TITProcessor()` delegates to `releaseResources()`); `~TITGitProcessor()` drains `fetchPool` and `pool` before `cancelPendingUpdate()` | `tit/Source/TITProcessor.cpp:185-211`, `tit/Source/TITGitProcessor.cpp:42-47` |
| "No bail-out guards — positive nesting" | Guard header row writes (`setHeaderRow` uses `getChildWithName` and never creates children) and menu checks with positive `if (...)` blocks | `tit/Source/TITProcessor.cpp:170-177`, `tit/Source/MenuView.cpp:62-77` |

### 5. Absence

| Need | Query | Result |
|---|---|---|
| Multi-ID timer base class (`jam::MultiTimer`) | `saw_read find MultiTimer jam_events` in `/Users/jreng/Documents/Poems/dev/jam` | 0 matches — `jam_events` provides single-callback `jam::Timer` only; two `CallbackTimer` members on `TITProcessor` satisfy the two independent intervals without magic IDs |

## Validation Gate
Each step is validated by CONDUCTOR before proceeding to the next — against
MANIFESTO.md (BLESSED), NAMES.md, ~/.carol/CODING.md, and the locked PLAN decisions
(no deviation, no scope drift). @Auditor runs ONCE — never per step — after ARCHITECT's
runtime report (or after the final code step and one verification build, under explicit `no gate`).

## Steps

### Step 1: Migrate `TITProcessor` to `jam::AsyncUpdater`, `jam::Timer`, and flat `ViewPanel` header rows
**Scope:** `Source/TITProcessor.h`, `Source/TITProcessor.cpp`
**Action:**
1. Replace `private juce::MultiTimer` and `private juce::AsyncUpdater` on `TITProcessor` with `private jam::AsyncUpdater`.
2. Add a private nested `class CallbackTimer final : public jam::Timer` declaration in `TITProcessor.h` holding `jam::FixedSizeFunction<jam::Function::pointerCapacity, void ()> onTick;` (non-copyable), and define its constructor and `timerCallback()` in `TITProcessor.cpp`.
3. Replace `confirmTimerId`, `autoUpdateTimerId`, and `timerCallback (int)` with `CallbackTimer confirmTimer { [this] { resetConfirmations(); } };` and `CallbackTimer autoUpdateTimer { [this] { pollRemoteUpdate(); } };`. Migrate all timer call sites in `TITProcessor.cpp`:
   - `prepare()` (`:200`): `autoUpdateTimer.startTimer (pollIntervalMs);`
   - `releaseResources()` (`:206-207`): `confirmTimer.stopTimer(); autoUpdateTimer.stopTimer();` (before `cancelPendingUpdate()`, called by `~TITProcessor()`)
   - `resetConfirmations()` (`:658`): `confirmTimer.stopTimer();` (guarantees one-shot behavior on fire)
   - confirm/toast triggers (`:652`, `:1504`, `:1950`): `confirmTimer.startTimer (confirmTimeoutMs);`
4. In `TITProcessor::setHeader()` (`:1201-1242`), write header rows directly onto `auto root { model->getProperties() };` via `setHeaderRow (root, ...)` instead of guarding on nonexistent `Id::header`. `setHeaderRow()` (`:170-177`) uses `getChildWithName` and never creates missing children, so no recursion can occur.
5. In `TITProcessor::childAdded (jam::Properties& parent, jam::Properties& child)` (`:1461-1468`), trigger `setHeader()` when `parent == model->getProperties()` and `child.getType()` matches any of the 6 `jam::Identifier::toType (Id::*)` header row types (`directory`, `remote`, `workingTree`, `workingTreeDescription`, `timeline`, `timelineDescription`) checked via `static const std::array<jam::Identifier, 6>` + `std::find`.
**Inventory:** API rows 1, 2, 3, 5; Pattern usage rows 1, 2; Names rows 1, 2, 3; Synthesis rows 1, 2, 3, 4, 5, 6; Absence row 1.
**Validation:** Verify zero `juce::AsyncUpdater` / `juce::MultiTimer` references remain in `TITProcessor.{h,cpp}`, all non-template bodies live in `TITProcessor.cpp`, all 6 timer call sites migrated, `resetConfirmations()` stops `confirmTimer`, positive nesting, no magic numbers, no comments added pre-audit, and header row types match `Source/layout/PanelLayout.html`.

### Step 2: Migrate `TITGitProcessor` to `jam::AsyncUpdater` and `jam::ThreadPool`
**Scope:** `Source/TITGitProcessor.h`
**Action:**
1. Replace `private juce::AsyncUpdater` on `TITGitProcessor` with `private jam::AsyncUpdater`.
2. Replace `juce::ThreadPool pool { juce::ThreadPool::Options{}.withNumberOfThreads (threadCount) };` and `juce::ThreadPool fetchPool { ... };` with `jam::ThreadPool pool { threadCount };` and `jam::ThreadPool fetchPool { threadCount };` (matching `cast/Source/CastAppProcessor.h:114`).
**Inventory:** API rows 1, 4; Pattern usage row 1; Synthesis rows 1, 5.
**Validation:** Verify `TITGitProcessor.cpp` `addJob` and `removeAllJobs (true, shutdownTimeoutMs)` match `jam::ThreadPool` signatures (`jam_ThreadPool.h:99-112`) and `~TITGitProcessor()` drains `fetchPool` and `pool` before calling `cancelPendingUpdate()` (`TITGitProcessor.cpp:42-47`).

### Step 3: Fix `Spinner` `ViewPanel` attachment and initial hidden visibility
**Scope:** `Source/Spinner.h`, `Source/Spinner.cpp`
**Action:**
1. Remove the redundant `jam::Value value;` member and `getValueObject()` override from `Spinner` (inheriting `jam::Component::getValueObject()` which returns `properties.getValue (Id::value)`).
2. In `Spinner::Spinner()`, initialize `setProperty (Id::value, jam::PropertyValue { false });`, call `getProperties().getValue (Id::value).addListener (this);` (no virtual dispatch in ctor, matching `jam_Label.cpp:17-18`), and call `setVisible (false);`.
3. In `Spinner::~Spinner()`, call `getProperties().getValue (Id::value).removeListener (this);` (matching `jam_Label.cpp:23`).
**Inventory:** API rows 5, 6, 7; Pattern usage row 3; Synthesis row 1.
**Validation:** Verify `Spinner::getValueObject()` returns a valid, non-void `jam::Value` (`false`), `ViewPanel::attachPanelComponents()` binds `data-parameter="isUpdating"` and triggers synchronous `valueChanged` via `Value::referTo()`, and `Spinner` starts hidden until `isUpdating` is true.

### Step 4: Gate `MenuView::spinner` to menus containing a disabled History item
**Scope:** `Source/MenuView.h`, `Source/MenuView.cpp`
**Action:**
1. Add private `void setSpinner();` to `MenuView` (defined in `MenuView.cpp`).
2. In `MenuView::setSpinner()`, read `isCacheReady` from `getProperties()` and check whether `Id::menu` contains an item with `Id::command == map::CommandId::history` and `not jam::PropertyConvert::toBool (item.getProperty (Id::isEnabled, true))`; call `spinner.start()` when `not isCacheReady and hasPendingHistory`, otherwise `spinner.stop()`.
3. Call `setSpinner()` from `MenuView::updateContent()` (which runs in constructor and on `Id::menu` `childAdded`/`childRemoved` — `TITProcessor::setMenu()` replaces the full `Id::menu` child) and from `MenuView::propertyChanged()` when `Id::isCacheReady` changes. Remove the unconditional `propertyChanged (props, Id::isCacheReady);` call in `MenuView::MenuView()`.
**Inventory:** Pattern usage row 4; Names row 1; Synthesis row 6.
**Validation:** Verify `MenuView::spinner` never runs in `notRepo` or any menu without a disabled History row, eliminating continuous 80 ms full-frame repaints and `BannerView` PNG re-encoding. Verify positive nesting, no shadow state, and concise `< 30`-line function body.

## BLESSED Alignment
- **Bound:** `CallbackTimer` members and `jam::ThreadPool` are owned directly by `TITProcessor` / `TITGitProcessor` with deterministic RAII teardown; `Spinner` attaches cleanly to `Id::isUpdating` through `Component::properties`.
- **Lean:** Removes `confirmTimerId`/`autoUpdateTimerId` dispatch branching, removes redundant `Spinner::value` member, uses stack `std::array<jam::Identifier, 6>` with zero heap allocation, and keeps every touched function well under 30 lines.
- **Explicit:** Replaces silent dead `juce::AsyncUpdater` / `juce::MultiTimer` bases with live `jam::` equivalents and explicit `CallbackTimer` members with one-shot stop inside `resetConfirmations()`.
- **Single Source of Truth:** `Component::properties` (`Id::value`) is the sole backing for `Spinner`; `model->getProperties()` is the sole backing for flat `ViewPanel` header rows.
- **Stateless:** `MenuView::setSpinner()` derives spinner activity directly from `getProperties()` (`Id::isCacheReady` + `Id::menu`) with zero shadow booleans.
- **Encapsulation:** Preserves unidirectional Model -> View / Processor flow; `ViewPanel` binds flat, `TITProcessor` writes flat, `Spinner` manages its own visibility without virtual calls in ctor/dtor.
- **Deterministic:** Fixing `jam::AsyncUpdater` and `jam::Timer` restores deterministic repository detection, header/menu/footer projection, FIFO record draining, and flicker-free banner rendering.

## Risks / Open Questions
None. All root causes and pre-plan Goldfish `@Auditor` findings are resolved against live `tit`, `cast`, and `jam` source.
