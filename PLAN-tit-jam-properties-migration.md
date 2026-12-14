# PLAN: TIT Regression Migration to Unified JAM Properties and Model

**RFC:** none — objective from ARCHITECT prompt
**Date:** 2026-12-14
**BLESSED Compliance:** verified

## Overview
This plan migrates `tit/Source/` from the retired `juce::ValueTree`, `jam::Model::state`, and `jam::Parameter<T>`/`ParameterText` APIs to the unified `jam::Properties`, `jam::Model`, `jam::Parameters`, `jam::Value`, and `jam::File` seams introduced in `jam` commit `3b6f4a39f`. All 35 affected source files across models, processors, styles, panes, modals, and views convert cleanly without changing runtime behavior.

## Framework Inventory

### 1. API

| Need | Module | API | Source | Step |
|---|---|---|---|---|
| Model state access and bulk replace | `jam_data_structures` | `Model::getProperties()`, `Model::setProperties()`, `Model::getParameters()` | `jam_data_structures/model/jam_Model.h:41-48` | 1–5 |
| Model parameter registration and lock-free read | `jam_data_structures` | `Model::addInt`, `addInt64`, `addBool`, `addText`, `Parameters::load<T>`, `Parameters::getText` | `jam_data_structures/model/jam_Model.h:50-65`, `jam_data_structures/parameter/jam_Parameters.h:103-120` | 1, 2 |
| Parameter change subscription | `jam_data_structures` | `jam::Parameters::Attachment` | `jam_data_structures/parameter/jam_Parameters.h:50-70` | 2 |
| Hierarchical property tree and listener | `jam_data_structures` | `jam::Properties`, `jam::Properties::Listener` (`propertyChanged`, `childAdded`, `childRemoved`, `childOrderChanged`) | `jam_data_structures/properties/jam_Properties.h:31-166` | 1–5 |
| Tree value merge and child merge | `jam_data_structures` | `Properties::setValuesFrom`, `Properties::addChildrenFrom` | `jam_data_structures/properties/jam_Properties.h:164-166` | 1 |
| Typed property value conversion | `jam_data_structures` | `jam::PropertyValue`, `jam::PropertyConvert::{toInt, toInt64, toBool, toString}` | `jam_data_structures/properties/jam_PropertyConvert.h:26-35` | 1–5 |
| Reactive single-property value binding | `jam_data_structures` | `jam::Value`, `jam::Value::Listener` | `jam_data_structures/values/jam_Value.h:24-29` | 3, 5 |
| Config and CSS document property trees | `jam_markdown`, `jam_web` | `ConfigDocument::getProperties`, `ConfigDocument::getOrCreateFileDocument (const jam::File&, ...)`, `CssDocument::getProperties` | `jam_markdown/document/jam_ConfigDocument.h:82,169`, `jam_web/css/jam_Css.h:227` | 1 |
| Component value and property access | `jam_gui` | `Component::getValueObject()`, `Component::getProperties()` | `jam_gui/components/jam_Component.h:109-110` | 3, 5 |
| Layout and widget `Properties` seams | `jam_gui`, `jam_tui` | `OwnedComponent`, `PaneComponent`, `MatrixComponent` (`createChild (const Properties&)`), `FileTreeComponent`, `SearchBar (jam::Value)`, `ViewPanel::create`, `ConsoleView`, `TerminalView`, `StyleSheet::setFlex` | `jam_gui/layout/jam_OwnedComponent.h:10-14`, `jam_PaneComponent.h:45-49`, `jam_MatrixComponent.h:33-37,202`, `jam_FileTreeComponent.h:27,90`, `jam_SearchBar.h:27`, `jam_ViewPanel.cpp:6`, `jam_StyleSheet.h:345`, `jam_tui/view/jam_ConsoleView.h:27`, `jam_TerminalView.h:9-51` | 1, 3–5 |

### 2. Pattern usage

| Pattern | Exemplar | Use sites | Step |
|---|---|---|---|
| `ConfigModel` inherits `jam::Properties` directly with `jam::File` | `end/Source/config/ConfigModel.h:55-58`, `end/Source/config/ConfigModel.cpp:3-6,95-106` | `ConfigModel.{h,cpp}` | 1 |
| Markdown parameter table to `Model::add*` | `jam/jam_markdown/document/jam_ModelLayout.cpp:8-63` | `TITModel.cpp` | 1 |
| `Component::getValueObject()` + `jam::Value::Listener` | `jam/jam_gui/widgets/jam_ImageComponent.cpp:11,16` | `Spinner.{h,cpp}` | 3 |
| `TerminalView` + `ConsoleView` `getProperties()` and `Properties::Listener` | `jam/jam_tui/view/jam_TerminalView.cpp:9-75`, `jam_ConsoleView.cpp:6-76` | `TITView.{h,cpp}`, `ViewerPane.cpp`, `ConflictView.cpp` | 4, 5 |
| `MatrixComponent` and `PaneComponent` `Properties` construction without `jam::Model&` | `end/Source/ui/SessionView.h:32`, `end/Source/ui/TabView.h:45`, `jam/jam_gui/layout/jam_MatrixComponent.cpp:25-73,474`, `jam_PaneComponent.cpp:12-20` | `BranchView`, `ConflictView`, `HistoryView`, `FilesPane`, `TimelinePane`, `ViewerPane`, `InputView`, `MenuView`, `RebaseView`, `SetupWizardView` | 3–5 |

### 3. Names

| Family | Members | Intent | Step |
|---|---|---|---|
| `jam::Properties::Listener` overrides | `propertyChanged`, `childAdded`, `childRemoved`, `childOrderChanged` (`jam_Properties.h:42-45`) | Receive `Properties` change notifications | 2–5 |
| `jam::Model` parameter registration | `addInt`, `addInt64`, `addFloat`, `addBool`, `addText` (`jam_Model.h:50-57`) | Register lock-free parameter slots mirrored to `Properties` | 1 |
| `jam::PropertyConvert` readers | `toInt`, `toInt64`, `toBool`, `toString` (`jam_PropertyConvert.h:28-33`) | Extract typed values from `PropertyValue` | 1–5 |
| `jam::Properties` static helpers | `setValuesFrom`, `addChildrenFrom` (`jam_Properties.h:164-166`) | Overlay property values and child subtrees | 1 |

### 4. Synthesis

| Rule | Established form | Exemplar |
|---|---|---|
| "Use the framework API fully" | Pass `jam::Identifier` directly to `jam::Properties`; use `jam::File` in `ConfigModel`; convert to `juce::File` only at `StyleSheet::setFlex` and `TerminalView::watchDirectory`; remove `.toJuceIdentifier()` and `juce::var` | `jam/jam_tui/view/jam_TerminalView.cpp:75,117`, `end/Source/config/ConfigModel.cpp:50-51` |
| "String ownership boundary (JAM projects)" | Read text via `jam::PropertyConvert::toString`; convert `juce::File` only at unabsorbed `juce::` API boundaries | `end/Source/config/ConfigModel.cpp:38-41,50-51` |
| "Uniform signature in the type" | Declare `jam::Function::Map<jam::Identifier, jam::Function::pointerCapacity, void (jam::Properties&)>` for event LUTs | `tit/Source/HistoryView.h:99` (migrated to `jam::Properties&`) |
| "Consume the event payload" | Dispatch `propertyChanged (jam::Properties& tree, const jam::Identifier& property)` directly by `property` key | `jam/jam_tui/view/jam_ConsoleView.cpp:72-76` |

### 5. Absence

| Need | Query | Result |
|---|---|---|
| `jam::ModelLayout::addParameters` for custom table IDs (`Id::git`, `Id::chain`) | Read `jam_markdown/document/jam_ModelLayout.cpp:61` | Hardcodes `document.getTableRows (Id::model)`; `TITModel.cpp` keeps file-local `addParameters` for `Id::git` and `Id::chain` |

## Validation Gate
Each step is validated by CONDUCTOR before proceeding to the next — against
MANIFESTO.md (BLESSED), NAMES.md, ~/.carol/CODING.md, and the locked PLAN decisions
(no deviation, no scope drift). @Auditor runs ONCE — never per step — after the final
code step and one verification build, under explicit `no gate`.

## Steps

### Step 1: Migrate Models (`TITModel` and `ConfigModel`)
**Scope:** `Source/TITModel.h`, `Source/TITModel.cpp`, `Source/ConfigModel.h`, `Source/ConfigModel.cpp`
**Action:**
1. In `TITModel.{h,cpp}`, replace `juce::ValueTree` with `jam::Properties` in `getActiveCommit`, `getActiveFile`, `setChild`, and child tree construction (`getProperties().appendChild`, `getProperties().removeChild`, `getProperties().getChildWithName`).
2. Replace `createAndAddParameter<jam::Parameter<T>>` and `ParameterText` in `TITModel.cpp` with `Model::addInt`, `addBool`, `addInt64`, and `addText` (matching `jam_ModelLayout.cpp:8-57`).
3. In `ConfigModel.{h,cpp}`, inherit `jam::Properties` directly instead of `jam::Model` (matching `end/Source/config/ConfigModel.h:56`); replace `juce::ValueTree` with `jam::Properties`, `juce::var` with `jam::PropertyValue`, `appModel.state` with `appModel.getProperties()`, `getValueTree` with `getProperties`, `jam::Model::setValuesFrom`/`addChildrenFrom` with `jam::Properties::setValuesFrom`/`addChildrenFrom`.
4. Return `jam::File` from `ConfigModel::getConfigFile` and pass `const jam::File&` to `getOrCreateConfigTree` and `jam::ConfigDocument::getOrCreateFileDocument`; convert to `juce::File` only at `jam::StyleSheet::setFlex`.
5. Remove all `.toJuceIdentifier()` calls on `jam::Properties` operations.

**Inventory:** API rows 1, 2, 4, 5, 6, 8, 10; Pattern rows 1, 2; Names rows 2, 3, 4; Synthesis rows 1, 2; Absence row 1.
**Validation:** Zero `juce::ValueTree`, `juce::var`, `Parameter<`, `ParameterText`, `getValueTree`, `.state`, or `.toJuceIdentifier()` in `TITModel.{h,cpp}` and `ConfigModel.{h,cpp}`; verify against CODING.md and BLESSED.

### Step 2: Migrate Processors (`TITGitProcessor` and `TITProcessor`)
**Scope:** `Source/TITGitProcessor.h`, `Source/TITGitProcessor.cpp`, `Source/TITProcessor.h`, `Source/TITProcessor.cpp`
**Action:**
1. In `TITGitProcessor.{h,cpp}`, replace `juce::ValueTree` with `jam::Properties` across all static getters, `getRecord`, `setChildren`, and `pendingRecords`.
2. Replace `std::optional<jam::Model::ParameterAttachment> directoryAttachment` with `std::optional<jam::Parameters::Attachment>` bound to `model.getParameters(), titTag, Id::directory` with callback `[this] (const jam::PropertyValue&) { addJob(); }`.
3. Replace `model.getParameter<jam::Parameter<int>>(...)->getValue()` with `model.getParameters().load<int> (...)` and `model.state` accesses with `model.getProperties()` + `jam::PropertyConvert`.
4. In `TITProcessor.{h,cpp}`, replace `juce::ValueTree::Listener` with `jam::Properties::Listener` (`propertyChanged`, `childAdded`), `juce::ValueTree` with `jam::Properties`, `events` signature to `void (jam::Properties&)`, `model.state` with `model.getProperties()`, and all `.toJuceIdentifier()` / `static_cast` property reads with `jam::Identifier` + `jam::PropertyConvert`.

**Inventory:** API rows 1, 2, 3, 4, 6; Names rows 1, 3; Synthesis rows 1, 2, 3, 4.
**Validation:** Zero `juce::ValueTree`, `juce::var`, `Parameter<`, `ParameterAttachment`, `.state`, or `.toJuceIdentifier()` in `TITGitProcessor.{h,cpp}` and `TITProcessor.{h,cpp}`; verify against CODING.md and BLESSED.

### Step 3: Migrate Style and Leaf Views
**Scope:** `Source/TITStyle.cpp`, `Source/BannerView.cpp`, `Source/Spinner.h`, `Source/Spinner.cpp`, `Source/InputView.h`, `Source/InputView.cpp`, `Source/MenuView.h`, `Source/MenuView.cpp`, `Source/RebaseView.h`, `Source/RebaseView.cpp`, `Source/SetupWizardView.h`, `Source/SetupWizardView.cpp`
**Action:**
1. In `TITStyle.cpp` and `BannerView.cpp`, replace `juce::ValueTree` and `.state` with `jam::Properties`, `getProperties()`, and `jam::PropertyConvert`.
2. In `Spinner.{h,cpp}`, drop `jam::Model::Object` and `juce::Value::Listener`; inherit `jam::Value::Listener`, attach to `getValueObject()` in constructor/destructor (matching `jam_ImageComponent.cpp:11,16`), and read `jam::PropertyConvert::toBool (source.getValue())`.
3. In `InputView.{h,cpp}`, `MenuView.{h,cpp}`, `RebaseView.{h,cpp}`, and `SetupWizardView.{h,cpp}`, pass `jam::Properties` only (no `Model&` parameter or member), use `getProperties().getRoot()` for root state, replace `juce::ValueTree::Listener` with `jam::Properties::Listener`, replace `editor.state` with `editor.getProperties()`, and remove all `.toJuceIdentifier()` calls.

**Inventory:** API rows 1, 4, 6, 7, 9, 10; Pattern rows 3, 5; Names rows 1, 3; Synthesis rows 1, 2, 4.
**Validation:** Zero `juce::ValueTree`, `juce::Value`, `jam::Model::Object`, `.state`, or `.toJuceIdentifier()` across all 10 files; verify against CODING.md and BLESSED.

### Step 4: Migrate History Panes and Modals
**Scope:** `Source/CommitInspectModal.h`, `Source/CommitInspectModal.cpp`, `Source/HelpModal.h`, `Source/HelpModal.cpp`, `Source/TimelinePane.h`, `Source/TimelinePane.cpp`, `Source/FilesPane.h`, `Source/FilesPane.cpp`, `Source/ViewerPane.h`, `Source/ViewerPane.cpp`
**Action:**
1. In `CommitInspectModal.{h,cpp}` and `HelpModal.{h,cpp}`, replace `juce::ValueTree` with `jam::Properties` and `juce::ValueTree::Listener` with `jam::Properties::Listener`.
2. In `TimelinePane.{h,cpp}`, `FilesPane.{h,cpp}`, and `ViewerPane.{h,cpp}`, pass `jam::Properties` only (no `Model&` parameter or member), use `getProperties().getRoot()` for root state, migrate `juce::ValueTree::Listener` to `jam::Properties::Listener`, update `FileTreeComponent::onItemActivated` callback and `events` LUT to `jam::Properties`, and replace `.state` and `.toJuceIdentifier()` with `getProperties()` and `jam::Identifier`.

**Inventory:** API rows 1, 4, 6, 9, 10; Pattern rows 4, 5; Names rows 1, 3; Synthesis rows 1, 2, 3, 4.
**Validation:** Zero `juce::ValueTree`, `.state`, or `.toJuceIdentifier()` across all 10 files; verify against CODING.md and BLESSED.

### Step 5: Migrate Matrix Views and Root View
**Scope:** `Source/BranchView.h`, `Source/BranchView.cpp`, `Source/ConflictView.h`, `Source/ConflictView.cpp`, `Source/HistoryView.h`, `Source/HistoryView.cpp`, `Source/TITView.h`, `Source/TITView.cpp`
**Action:**
1. In `BranchView.{h,cpp}`, `ConflictView.{h,cpp}`, and `HistoryView.{h,cpp}`, pass `jam::Properties` only (no `Model&` parameter or member), use `getProperties().getRoot()` for root state, migrate `createChild (const jam::Properties&)` override, replace `getValueTree()` with `getProperties()`, migrate `juce::ValueTree::Listener` to `jam::Properties::Listener`, and replace `events` LUT signature with `void (jam::Properties&)`.
2. In `TITView.{h,cpp}`, replace `state` with `getProperties()`, pass `jam::Properties` to all child views/panes, convert `ConfigModel::getConfigFile ({})` to `juce::File` at `watchDirectory`, replace `valueTreePropertyChanged` with `propertyChanged (jam::Properties&, const jam::Identifier&) override`, update `events` LUT to `void (jam::Properties&)`, and remove all `.toJuceIdentifier()` calls.

**Inventory:** API rows 1, 4, 6, 7, 9, 10; Pattern rows 4, 5; Names rows 1, 3; Synthesis rows 1, 2, 3, 4.
**Validation:** Zero `juce::ValueTree`, `.state`, `getValueTree`, or `.toJuceIdentifier()` across all 8 files and zero remaining hits across `Source/`; verify against CODING.md and BLESSED.

## BLESSED Alignment
- **Bound:** Each view and pane owns only its `jam::Properties` handle and detaches its listener in its destructor; `ConfigModel` inherits `jam::Properties` directly with no unused `Model` machinery.
- **Lean:** Removes `.toJuceIdentifier()`, `juce::var` wrappers, and redundant `Model&` parameters across 35 files with no added wrappers or helpers.
- **Explicit:** Uses `jam::PropertyConvert::toInt`/`toInt64`/`toBool`/`toString` and explicit `juce::File` conversion only at unabsorbed `juce::File` boundaries.
- **SSOT:** `TITModel` owns both `jam::Parameters` and `jam::Properties`; views hold no shadow state or duplicate model references.
- **Stateless:** Views remain stateless listeners over `jam::Properties` and `jam::Value`.
- **Encapsulation:** `Model::properties` stays private behind `getProperties()`; `PaneComponent` and `MatrixComponent` decouple from `jam::Model&` and reach root state via `getProperties().getRoot()`.
- **Deterministic:** Preserves identical state-machine transitions and event dispatch keys with compile-time type safety.

## Risks / Open Questions
- None. All 35 affected files and all JAM API seams are verified against the live `jam` headers and `end` reference project.
