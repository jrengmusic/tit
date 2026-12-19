# PLAN: tit JUCE free

**RFC:** none — objective from ARCHITECT prompt
**Date:** 2026-12-18
**BLESSED Compliance:** verified

## Overview

This plan frees `tit` from JUCE. It is Stage 4 of `jam/PLAN-jam-clean-room-juce.md` (the grand scheme), Steps 11 and 26 to 28. It also makes `jam::Model::flush()` private, which the grand scheme gave to Step 52 of Stage 9.

ARCHITECT's command: *"/goplan stage 4 tit juce free"*. ARCHITECT: *"STAGE 3 WIP in parallel session"*.

ARCHITECT, 2026-12-18, during discovery: *"Model::flush() must be private."* To the question which stage does it, ARCHITECT selected *"Pull into Stage 4"*: Stage 4 makes `flush()` private and moves the callers in `jam`, `eve`, `ling` and `whatdbg`.

ARCHITECT, 2026-12-18, after the pre-plan audit: *"so it's wrong, there is no case where we need flush to be public. MUST NOT BE PUBLIC"*. Part B also makes `AudioModel::flushParameterValuesToValueTree()` private, as JUCE declares it (`JUCE/modules/juce_audio_processors/utilities/juce_AudioProcessorValueTreeState.h:608,646`).

**State: not locked.** One fresh pre-plan @Auditor reviews this plan before ARCHITECT locks it. No step below starts before the lock by ARCHITECT.

All paths without a root are relative to `dev/tit/`. `jam/`, `eve/`, `ling/`, `whatdbg/`, `cast/` and `caroline/` are folders in `dev/`. `JUCE/` is `/Users/jreng/Documents/Poems/JUCE/`.

## Origin

| Part | Sprint objective | Grand scheme steps | Files that count | Tables |
|---|---|---|---|---|
| A | Conformance suite of `tit` without Lua, and its baseline from the pristine binary | 26 | 8 | Ruling 22, G1 |
| B | Private `Model::flush()`, `Model::copyState()`, private `AudioModel::flushParameterValuesToValueTree()`, and the move of each caller | 52 (the `flush()` items) | 14 | R16, D (Model clock row), T5 |
| C | Module rows, then the `tit` sources on the JAM types under the bridges | 27 (sources) | 24 | P1, P6, P13, T1, T2, T9, T12 |
| D | `jam_fuzzy` without JUCE | 11 | 14 | P4, P6, T12 |
| E | Tables, template, framework header, help program, conformance and cutover | 27 (tables), 28 | 30 | Table M, ruling 18, ruling 20, G2 to G8 |

One part is one sprint (grand scheme line 701). A part does not start before the `/log` of the part before it (line 62). `/go` names the part.

### Why the parts have this order

1. Steps 11 and 26 to 28 change more than 36 files. One part changes 36 files or fewer (line 66). Thus the stage has five parts, split at the borders of object families.
2. A stage with more than one part moves the sources first, then the tables and the template (G2, line 752). The bridges let both forms compile: `jam::File (const juce::File&)` and `operator juce::File()` (`jam/jam_core/files/jam_File.h:612,617`), `jam::Colour (juce::Colour)` and `operator juce::Colour()` (`jam/jam_graphics/colour/jam_Colour.h:43-46`).
3. The tests come before the code (line 106 item 9). Part A writes the suite and records the baseline from the pristine binary `jam/cli-backup/tit`. Each later part compares against that baseline.
4. `tit` does not configure today. `project-info.md:126,132` names `jam_gui` and `jam_subprocess`, and `ling` stops on the same two names: *"jam_gui/jam_gui.mm: unit file not found / jam_subprocess/jam_subprocess.cpp: unit file not found"*. Part C repairs these rows first, so that `tit` builds again under its JUCE tables.
5. Part B changes five `tit` call sites. Their compile proof and their suite run come in Part C, because `tit` builds only after the row repair of Part C.
6. The only reference for the old `jam_fuzzy` is the pristine `tit` binary. A suite program without JUCE cannot link `jam_fuzzy` while it has 139 `juce::` lines. Thus the suite drives the fuzzy filter of `tit`, and Part D runs after Part C, when `tit` builds.

## Difference

1. **Project list.** `tit` names 17 JAM modules in `## user module` and 7 JUCE modules in `## juce module` (`project-info.md`). Its tables still have `jucePath`, `juceTargetFunction`, `juceVersion` 8.0.17, `precompiledHeader` `JuceHeader.h` and the JUCE macros (`project-info.md:191-205`). `cast/cmake.cast` calls `juce_generate_juce_header`, `juce_add_binary_data`, `juce_add_module` and `juce::juce_recommended_config_flags` (`cast/cmake.cast:98-384`). `cast/source.cast:2` includes `<JuceHeader.h>`.
2. **`juce::` lines.** 41 files of `Source/` and `help/` have a line with `juce::`, `JUCE_`, `JuceHeader` or `jassert`. The large ones: `TITProcessor.cpp` 103, `TITGitProcessor.cpp` 52, `TITStyle.cpp` 24, `TITGitProcessor.h` 23, `TITView.cpp` 12, `TITProcessor.h` 11, `TITStyle.h` 11, `TITView.h` 11, `help/HelpFrames.cpp` 10 (`saw find`, 2026-12-18). Each of the 24 headers includes `<JuceHeader.h>`, and most use `JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR` (for example `BranchView.h:7,75`).
3. **STL that owns memory.** `std::vector` in `TITGitProcessor.{h,cpp}` (`h:479,506-508`, `cpp:598,638,652,674,681,1496,1499`) and `TimelinePane.{h,cpp}` (`h:118,132`, `cpp:219,223,238`). `std::function` in `ConfigModel.{h,cpp}` (`h:53-54`, `cpp:33-34`), `TITGitProcessor.{h,cpp}` (`h:474`, `cpp:1438`) and `TITProcessor.cpp:724`.
4. **Complete on the tracker.** File, Time, CommandTarget, CommandInfo, CommandManager, Rectangle, Colour, Justification, Image, Graphics, PopupMenu, SystemClipboard, MemoryOutputStream, WaitableEvent, SystemStats, Subprocess, ApplicationBase. Each has a compound in `jam/docs/xml/index.xml` (Type table).
5. **The rest, against the steps.** One member is missing: `UnicodeProperty::isLetter` (Layer 5). `jam::Model` has no `copyState()` (`jam/jam_data_structures/model/jam_Model.h:32-84`).

## Corrections of the grand scheme

Grand scheme line 92: *"When the code contradicts this file, correct this file first, with both citations."* Step 1 writes these corrections.

| # | Grand scheme | Code or ruling | Correction |
|---|---|---|---|
| 1 | Line 50: *"A: 11, 26 to 28"*. Tracker line 89: part A | Origin table above, file counts | Parts A to E with the step numbers of the Origin table |
| 2 | Line 1177: Step 27 changes the five `flush()` sites to `setValue` | `Model::setValue` writes the tree only (`jam/jam_data_structures/model/jam_Model.cpp:118-121`). The tree skips a write equal to its value (`jam/jam_data_structures/values/jam_Properties.cpp:735`). Only `propertyChanged` sets the slot (`jam_Model.cpp:133-136`). `storeValue` sets the same slots before the timer writes the tree (`TITGitProcessor.cpp:96,139,191`). A `setValue` equal to a stale tree value is skipped, and the next flush writes the old slot value over it (MANIFESTO **S**, *"A second copy of any truth is a bug waiting to happen"*) | `Model::setValue` calls the private `flush()` first, then writes the tree. This is the "flush, then act" form of `AudioModel::copyState` (`jam_AudioModel.cpp:246-251`). Step 5 |
| 3 | Line 979: equal match positions and scores *"on the jam_fuzzy vectors"* | No vector file exists in `jam/`, `sandbox/` or `tit/` (`saw find --files` for `*uzzy*`, depth 5). `jam/` has no test folder | The suite of Part A holds the fuzzy cases. They drive the filter of `tit` on the fixture `unicode-names`. The observable result is the row order and the screen text. Scores are not visible on the screen, so the row order is their check |
| 4 | Step 26 (lines 1169-1173): *"a headless `nvim` suite on the pattern of `saw/test/run.lua`"* | Ruling 22 (line 737): *"WE HAVE ABANDON LUA FOR TESTING, FORBIDDEN"*. `cast/test/Source/` is a suite without Lua and without JUCE | `test/` is a C++ suite on the pattern of `cast/test/Source/`. It runs `tit` in a PTY through `jam::RunProcessor` |
| 5 | Line 50 and Step 52 (lines 1412-1416): `flush()` becomes private in Stage 9 | ARCHITECT, 2026-12-18: *"Model::flush() must be private."*, then *"Pull into Stage 4"* | Part B of Stage 4 does the `flush()` items of Step 52. Step 52 keeps the `friend` item only |
| 6 | Line 443 and Step 52: *"`Model` takes its clock from its owner and gets `copyState()`"* | `DEBT.md:18`: *"Proposed replacement for each caller, not yet ruled"*. APVTS has a private timer, a private flush, and `copyState()` (`JUCE/modules/juce_audio_processors/utilities/juce_AudioProcessorValueTreeState.h:119,391,646,648`, `.cpp:389-392,460-477`). The in-house sibling `AudioModel::copyState` flushes, then copies (`jam/jam_audio_processors/utilities/jam_AudioModel.cpp:246-251`). JAM has no clock type that an owner without a `Component` can give: `SerialContext` is an I/O dispatch queue (`jam/jam_core/threads/jam_SerialContext.h:10-36`), and `VBlankAttachment` attaches to a `Component` (`jam/jam_gui_basics/windows/jam_VBlankAttachment.h:8`). An owner clock is a new pattern where APVTS is the pattern (MANIFESTO **E**, *"Inventing a new pattern where one exists"*) | `Model` keeps its private timer (`jam_Model.h:34,75-78`). `flush()` becomes private. `stopAutoFlush()` is deleted, because no caller remains and APVTS has no such member (MANIFESTO **E** rule 2, **L** YAGNI). `Model` gets `copyState()` in the form of `AudioModel::copyState`. The screen-refresh owners read `Parameters` directly, as line 1332 gives for `eve` |
| 7 | Step 52 (line 1414): *"Delete `friend class Model;` from `jam_Parameters.h:63`"* | `jam/jam_data_structures/model/jam_Parameters.h:63` is `friend class Parameters;`, inside `Parameters::Attachment` (`:50-63`) | Step 52 names `friend class Parameters;` in `Parameters::Attachment` |
| 8 | `DEBT.md:16` and tracker line 382: the callers of `flush()` and `stopAutoFlush()` | `jam/jam_model_context_protocol/server/jam_ModelContextServer.h:585,596` call `model.flush()`. `whatdbg/Source/ToolServer.cpp:46` and `whatdbg/Source/WHATDBGModel.cpp:34` call `stopAutoFlush()`. Tracker line 382 says the `whatdbg` callers are gone | Add these four callers. Part B moves them |
| 9 | Step 34 (line 1224): *"`Relay.h:281,284` use an old `Model` API … This removes its two `flush()` calls"* | Part B moves these two calls (correction 5) | Step 34 keeps the rest of the `Relay` and `LINGModel` state move |
| 10 | Line 1332 (Step of `eve`): *"Wire the `Model` clock for `EVETerminalProcessor.cpp:26,389` … Call `copyState()` at `:72`"* | Part B does this work (corrections 5 and 6) | Delete the item from the `eve` step |
| 11 | Tool safety rule 2 (line 742): *"Until Step 52, each JAM step adds API … No JAM step removes a public call that `eve` or `end` uses."* | Part B removes `flush()` and `stopAutoFlush()` from the public API. It moves the `eve` calls in the same part. `end` calls neither (`DEBT.md:16`, caller search over `dev/end`) | Write the exception: Stage 4 Part B, with the citation of ARCHITECT's ruling |
| 12 | Step 26: *"34 states of `tests/switch-state.sh`"* | The fuzzy cases need file names with composed, decomposed and fullwidth characters (correction 3) | `tests/switch-state.sh` gets the state `unicode-names`. The suite has 35 states |
| 13 | Line 979 and Step 11 Action: replace `CharacterFunctions` by `jam::UnicodeProperty` | `jam_UnicodeProperty.h:57-78` has `isWhitespace`, `isUpperCase`, `isLowerCase`, `isDigit`, `isLetterOrDigit`, `getUpperCase`, `getLowerCase`, and no `isLetter`. `Document::isLetter` tests ASCII letters only (`jam/docs/xml/structjam_1_1Document.xml:2596`) | Add `UnicodeProperty::isLetter (char32_t)` to the census and the Extend table (gap rule item 3) |
| 14 | Order of the stage steps: 11, 26, 27, 28 | Origin table, item 6 of "Why the parts have this order" | Order 26, 52 (the `flush()` items), 27 (sources), 11, 27 (tables), 28 |

## Fresh reads

- Contract: `~/.carol/MANIFESTO.md`, `~/.carol/CODING.md`, `~/.carol/NAMES.md`, in full (2026-12-18, two times).
- Grand scheme: lines 1 to 1199 and lines 1200 to 1704 by section. Tracker: lines 1 to 417 by section. `jam/DEBT.md:16-18`.
- `tit`: `project-info.md`, `cast/{spell.md,cmake.cast,source.cast,help.cast,installer.cast}`, `Source/Main.cpp:1-80`, `help/HelpFrames.cpp:1-52`, `Source/TITView.h:1-135`, `Source/TITGitProcessor.cpp:60-100,165-176,340-370,398-412,520-540,1190-1200,1436-1445,1512-1520,1780-1790,1836-1885`, `Source/TITProcessor.cpp:200-215`, `Source/Logo.cpp:1-16`, `Source/BannerView.cpp:1-40`, `Source/MenuView.cpp:55-80`, `tests/switch-state.sh`, `tests/QC-coverage-matrix.md`.
- JAM owners: `jam_Model.h:1-87`, `jam_Model.cpp:1-144`, `jam_Parameters.h:50-70,120-140`, `jam_Parameters.cpp:33-60,220-275,415-450`, `jam_AudioModel.h:100-125`, `jam_AudioModel.cpp:240-300`, `jam_RunProcessor.h:1-120`, `jam_RunProcessor.cpp:265-290`, `jam_ModelContextServer.h:1-80,560-610`, `jam_ModelContextServer.cpp:255-315`, `jam_CommandTarget.h:1-144`, `jam_TerminalApp.h:1-140`, `jam_Colour.h:1-60,140-164`, `jam_Colours.h:1-40`, `jam_SystemClipboard.h:1-14`, `jam_SerialContext.h:1-120`, `jam_UnicodeProperty.h:57-78`, `jam_CodecUtf8.h:62`, `jam_TextEditor.h:140-175`, `jam_TextEditor.cpp:215-230`.
- Callers outside `tit`: `eve/Source/EVETerminalProcessor.cpp:15-80,375-400`, `eve/Source/EVEProcessor.cpp:200-240`, `whatdbg/Source/ToolServer.cpp:30-110`, `whatdbg/Source/ToolServer.h:40-90`, `whatdbg/Source/WHATDBGModel.{h,cpp}`, `ling/Source/Relay.h:1-60,255-290`, `ling/Source/LINGModel.h:1-60`, `ling/project-info.md`.
- Reads after the pre-plan audit: `jam_Properties.cpp:722-742,1765-1785`, `jam_Parameters.cpp:215-300`, `jam_File.cpp:1143-1190`, `jam_File.h:849-857`, `jam_TargetPlatform.h:1-20`, `jam_AudioModel.h:1-160`, `jam_ModelContextServer.h:525-600`, `jam_ModelContextServer.cpp:85-96`, `eve/Source/EVETerminalProcessor.cpp:800-815`, `ling/Source/Relay.cpp:85-175,200-220,250-310,350-370`, `ling/Source/Relay.h:260-290`, `tit/Source/Main.cpp:25-40,130-140`, `tit/Source/TITGitProcessor.cpp:86-155,176-179,185-195,1830-1885,1935-1938`, `tit/project-info.md:124-134`, `JUCE/modules/juce_core/files/juce_File.h:780-805`, `juce_File.cpp:786-804`, `juce_OutputStream.cpp:205-215,285-305`, `whatdbg/project-info.md:70-100`, `whatdbg/cast/spell.md:116-121`, `cast/PLAN-cast-juce-free.md:35,162,228,269,528`, grand scheme lines 712 and 715-760.
- Exemplars: `cast/test/Source/Main.cpp:1-45`, `cast/test/Source/Harness.h`, `caroline/help/HelpFrames.cpp:20-69`, `whatdbg/cast/spell.md`, `cast/PLAN-cast-juce-free.md` (format).
- JUCE: `juce_CharacterFunctions.cpp:40-111`, `juce_AudioProcessorValueTreeState.h:119,391,646,648`, `.cpp:274-280,389-392,439,460-477`.
- Reads that each step does before its delegation: the body of `jam_DirectoryListComponent.cpp` `getNextCommandTarget` (Step 14); the `StyleSheet::draw` overloads (Step 17); the `jam::Image` constructor, `Drawable::drawWithin` and `Svg::drawBraille` (Step 16); the public event access of `jam::RunProcessor` (Step 3); the listener registration in the constructor and the destructor of `ModelContextServer` (Step 7); `ling/Source/Relay.cpp` (Step 10); the writers of `Id::numMessages` and `Id::isOpen` in `whatdbg` (`Session.h:205-219`, Step 9); the matrix rows that open the filters (Step 4); `jam_ConfigDocument.h:82` (Step 15); the alphabetic table of `jam_UnicodeProperty.cpp` (Step 19).
- Each step reads its own JUCE header, its JAM owner and its nearest sibling again before its delegation (ruling 2, line 717).

## Framework Inventory

### 1. API

| Need | Module | API | Source | Step |
|---|---|---|---|---|
| PTY run of a program, plain screen lines | `jam_tui` | `jam::RunProcessor::run (program, arguments, workingDirectory)`, `applyLines (firstLineIndex, callback)`, `close()` | `jam/jam_tui/processor/jam_RunProcessor.h:27,66-107` | 3 |
| Key input into the PTY, frame pull | `jam_tui` | `Id::terminalInput` events `Id::write` and `Id::vBlank` | `jam/jam_tui/processor/jam_RunProcessor.cpp:273-286` | 3 |
| Application with a message loop | `jam_events` | `jam::ApplicationBase`, `START_JAM_APPLICATION` | `caroline/help/HelpFrames.cpp:20-69` | 3, 23 |
| State write on the message thread | `jam_data_structures` | `jam::Model::setValue` | `jam/jam_data_structures/model/jam_Model.cpp:118-121` | 11 |
| Parameter notification | `jam_data_structures` | `jam::Parameters::Attachment` | `jam/jam_data_structures/model/jam_Parameters.h:50-70`, `jam_Parameters.cpp:33-56` | 7, 10 |
| State copy for persistence | `jam_data_structures` | new `jam::Model::copyState()` | Layer 5 row 1 | 5, 8 |
| Commands | `jam_gui_basics` | `jam::CommandTarget` (`getNextCommandTarget`, `getAllCommands() const`, `getCommandInfo (CommandID) const`, `perform`) | `jam/jam_gui_basics/commands/jam_CommandTarget.h:15-141` | 14 |
| Path, read, write, list | `jam_core` | `jam::File` | `jam/jam_core/files/jam_File.h` | 13, 15 |
| Time | `jam_core` | `jam::Time` (`currentTimeMillis`, `fromISO8601`, `formatted`) | `jam/docs/xml/index.xml:26250` | 13, 14 |
| Wait for a child | `jam_core` | `jam::WaitableEvent` | `index.xml:29154` | 15 |
| Environment | `jam_core` | `jam::SystemStats::getEnvironmentVariable` | `jam/jam_core/system/jam_SystemStats.h` | 15 |
| Code point classes | `jam_core` | `jam::UnicodeProperty` | `jam/jam_core/text/jam_UnicodeProperty.h:57-78` | 19, 20 |
| UTF-8 decode | `jam_core` | `jam::Codec::Utf8::getDecoded (std::string_view)` | `jam/jam_core/text/jam_CodecUtf8.h:62` | 20 |
| ASCII tests | `jam_core` | `jam::Codec::Ascii` | `jam/jam_core/text/jam_CodecAscii.h` | 15 |
| Colour, transparent | `jam_graphics` | `jam::Colour {}` (ARGB 0) | `jam/jam_graphics/colour/jam_Colour.h:19,160` | 17 |
| Rectangle, placement | `jam_graphics` | `jam::Rectangle`, `jam::Justification`, `jam::RectanglePlacement` | `index.xml:21688` | 16, 17 |
| Image, drawing | `jam_graphics` | `jam::Image`, `jam::SoftwareImageType`, `jam::Graphics`, `jam::Drawable::drawWithin` | `index.xml:12305,23345,9599-9601` | 16 |
| Menu row | `jam_gui_basics` | `jam::PopupMenu::Item` (`shortcutKeyDescription`) | `index.xml:13028,13033` | 17 |
| Clipboard | `jam_gui_basics` | `jam::SystemClipboard::copyTextToClipboard (std::string_view)` | `jam/jam_gui_basics/keyboard/jam_SystemClipboard.h:10` | 13 |
| Byte output | `jam_core` | `jam::MemoryOutputStream` | `index.xml:16382` | 13, 23 |
| Child process | `jam_core` | `jam::Subprocess`, `jam::ChildProcess` | `index.xml:24302,3415` | 3, 15 |
| Dynamic array | `jam_core` | `jam::Array` | `jam/jam_core/containers/jam_Array.h` | 15, 17 |
| Type-erased callable | `jam_core` | `jam::FixedSizeFunction` | `jam/jam_core/containers/jam_FixedSizeFunction.h` | 13, 15 |
| Leak macro, assert | `jam_core` | `JAM_DECLARE_NON_COPYABLE`, `EXPECT` | `jam/jam_core/system/jam_PlatformDefs.h` | 23 |
| Build blocks | `jam/cast` | `module-libraries`, `framework-header`, `console-app`, `help-frames`, `install` | `jam/cast/jam.cast` | 22 |

### 2. Pattern usage

| Pattern | Exemplar | Use sites | Step |
|---|---|---|---|
| Suite that takes the binary path as the first argument | `cast/test/Source/Main.cpp:33-45` | `cast` | 3 |
| Application on `ApplicationBase` that sets its return value and quits | `caroline/help/HelpFrames.cpp:21-69` | `caroline` | 3, 23 |
| Flush, then copy | `jam/jam_audio_processors/utilities/jam_AudioModel.cpp:246-251` | `AudioModel` | 5 |
| Parameter slot and its attachment, side by side | `jam/jam_model_context_protocol/server/jam_ModelContextServer.h:572-598` | `ModelContextServer` | 7, 10 |
| State change on the message thread | `Model::setValue`, then `Model::propertyChanged` sets the parameter and notifies each attachment at once (`jam_Model.cpp:118-136`, `jam_Parameters.cpp:220-274,415-444`) | `cast` Step 7 | 11 |
| Command target in a terminal view | `jam::TerminalApp` (`jam/jam_tui/app/jam_TerminalApp.h:22-74`), `jam::DirectoryListComponent::getNextCommandTarget` (`jam/jam_finder/finder/jam_DirectoryListComponent.h:86`) | JAM views | 14 |
| Zero-JUCE project tables | `whatdbg/project-info.md`, `caroline/project-info.md:80-188` | `whatdbg`, `caroline`, `cast` (Stage 3) | 22 |
| Zero-JUCE manifest rows and framework header | `whatdbg/cast/spell.md:72,115,119,171` | `whatdbg` | 22 |

### 3. Names

| Family | Members | Intent | Step |
|---|---|---|---|
| `UnicodeProperty` questions | `isWhitespace`, `isUpperCase`, `isLowerCase`, `isDigit`, `isLetterOrDigit` (`jam_UnicodeProperty.h:57-78`); new `isLetter (char32_t)` | Question, returns `bool`. Same name as JUCE `CharacterFunctions::isLetter` (`juce_CharacterFunctions.cpp:40-111`). NAMES.md Rule -1: JUCE is the fallback family | 19 |
| State copy | `AudioModel::copyState()` (`jam_AudioModel.h:114`), APVTS `copyState()` (`juce_AudioProcessorValueTreeState.h:391`); new `Model::copyState()`, `EVETerminalProcessor::copyState()` | Returns a copy of the state after a flush | 5, 8 |
| Suite objects | `Harness` (`cast/test/Source/Harness.h`), `Application` (`caroline/help/HelpFrames.cpp:21`) | One harness that runs the cases, one application that owns the message loop | 3 |
| Fixture state | the 34 state names of `tests/switch-state.sh`; new `unicode-names` | Names the content of the repository | 2 |

### 4. Synthesis

| Rule | Established form | Exemplar |
|---|---|---|
| "Consume the event payload" | The attachment callback receives the value and acts on it. No tree listener derives it again | `jam_ModelContextServer.h:579-598` after Step 7 |
| "Use the framework API fully" | `Model` owns its flush. No caller names it | APVTS `flushParameterValuesToValueTree` is private (`juce_AudioProcessorValueTreeState.h:646`) |
| "Uniform signature in the type" | `jam::Function::Map<jam::CommandID, jam::Function::pointerCapacity, void ()>` | `TITProcessor.h:272-275` after Step 13 |
| "No out-parameters" | `Array<CommandID> getAllCommands() const`, `CommandInfo getCommandInfo (CommandID) const` | `jam_CommandTarget.h:89,98` |
| "String ownership boundary (JAM projects)" | `std::string_view` in, `jam::String` out | `jam_SystemClipboard.h:10` |
| "No `else` after `return`", "No bail-out guards" | Result returns | `Source/Main.cpp:13-38` |
| "Deadline threads" | No new work on the PTY reader thread. The off-thread `storeValue` calls do not change | `jam_RunProcessor.cpp:259` |

### 5. Extend / Extract

| Need | Owner Module | Existing Abstraction | Proposed Extension / Extraction | Step |
|---|---|---|---|---|
| A copy of the complete state of a `Model` after the last producer writes | `jam_data_structures/model` | `Model::flush()` (`jam_Model.h:46`, `jam_Model.cpp:45-48`), `AudioModel::copyState()` (`jam_AudioModel.cpp:246-251`) | `Properties Model::copyState()`. The body calls the private `flush()`, then returns `properties.createCopy()`. `flush()` becomes private. `stopAutoFlush()` is deleted | 5 |
| Unicode letter test | `jam_core/text` | `UnicodeProperty::isLetterOrDigit` (`jam_UnicodeProperty.h:66`), alphabetic property table in `jam_UnicodeProperty.cpp` | `static bool UnicodeProperty::isLetter (char32_t) noexcept`, on the alphabetic table | 19 |

### 6. Absence

| Need | Query | Result |
|---|---|---|
| Clock type for an owner without a `Component` | Read of `jam_SerialContext.h:10-120` and `jam_VBlankAttachment.h:8`. Read of APVTS (`juce_AudioProcessorValueTreeState.h:119,646,648`) | None. APVTS owns its timer. Correction 6 |
| `jam::Colours` named constants | `jam/docs/xml/index.xml:7402-7411`, `jam_Colours.h:1-40` | None. `jam::Colour {}` is transparent black (`jam_Colour.h:19,160`) |
| A test folder in `jam/` | `saw find --files jam --max-depth 2 --type d` | None. Correction 3 |
| `Model::ParameterAttachment`, `createAndAddParameter`, `Model::state` (used at `ling/Source/Relay.h:269,281,284`) | Read of the complete class `jam_Model.h:32-84` | None. `ling` calls an API that `jam::Model` no longer has |

## Type table

| JUCE type (file:line) | JAM type | JAM file | Module | Members that `tit` uses | Contract rows | Failure result | Users |
|---|---|---|---|---|---|---|---|
| `File` (`juce_core/files/juce_File.h:58`) | `jam::File` | `jam_core/files/jam_File.h` | `jam_core` | `getChildFile`, `getFullPathName`, `exists`, `existsAsFile`, `createDirectory`, `deleteFile`, `deleteRecursively`, `replaceWithText`, `appendText`, `getParentDirectory`, `getSpecialLocation`, `getCurrentWorkingDirectory`. Step 15 reads each other member that the call sites use | T12 | `replaceWithText` and `appendText` return `Result`. The writes with `lineEnding` use the two-argument overloads of Stage 3 (`cast/PLAN-cast-juce-free.md:162`), which drop each `\r` as JUCE does with `"\n"` (`juce_OutputStream.cpp:291-303`). The single-argument forms keep each `\r` (`jam_File.cpp:1166-1170,1186-1190`) | TITGitProcessor, TITProcessor, TITView, ConfigModel |
| `Time` (`juce_core/time/juce_Time.h`) | `jam::Time` | `index.xml:26250` | `jam_core` | `currentTimeMillis`, `fromISO8601`, `formatted` | — | none | TITGitProcessor (`:601`), TITProcessor (`:88,215`), TITView (`:151`) |
| `ApplicationCommandTarget` (`juce_gui_basics/commands/juce_ApplicationCommandTarget.h:55`) | `jam::CommandTarget` | `jam_gui_basics/commands/jam_CommandTarget.h:15` | `jam_gui_basics` | `getNextCommandTarget`, `getAllCommands`, `getCommandInfo`, `perform`, `InvocationInfo` | T1, T2 | none | TITView |
| `CommandID`, `ApplicationCommandInfo`, `Array<CommandID>` | `jam::CommandID`, `jam::CommandInfo`, `jam::Array<jam::CommandID>` | `jam_CommandTarget.h:35,89,98` | `jam_gui_basics` | — | — | none | TITView, TITProcessor |
| `Rectangle<int>` (`juce_graphics/geometry/juce_Rectangle.h:73`) | `jam::Rectangle<int>` | `jam_graphics/geometry` | `jam_graphics` | `reduced`, `withSizeKeepingCentre`, `contains`, `isEmpty`, `toFloat` | — | none | TITStyle, TITView, BannerView, MenuView |
| `Colour`, `Colours::transparentBlack` | `jam::Colour`, `jam::Colour {}` | `jam_graphics/colour/jam_Colour.h:7,19,160` | `jam_graphics` | — | — | none | TITStyle, BranchView, ConflictView, MenuView, RebaseView, TimelinePane |
| `Justification` (`juce_graphics/placement/juce_Justification.h:49`) | `jam::Justification` | `jam_graphics/placement` | `jam_graphics` | `centred`, `centredLeft` | — | none | TITView, Separator, TimelinePane, ViewerPane |
| `Image`, `SoftwareImageType`, `Graphics`, `RectanglePlacement` | `jam::Image`, `jam::SoftwareImageType`, `jam::Graphics`, `jam::RectanglePlacement` | `index.xml:12305,23345,21688` | `jam_graphics` | Image constructor with format, size and clear; `getBounds`; `Drawable::drawWithin` | — | none | Logo, BannerView, Main |
| `PopupMenu::Item` | `jam::PopupMenu::Item` | `index.xml:13028` | `jam_gui_basics` | `isEnabled`, `shortcutKeyDescription`, text | — | none | MenuView (`:67-71`) |
| `SystemClipboard` | `jam::SystemClipboard` | `jam_gui_basics/keyboard/jam_SystemClipboard.h:6-12` | `jam_gui_basics` | `copyTextToClipboard (std::string_view)` | — | none | TITProcessor |
| `MemoryOutputStream`, `FileOutputStream` | `jam::MemoryOutputStream`, `jam::File` writes | `index.xml:16382` | `jam_core` | `write`, `getData`, `getDataSize` | P10 | none | Main (`:48-63`), HelpFrames |
| `WaitableEvent` | `jam::WaitableEvent` | `index.xml:29154` | `jam_core` | `wait`, `signal` | P12 | none | TITGitProcessor (`:1440`) |
| `SystemStats` | `jam::SystemStats` | `jam_core/system/jam_SystemStats.h` | `jam_core` | `getEnvironmentVariable` | P13 | The default text | TITGitProcessor (`:1196`) |
| `juce_wchar`, `CharacterFunctions::isWhitespace` | `char32_t`, `jam::Codec::Ascii::isWhitespace` | `jam_core/text/jam_CodecAscii.h` | `jam_core` | — | T12 | none | TITGitProcessor (`:1517,1785`) |
| `juce_wchar`, `CharacterFunctions`, `CharPointer_UTF8` | `char32_t`, `jam::UnicodeProperty`, `jam::Codec::Utf8::getDecoded` | `jam_UnicodeProperty.h:57-78`, `jam_CodecUtf8.h:62` | `jam_core` | Layer 5 row 2 | P4, T12 | none | `jam_fuzzy` |
| `ScopedJuceInitialiser_GUI`, `String::fromUTF8` | `jam::ApplicationBase`, `START_JAM_APPLICATION` | `caroline/help/HelpFrames.cpp:21-69` | `jam_events` | `getCommandLineParameterArray`, `setApplicationReturnValue`, `quit` | — | `EXIT_FAILURE` | HelpFrames |
| `std::function` | `jam::FixedSizeFunction` | `jam_core/containers/jam_FixedSizeFunction.h` | `jam_core` | — | P6 | none. One exception: the first parameter of `ConfigModel.h:53` stays `std::function` when `jam_ConfigDocument.h:82` takes it (Call-site row of `ConfigModel`) | ConfigModel, TITGitProcessor, TITProcessor |
| `std::vector` | `jam::Array` | `jam_core/containers/jam_Array.h` | `jam_core` | `add`, `size`, `at` | P1 | none | TITGitProcessor, TimelinePane |
| `JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR`, `jassert` | `JAM_DECLARE_NON_COPYABLE`, `EXPECT` | `jam_core/system/jam_PlatformDefs.h` | `jam_core` | — | — | none | All headers |

## Storage table

| Container | Owner | Type after the change | Table P row | Access pattern |
|---|---|---|---|---|
| File entries of a commit | `TITGitProcessor.cpp:598,674-681` | `jam::Array<TITGitProcessor::FileEntry>` | P1 | Append one time, read in order |
| Record views | `TITGitProcessor.cpp:1496-1499` | `jam::Array<std::string_view>` | P1 | Append one time, read in order |
| Filtered indices, scored pairs | `TimelinePane.cpp:219-238`, `TimelinePane.h:132` | `jam::Array<int>`, `jam::Array<std::pair<int, int>>` | P1 | Build at each query, sort, read by index |
| Steps of one sequence | `TITProcessor.cpp:724` | `std::array<std::pair<bool, jam::FixedSizeFunction<…, void()>>, 6>` | P6 | Build one time, run in order |
| Chunk callback | `TITGitProcessor.h:474`, `.cpp:1438` | `const jam::FixedSizeFunction<jam::Function::pointerCapacity, void (std::string_view)>&` | P6 | One call for each chunk |
| Suite cases | `test/cases.md`, read by `Harness` | rows of the parsed table, read in place | — | Read one time, run in order |

## Thread table

| Member | Writer thread | Reader thread | Handoff | Table D |
|---|---|---|---|---|
| Parameters of a `Model` (`storeValue`) | Producer threads (`jam_RunProcessor.cpp:259`, `TITGitProcessor.cpp:88,96`, the `whatdbg` engine context `WHATDBGModel.h:7-8`) | Message thread, the private timer of `Model` (`jam_Model.cpp:138-141`) | Atomic slot, then the timer writes the tree. No change | Model clock row |
| `Model` tree, by `setValue` | Message thread | Message thread | `Properties::setValue` asserts the owner thread (`jam/jam_data_structures/values/jam_Properties.cpp:1775`), so each caller of `setValue` runs on the message thread. `Model::setValue` flushes the pending slots first (correction 2). Then `Model::propertyChanged` sets the slot and notifies each attachment at once (`jam_Parameters.cpp:220-274,415-444`) | Model clock row |
| Terminal state of `eve` at save | Message thread (timer) | Plugin host thread in `getStateInformation` (`EVEProcessor.cpp:210-231`) | `jam::MessageManagerLock`, then `EVETerminalProcessor::copyState()`, as `EVETerminalProcessor.cpp:68-73` does today | Model clock row |
| `numMessages`, `isOpen` of `ModelContextServer` | Stdio reader | Message thread | Atomic slot, then `Parameters::Attachment` on the message thread (`jam_Parameters.cpp:39-56`) | Flag row |
| Screen rows of the suite | PTY reader of `jam::RunProcessor` | Message thread of the suite | `applyLines` reads the published swap (`jam_RunProcessor.h:102-107`) | Published slot row |

## Call-site table

| File:line | Old call | New call |
|---|---|---|
| `jam/jam_data_structures/model/jam_Model.h:46-47` | public `bool flush();`, `void stopAutoFlush() noexcept;` | private `bool flush();`. `stopAutoFlush` deleted. Public `Properties copyState();` |
| `jam/jam_data_structures/model/jam_Model.cpp:118-121` | `setValue` writes the tree only | `setValue` calls the private `flush()` first, then `properties.setValue` (correction 2) |
| `jam/jam_audio_processors/utilities/jam_AudioModel.h:119` | public `void flushParameterValuesToValueTree();` | The declaration moves to the `private:` section (`:188`), as JUCE declares it (`juce_AudioProcessorValueTreeState.h:608,646`). `AudioModel::copyState` keeps its call (`jam_AudioModel.cpp:246-251`) |
| `jam/jam_tui/processor/jam_RunProcessor.cpp:282` | `terminalModel.flush();` | Deleted. The private timer of `Model` writes the tree |
| `jam/jam_model_context_protocol/server/jam_ModelContextServer.h:578-598` | Two attachments with initializers in the header. Each callback calls `model.flush()` | The header declares the two attachments with no initializer. The constructor in `jam_ModelContextServer.cpp` initialises them (CODING.md, *"One object, one translation unit"*). The `numMessages` callback applies the pending stdio data with the body of `jam_ModelContextServer.cpp:270-300`. The `isOpen` callback calls `onInputClosed()` when the value is false (`:302-303`) |
| `jam_ModelContextServer.h:11,239,533-534`, `.cpp:90,93,264-304` | `private Properties::Listener`, `propertyChanged`, the `messages` member, `messages.addListener (this)`, the destructor that removes the listener | Deleted. The destructor declaration goes too. The compiler shows any other use of `messages` |
| `eve/Source/EVETerminalProcessor.cpp:26` | `terminalModel.stopAutoFlush();` | Deleted |
| `eve/Source/EVETerminalProcessor.cpp:389-392` | `terminalModel.flush();`, then a read of `Id::syncOutput` from the tree | Flush deleted. `Id::syncOutput` is read from `terminalModel.getParameters()` (grand scheme line 1332) |
| `eve/Source/EVETerminalProcessor.cpp:68-73`, `.h:96` | `void flush()` with `terminalModel.flush()` | `jam::Properties copyState()` with `jam::MessageManagerLock`, then `terminalModel.copyState()` |
| `eve/Source/EVETerminalProcessor.cpp:809` | `flush();` at the end of `prepare`, a call of the wrapper at `.cpp:68-73` | Deleted. The private timer of `Model` writes the tree |
| `eve/Source/EVEProcessor.cpp:212-217` | `terminalProcessor.flush();`, then the terminal child of `model.copyState()` | The terminal child of the saved state is `terminalProcessor.copyState()`. It replaces the child that `model.copyState()` holds |
| `whatdbg/Source/ToolServer.cpp:46`, `whatdbg/Source/WHATDBGModel.cpp:34` | `stopAutoFlush()` | Deleted |
| `ling/Source/Relay.h:280-284` | `jam::Model::ParameterAttachment` members whose callbacks call `model.flush()` | Slots `model.addInt (jam::Identifier::toType (Id::messages), Id::numMessages, 0)` and `(…, Id::isOpen, 1)` with `jam::Parameters::Attachment` members, in the form of `jam_ModelContextServer.h:572-598`. The `numMessages` callback holds the body of `Relay.cpp:160-169`. The `isOpen` callback calls `exit()` when the value is false (`Relay.cpp:171-172`) |
| `ling/Source/Relay.cpp:88-99,156-172` | `onBytesReady` sets the values of `getParameter<jam::Parameter<int>>`. Two branches of `valueTreePropertyChanged` act on `numMessages` and `isOpen` of the `messages` tree | `onBytesReady` stores into the two slots, as `jam_ModelContextServer.cpp:85-86` does. The two branches are deleted |
| `ling/Source/Relay.cpp:101,106,126,145-154,173-175,209,213,258-259,277,283,304,359,365`, `Relay.h:18-19,269` | `juce::ValueTree::Listener`, `model.state`, and the `messages` tree for `positionEncoding`, `isInitialized` and `isShutDown` | No change in this stage. Step 34 moves them (correction 9) |
| `TITGitProcessor.cpp:69-71` | `storeValue` (`exitCode`, `isRunning`), `model.flush()` | Two `model.setValue` calls on the same slots |
| `TITGitProcessor.cpp:79-80` | `storeValue (isUpdating)`, `model.flush()` | One `model.setValue` call on the same slot |
| `TITGitProcessor.cpp:171-173` | `storeValue` (`isRunning`, `message`), `model.flush()` | Two `model.setValue` calls on the same slots |
| `TITGitProcessor.cpp:408-409` | `storeValue (isCacheReady)`, `model.flush()` | One `model.setValue` call. The callback runs on the message thread from the `Id::numRecords` event (`TITProcessor.cpp:1108`) |
| `TITGitProcessor.cpp:1847-1849` | `storeValue (directory)`, `model.flush()`, `addJob()` | One `model.setValue` call. `setValue` fires `directoryAttachment` (`:60`) at once, so `addJob()` at `:1849` is deleted (grand scheme line 1177). When the new path equals the current path, no job starts at this call. The callers are `setRepositoryDirectory` (`:1835-1841`, a child folder) and `setCloneDirectory` (`:1873-1883`, `clonePath` or a child folder). Step 11 reads the command run that follows each caller: `runNextCommandLine` calls `addJob()` when the commands end (`:140`) |
| `project-info.md:126,132` and the rows `jamGui`, `jamSubprocess` of `## program module` | `jam_gui`, `jam_subprocess` | `jam_gui` becomes `jam_gui_basics`. `jam_subprocess` is deleted. The same for the program rows. The stage of each project does this repair (`cast/PLAN-cast-juce-free.md:35`, which cites grand scheme line 892) |
| `TITView.h:30,78,84,91`, `TITView.cpp:188-198` | `juce::ApplicationCommandTarget`, `getAllCommands (Array&)`, `getCommandInfo (id, info&)` | `jam::CommandTarget`, `Array<CommandID> getAllCommands() const`, `CommandInfo getCommandInfo (CommandID) const`, `CommandTarget* getNextCommandTarget()` in the form of `jam_DirectoryListComponent.h:86` |
| `TITView.cpp:306,418-420`, `TITProcessor.h:103,109,116,138,178,272-275` and the command sites of `TITProcessor.cpp` | `juce::CommandID` | `jam::CommandID` |
| `TITGitProcessor.cpp:601`, `TITProcessor.cpp:88` | `juce::Time::fromISO8601 (… .toJuceString()).formatted (…)` | `jam::Time::fromISO8601 (std::string_view).formatted (…)` |
| `TITProcessor.cpp:215`, `TITView.cpp:151` | `juce::Time::currentTimeMillis()` | `jam::Time::currentTimeMillis()` |
| `TITGitProcessor.cpp:81,93,194,237,249,261,273,299,749,769,787,800,1837,1843-1845,1854-1857,1876-1881`, `TITGitProcessor.h:192,417,448-476,505,509`, `TITProcessor.cpp:208-210`, `TITView.cpp:36,179`, `ConfigModel.cpp:20,105` | `juce::File { … .toJuceString() }` and `juce::File` members | `jam::File { std::string_view }` and the same members on `jam::File` |
| `TITGitProcessor.cpp:178,1857` (`replaceWithText`), `:1937` (`appendText`), and each other use of `lineEnding` (`TITGitProcessor.h:555`) | JUCE text write with the line feed `"\n"`, which drops each `\r` (`juce_OutputStream.cpp:291-303`, `juce_File.cpp:788-803`) | `replaceWithText (text, lineEnding)` and `appendText (text, lineEnding)`, the overloads of Stage 3 (`cast/PLAN-cast-juce-free.md:162`, Layer 5 row 6). The write drops each `\r`. Step 15 finds each use of `lineEnding` through `ling` `findReferences` |
| `TITProcessor.cpp:1190,1530` | `juce::SystemClipboard::copyTextToClipboard` | `jam::SystemClipboard::copyTextToClipboard` |
| `TITGitProcessor.cpp:1196` | `juce::SystemStats::getEnvironmentVariable` | `jam::SystemStats::getEnvironmentVariable` |
| `TITGitProcessor.cpp:1440` | `juce::WaitableEvent` | `jam::WaitableEvent` |
| `TITGitProcessor.cpp:1517` | `static_cast<juce::juce_wchar> (…)` | `static_cast<char32_t> (…)` |
| `TITGitProcessor.cpp:1785` | `juce::CharacterFunctions::isWhitespace` on one byte | `jam::Codec::Ascii::isWhitespace (char)` |
| `BranchView.cpp:17`, `ConflictView.cpp:17`, `MenuView.cpp:12`, `RebaseView.cpp:11`, `TimelinePane.cpp:11` | `juce::Colours::transparentBlack` | `jam::Colour {}` |
| `TITView.cpp:72,270`, `Separator.cpp:19`, `TimelinePane.cpp:37,46`, `ViewerPane.cpp:39,59,61,64` | `juce::Justification`, `juce::Rectangle<int>` | `jam::Justification`, `jam::Rectangle<int>` |
| `TITStyle.h:12-51`, `TITStyle.cpp` | `juce::Rectangle<int>`, `juce::Colour` | `jam::Rectangle<int>`, `jam::Colour` |
| `MenuView.cpp:65-71` | `juce::Rectangle<int>`, `juce::PopupMenu::Item` with `toJuceString()` | `jam::Rectangle<int>`, `jam::PopupMenu::Item`. The `StyleSheet::draw` overload is read first, and the call takes the JAM item |
| `Logo.h:21`, `Logo.cpp:3-15`, `BannerView.h:42,44`, `BannerView.cpp:22` | `juce::Image`, `juce::SoftwareImageType`, `juce::Graphics`, `juce::RectanglePlacement::centred`, `juce::Rectangle<int>` | The JAM types of the Type table |
| `Main.cpp:48-63` | `juce::MemoryOutputStream frame` | `jam::MemoryOutputStream`. `TerminalBuffer::writeToStream` takes the JAM stream (`index.xml:24770-24771`, two overloads) |
| `Main.cpp:135` | `#if JUCE_WINDOWS` | `#if JAM_WINDOWS` (`jam/jam_core/system/jam_TargetPlatform.h:4,19`) |
| `ConfigModel.h:53-54`, `ConfigModel.cpp:33-34` | `const std::function<jam::String()>&`, `const std::function<jam::Properties (const jam::ConfigDocument&)>&` | The first stays when `ConfigDocument::getOrCreateFileDocument` takes it (Stage 3 call-site row, `jam_ConfigDocument.h:82`). The second becomes `const jam::FixedSizeFunction<jam::Function::pointerCapacity, jam::Properties (const jam::ConfigDocument&)>&` |
| `TITProcessor.cpp:724` | `std::function<void()>` in the step array | `jam::FixedSizeFunction` |
| 24 headers, `Source/Main.cpp:1`, `cast/source.cast:2` | `#include <JuceHeader.h>` | `#include <jam.h>` (Part E only, after the tables) |
| 24 headers | `JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR` | `JAM_DECLARE_NON_COPYABLE` (Part E) |
| `help/HelpFrames.cpp:1-52` | `JuceHeader.h`, `juce::File`, `juce::MemoryOutputStream`, `juce::FileOutputStream`, `ScopedJuceInitialiser_GUI`, `juce::String::fromUTF8` | The form of `caroline/help/HelpFrames.cpp:1-69` (Part E) |
| `jam/jam_fuzzy/finder/jam_FuzzyScoring.cpp:7-23` | `classifyNonAscii`: 5 branches on `CharacterFunctions` | One lookup over the `UnicodeProperty` tests, in order lower, upper, number, letter, white (MANIFESTO L, 3-branch rule) |
| `jam/jam_fuzzy/finder/jam_FuzzyPattern.cpp:11-55` | `toWideChars`, `hasUpperCase`, `normalizeString` walk with `CharPointer_UTF8` | A walk with `Codec::Utf8::getDecoded` |
| The other files of `jam_fuzzy` with `juce::` | `juce::juce_wchar`, `CharacterFunctions::{toLowerCase, isLowerCase, isUpperCase, isDigit, isLetter, isWhitespace}` | `char32_t`, `UnicodeProperty::{getLowerCase, isLowerCase, isUpperCase, isDigit, isLetter, isWhitespace}` |

## Tests

The suite is `test/` (C++, zero JUCE, no Lua). Part A writes it before any code. The reference of each case is the output of the pristine binary `jam/cli-backup/tit` (SHA-256 `bc80335cc71936a77fa458150f7466bf4b40c78ef32d3077b3234f7d527b68f9`, grand scheme Step 1). The suite takes the binary path as its first argument (`cast/test/Source/Main.cpp:43`).

| Case | Input | Expected result | Reference |
|---|---|---|---|
| `state-<name>`, 35 cases | A copy of `tests/` in a session folder, a separate `HOME`, `tests/switch-state.sh <name>`, then `tit` in the PTY at 120 columns by 40 rows. The suite waits until two frames in sequence are equal, then sends the quit key | The screen rows, and after the exit, the output of `git status --porcelain=v2 --branch` and `git log --format=%H%x09%s` in the fixture | Pristine binary |
| `cli-01` to `cli-10` | The arguments of `tests/QC-coverage-matrix.md` rows CLI-01 to CLI-10 (for example `--version`, `--bogus`, a size below 70 by 20) | `stdout`, `stderr`, exit code | Pristine binary and the matrix row |
| `fuzzy-files-ascii`, `fuzzy-files-composed`, `fuzzy-files-decomposed`, `fuzzy-files-fullwidth` | State `unicode-names`, the files filter of `tit`, one query of each type. The keys come from the matrix rows that open the filter | Screen rows in order | Pristine binary |
| `fuzzy-timeline-ascii`, `fuzzy-timeline-composed` | State `unicode-names`, the timeline filter, one query | Screen rows in order | Pristine binary |

**Rules of a comparison.**

1. Hashes and dates: the suite replaces each commit hash and each date in the screen rows and the git output with one fixed token each. The fixture author and committer are fixed in `tests/switch-state.sh`.
2. `--version` prints the commit (`Source/Main.cpp:34`, `CAST_COMMIT`). The pristine binary has the commit of grand scheme Step 1, and each later build has a later commit. Thus the `--version` case is the one named difference in each comparison, as `cli-version` is in Stage 3 (`cast/PLAN-cast-juce-free.md:528`). Each other case is byte-equal.
3. A Debug binary prints the framework banner. The harness removes it from `stderr` only when the caller gives `--debug-banner`, as `cast/test` does (G4). The G6 comparison removes nothing.
4. The fuzzy cases compare the old classes of JUCE with the new classes of JAM. JUCE calls the C library: `towlower`, `iswupper`, `iswdigit`, `iswalpha`, `iswspace` (`juce_CharacterFunctions.cpp:40-111`). JAM uses the Unicode property tables (`jam_UnicodeProperty.cpp`). For non-ASCII characters the two can differ. Each difference is reported with both citations. ARCHITECT rules at G5.
5. The suite runs only `tit` (ruling 21, line 736). `eve`, `whatdbg` and `ling` have no case in this stage.
6. The suite of Part A runs two times on the pristine binary. The two runs are equal before the baseline is kept.

## Validation Gate

Each step is validated by CONDUCTOR before proceeding to the next — against
MANIFESTO.md (BLESSED), NAMES.md, ~/.carol/CODING.md, and the locked PLAN decisions
(no deviation, no scope drift). @Auditor runs ONCE — never per step — after ARCHITECT's
runtime report (or after the final code step and one verification build, under explicit `no gate`).

The gate counts per part. The eight points of grand scheme lines 703 to 712 also apply to each step. Point 8 (line 712) holds from Step 22. Before it, Step 13 repairs only the names of deleted modules (`cast/PLAN-cast-juce-free.md:35`), because G2 moves the tables after the sources (line 752).

**Builds of one part.** Two verification builds go before and after @Auditor. A failed build gives its slot back (CAROL.md, Build). These are the verification builds:

1. Part A: `cast test/cast/spell.md --debug` (the suite program).
2. Part B: `cast ../whatdbg/cast/spell.md --debug`. `whatdbg` links `jam_model_context_protocol` and `jam_data_structures`.
3. Parts C and D: `cast cast/spell.md --debug`.
4. Part E: `cast cast/spell.md --debug`, then G6 `cast cast/spell.md --no-sign`.

Before each build, CONDUCTOR reads the process list (`pgrep -lf cast`) and starts the build only when no other `cast` build runs (tool safety rule 5, line 745: *"One build at a time."*). The Stage 3 session regenerates the same `jam/generated/`.

CAROL.md gives other builds only with ARCHITECT's words `build permission granted`: the second run of the suite build in Part A, `caroline` in Debug after each JAM change (tool safety rule 3, line 743), and the G7 signed build on ARCHITECT's word.

## Steps

### Part A — Conformance suite

### Step 1: Correct the grand scheme and the tracker
**Scope:** `jam/PLAN-jam-clean-room-juce.md`, `jam/TODO-jam-clean-room-juce.md`.
**Action:** CONDUCTOR writes the 14 rows of "Corrections of the grand scheme", each with both citations. Write the part letters A to E into line 50 and tracker line 89. Write the two rows of Layer 5 into the census and the Extend table (gap rule item 3).
**Inventory:** Layer 5.
**Validation:** Each correction has two citations. No ruling text changes.

### Step 2: Fixture state `unicode-names`
**Scope:** `tests/switch-state.sh`.
**Action:** Add the state `unicode-names` in the form of the 34 states. The repository holds files whose names have composed characters, decomposed characters, fullwidth characters and ASCII only, and commits whose subjects have the same classes. Author and committer stay the fixed values of the script.
**Inventory:** Names row "Fixture state".
**Validation:** Two runs of the state give the same tree and the same commit hashes.

### Step 3: Suite program
**Scope:** `test/project-info.md`, `test/cast/spell.md`, `test/cast/cmake.cast`, `test/Source/Main.cpp`, `test/Source/Harness.h`, `test/Source/Harness.cpp` (all new).
**Action:**
1. Tables in the zero-JUCE form of `cast/test` and `whatdbg/cast/spell.md`. The modules are those that `jam::RunProcessor` needs (`jam_tui`, `jam_audio_devices` for its clock, `jam_events`).
2. `Main.cpp`: `class Application : public jam::ApplicationBase` in the form of `caroline/help/HelpFrames.cpp:21-69`. `initialise` makes the `Harness` from the arguments in the form of `cast/test/Source/Main.cpp:33-45`: binary path first, `--test-dir=`, `--record`, `--debug-banner`.
3. `Harness`: reads `test/cases.md`, makes the session folder and the separate `HOME` for each case, runs `tests/switch-state.sh` through `jam::ChildProcess`, and runs `tit` through `jam::RunProcessor::run`. It sends keys through the `Id::write` event and pulls frames through the `Id::vBlank` event (`jam_RunProcessor.cpp:273-286`). It reads the rows through `applyLines`. It writes or compares the baseline in `test/baseline/`. When the last case ends, it sets the return value and calls `quit()`.
4. Read `jam_RunProcessor.h:120-282` and `jam_RunProcessor.cpp` completely before the delegation, for the access of the events and of `Id::winsize`.
**Inventory:** Pattern rows "Suite that takes the binary path as the first argument" and "Application on `ApplicationBase`".
**Validation:** Zero `juce::` and zero Lua in `test/`. The harness holds no state outside the run of one case.

### Step 4: Cases and baseline
**Scope:** `test/cases.md`, `test/baseline/` (new).
**Action:**
1. Write the rows of the Tests table. Take the keys and the arguments from `tests/QC-coverage-matrix.md`.
2. Check the SHA-256 of `jam/cli-backup/tit` against `jam/cli-backup/SHA256SUMS`. Record the baseline from that binary. Run the suite two times on it.
**Inventory:** Tests table.
**Validation:** The two runs on the pristine binary are equal. Then stop: `Implementation complete. Waiting for ARCHITECT runtime report.`

### Part B — Private `Model::flush()`

### Step 5: `Model`
**Scope:** `jam/jam_data_structures/model/jam_Model.h`, `jam/jam_data_structures/model/jam_Model.cpp`, `jam/jam_audio_processors/utilities/jam_AudioModel.h`.
**Action:** Delete `stopAutoFlush()` first. Move `flush()` to `private:`. Add `Properties copyState();`: the body calls `flush()`, then returns `properties.createCopy()` (`jam_AudioModel.cpp:246-251`). `Model` has no state lock, because its tree belongs to the message thread. Change `setValue` (`jam_Model.cpp:118-121`): it calls `flush()` first, then `properties.setValue` (correction 2). Move the declaration of `AudioModel::flushParameterValuesToValueTree()` (`jam_AudioModel.h:119`) to the `private:` section (`:188`).
**Inventory:** Layer 5 row 1; Names row "State copy".
**Validation:** The compiler lists each caller of `Model::flush()`, `stopAutoFlush()` and `AudioModel::flushParameterValuesToValueTree()` outside its class. That list equals the rows of Steps 6 to 11. `eve` does not configure (Step 8), so its compile proof comes in Stage 8.

### Step 6: `RunProcessor`
**Scope:** `jam/jam_tui/processor/jam_RunProcessor.cpp`.
**Action:** Delete `terminalModel.flush();` at `:282`.
**Inventory:** Thread table, first row.
**Validation:** `handleAsyncUpdate` reads `Parameters` only (`:228-235`). The `TextEditor` reads the terminal tree through its listener (`jam_TextEditor.h:155-174`), which the timer of `Model` updates.

### Step 7: `ModelContextServer`
**Scope:** `jam/jam_model_context_protocol/server/jam_ModelContextServer.h`, `jam/jam_model_context_protocol/server/jam_ModelContextServer.cpp`.
**Action:** Delete the `Properties::Listener` base, `propertyChanged`, the `messages` member (`.h:533-534`), `messages.addListener (this)` (`.cpp:90`) and the destructor (`.cpp:93` and its declaration). The header declares `numMessagesAttachment` and `isOpenAttachment` with no initializer. The constructor initialises them in `jam_ModelContextServer.cpp`. The `numMessagesAttachment` callback applies the pending stdio data with the body of `jam_ModelContextServer.cpp:270-300`. The `isOpenAttachment` callback calls `onInputClosed()` when `PropertyConvert::toBool (value)` is false.
**Inventory:** Synthesis row "Consume the event payload".
**Validation:** No call of `flush()`. The callbacks act on the value that they receive. No callback body stays in the header. The compiler shows no other use of `messages`.

### Step 8: `eve`
**Scope:** `eve/Source/EVETerminalProcessor.h`, `eve/Source/EVETerminalProcessor.cpp`, `eve/Source/EVEProcessor.cpp`.
**Action:**
1. Delete `:26`, the flush at `:389`, and `flush();` at `:809`. Read `Id::syncOutput` from `terminalModel.getParameters()` at `:391`. Read the parameter layout of the terminal model first, for the slot of `Id::syncOutput`.
2. Replace `void flush()` (`.h:96`, `.cpp:68-73`) with `jam::Properties copyState()`, which takes `jam::MessageManagerLock` and returns `terminalModel.copyState()`.
3. In `getStateInformation` (`EVEProcessor.cpp:210-231`), the terminal child of the saved state is the result of `terminalProcessor.copyState()`. It replaces the child of `model.copyState()`.
**Inventory:** Thread table, row "Terminal state of `eve` at save".
**Validation:** `eve` cannot configure today (grand scheme line 742: *"`eve/CMakeLists.txt:266` names deleted `jam_plugin_bootstrap`"*). CONDUCTOR validates the change by a read. Stage 8 builds it.

### Step 9: `whatdbg`
**Scope:** `whatdbg/Source/ToolServer.cpp`, `whatdbg/Source/WHATDBGModel.cpp`.
**Action:** Delete `model.stopAutoFlush();` (`ToolServer.cpp:46`) and `stopAutoFlush();` (`WHATDBGModel.cpp:34`).
**Inventory:** Correction 6.
**Validation:** The timer of `Model` writes the flushed slots into the tree. `ToolServer::propertyChanged` acts only on `Id::numMessages` and `Id::isOpen` of a session row (`ToolServer.cpp:74-102`). CONDUCTOR reads the writers of those two properties before the delegation.

### Step 10: `ling` `Relay`
**Scope:** `ling/Source/Relay.h`, `ling/Source/Relay.cpp`.
**Action:** Replace the two `Model::ParameterAttachment` members (`Relay.h:280-284`) with two slots and two `Parameters::Attachment` members, in the form of `jam_ModelContextServer.h:572-598`. The `numMessages` callback holds the body of `Relay.cpp:160-169`. The `isOpen` callback calls `exit()` when the value is false (`:171-172`). `onBytesReady` (`:88-99`) stores into the two slots, as `jam_ModelContextServer.cpp:85-86` does. Delete the two `messages` branches of `valueTreePropertyChanged` (`:158-172`). The `juce::ValueTree::Listener` base, `model.state` and the other properties of the `messages` tree stay: Step 34 moves them (Call-site table).
**Inventory:** Pattern row "Parameter slot and its attachment, side by side".
**Validation:** `ling` does not build today: it uses an API that `jam::Model` no longer has (Absence row 4) and names `jam_subprocess` (`ling/project-info.md:166,178`). CONDUCTOR validates the change by a read. Stage 6 builds it.

### Step 11: `tit` writes
**Scope:** `Source/TITGitProcessor.cpp`.
**Action:** Change the five `storeValue` and `flush()` groups to `setValue`, as the Call-site table gives. Delete `addJob()` at `:1849`. Read the command run that follows each caller of `setDirectory` (Call-site row of `:1847-1849`).
**Inventory:** Pattern row "State change on the message thread".
**Validation:** Each changed write runs on the message thread, because `Properties::setValue` asserts the owner thread (`jam_Properties.cpp:1775`). Step 11 reads each call chain: `update()` from `TITProcessor.cpp:217,2124,2136,2189`, `run()` from `:252`, `cancel()` from `:713`, `setDirectory` from `TITGitProcessor.cpp:1840,1882`, and the history entry from the `Id::numRecords` event (`TITProcessor.cpp:1108`). The compile proof is the first build of Part C.

### Step 12: Compile corrections of Part B
**Scope:** The files of Steps 5 to 11, and each caller that the first verification build names.
**Action:** The first verification build gives the compiler errors. Correct each call. Add no helper.
**Inventory:** Call-site table rows of Part B.
**Validation:** `whatdbg` builds in Debug. Zero calls of `flush()` and `stopAutoFlush()` outside `jam_Model.cpp`. `DEBT-20261216T124200` is paid. Then stop for the runtime report of `whatdbg`.

### Part C — `tit` sources

### Step 13: Module rows and `TITProcessor`
**Scope:** `project-info.md`, `Source/TITProcessor.h`, `Source/TITProcessor.cpp`, `Source/Main.cpp`.
**Action:**
1. Change the module rows as the Call-site table gives.
2. In `TITProcessor`, change `juce::CommandID`, `juce::File`, `juce::Time`, `juce::SystemClipboard` and the `std::function` of `:724`.
3. In `Main.cpp`, change `juce::MemoryOutputStream`, and `#if JUCE_WINDOWS` at `:135` to `#if JAM_WINDOWS`.
**Inventory:** Type table.
**Validation:** `tit` configures. Zero `juce::` and zero `JUCE_` in the three source files, except the include line. Point 8 of the Validation Gate holds from Step 22 (Validation Gate).

### Step 14: `TITView`
**Scope:** `Source/TITView.h`, `Source/TITView.cpp`.
**Action:** Change the base to `jam::CommandTarget` and its four members. Change `juce::File`, `juce::Time`, `juce::Justification`, `juce::Rectangle`. `fileChanged` takes `const jam::File&`.
**Inventory:** API row "Commands".
**Validation:** The view holds no state (MANIFESTO S). The tracker line of `DEBT-20261210T105612` loses `tit`.

### Step 15: `TITGitProcessor` and `ConfigModel`
**Scope:** `Source/TITGitProcessor.h`, `Source/TITGitProcessor.cpp`, `Source/ConfigModel.h`, `Source/ConfigModel.cpp`.
**Action:** Change `juce::File`, `juce::Time`, `juce::WaitableEvent`, `juce::SystemStats`, `juce::juce_wchar`, `juce::CharacterFunctions`, `std::vector` and `std::function`, as the Call-site and Storage tables give. Each text write that passes `lineEnding` uses the two-argument overload of Stage 3.
**Inventory:** Type table; Storage table.
**Validation:** Zero `juce::` and zero `std::vector` in the four files, except the include line. Each use of `lineEnding` goes to a two-argument write.

### Step 16: `TITStyle`, `Logo`, `BannerView`
**Scope:** `Source/TITStyle.{h,cpp}`, `Source/Logo.{h,cpp}`, `Source/BannerView.{h,cpp}`.
**Action:** Change `Rectangle`, `Colour`, `Image`, `SoftwareImageType`, `Graphics` and `RectanglePlacement`. Read the constructor of `jam::Image` and `Drawable::drawWithin` first.
**Inventory:** Type table.
**Validation:** The banner rows of the cases equal the baseline.

### Step 17: Panes and views
**Scope:** `Source/TimelinePane.{h,cpp}`, `Source/MenuView.cpp`, `Source/RebaseView.cpp`, `Source/ViewerPane.cpp`, `Source/Separator.cpp`, `Source/BranchView.cpp`, `Source/ConflictView.cpp`.
**Action:** Change `Colours::transparentBlack`, `Justification`, `Rectangle`, `PopupMenu::Item` and `std::vector`. Read the `StyleSheet::draw` overloads first, for the menu item.
**Inventory:** Type table; Storage table.
**Validation:** Zero `juce::` in the code lines of these files.

### Step 18: Compile corrections of Part C
**Scope:** The files of Steps 13 to 17, and each `Source/` file that the first verification build names.
**Action:** Correct each call against the JAM type. A file with an error moves to its JAM types completely. Add no conversion helper.
**Inventory:** The bridges (`jam_File.h:612,617`, `jam_Colour.h:43-46`).
**Validation:** Part C stays at 36 files or fewer. The Debug binary passes the suite, with the banner rule. The five call sites of Step 11 compile. Then stop for the runtime report.

### Part D — `jam_fuzzy`

### Step 19: `UnicodeProperty::isLetter`
**Scope:** `jam/jam_core/text/jam_UnicodeProperty.h`, `jam/jam_core/text/jam_UnicodeProperty.cpp`.
**Action:** Add `static bool isLetter (char32_t) noexcept` on the alphabetic property table, beside `isLetterOrDigit`.
**Inventory:** Layer 5 row 2.
**Validation:** One table read. No second table.

### Step 20: `jam_fuzzy` finder
**Scope:** `jam/jam_fuzzy/finder/jam_BonusMatrix.h`, `jam_FuzzyAlgo.cpp`, `jam_FuzzyAlgoMatch.cpp`, `jam_FuzzyAlgoMatch2.cpp`, `jam_FuzzyAlgoV1.cpp`, `jam_FuzzyAlgoV2.cpp`, `jam_FuzzyAlgoV2b.cpp`, `jam_FuzzyNormalize.cpp`, `jam_FuzzyPattern.cpp`, `jam_FuzzyPatternMatch.cpp`, `jam_FuzzyScoring.cpp`.
**Action:** Replace the JUCE character types and functions as the Call-site table gives. `classifyNonAscii` becomes one lookup.
**Inventory:** Table P4; Type table row of `jam_fuzzy`.
**Validation:** Zero `juce::` in the 11 files.

### Step 21: `jam_fuzzy` search
**Scope:** `jam/jam_fuzzy/search/jam_Search.cpp`.
**Action:** Replace its `juce::` lines with the JAM types of Step 20.
**Inventory:** Type table.
**Validation:** Zero `juce::` code lines in `jam/jam_fuzzy`. The fuzzy cases equal the baseline, or each difference is reported under rule 4 of the comparison. Then stop for the runtime report.

### Part E — Tables, framework header, cutover

### Step 22: Tables and template
**Scope:** `project-info.md`, `cast/spell.md`, `cast/cmake.cast`, `cast/source.cast`.
**Action:** Delete `jucePath`, `juceTargetFunction`, `juceVersion`, `precompiledHeader`, `## juce module`, `## program module`, the JUCE macros, `@juce`, `patched-juce` and the patch rows. Write the module tables of Step 4.1 (`## modules`, `## help modules`, `## user modules` only when needed) in the form of `whatdbg/project-info.md`. `cast/spell.md` takes the rows of `whatdbg/cast/spell.md:72,115,119,171`. `cast/cmake.cast` takes the form of `whatdbg/cast/cmake.cast`. `cast/source.cast:2` becomes `#include <:::header:::>`.
**Inventory:** Pattern rows "Zero-JUCE project tables" and "Zero-JUCE manifest rows and framework header".
**Validation:** Validation Gate point 8. No `juce` text in the four files.

### Step 23: Includes, leak macros, help program
**Scope:** The 24 headers of `Source/`, `Source/Main.cpp`, `help/HelpFrames.cpp`.
**Action:** `#include <JuceHeader.h>` becomes `#include <jam.h>`. `JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR` becomes `JAM_DECLARE_NON_COPYABLE`. `jassert` becomes `EXPECT`. `help/HelpFrames.cpp` takes the form of `caroline/help/HelpFrames.cpp:1-69`.
**Inventory:** Type table rows of the leak macro and of the help program.
**Validation:** G3: zero `juce::`, `JUCE_` and `JuceHeader.h` in `Source/`, `help/`, `cast/`, `project-info.md` and the generated `CMakeLists.txt`. No STL container that owns memory, no `std::string`.

### Step 24: Conformance and cutover (grand scheme Step 28)
**Scope:** None. This step runs the gates.
**Action:** G4: Debug build and suite. G5: ARCHITECT's runtime report, then @Auditor. G6: `--no-sign` Release, suite byte-equal to G1 with zero stripping. G7: sign and install on ARCHITECT's word. G8: suite on the installed path. ARCHITECT marks the rows of `tests/QC-coverage-matrix.md` that need an eye.
**Inventory:** Canary gate, lines 747-759.
**Validation:** 35 states, the CLI cases and the fuzzy cases equal the baseline. `LeakDetector` reports zero leaks.

## Audit slices

Each slice has 6 files or fewer. A file that `cast` writes does not count. The baseline files are data that the pristine binary writes, and do not count.

| Part | Slices |
|---|---|
| A | 1: `test/Source/{Main.cpp,Harness.h,Harness.cpp}`, `test/project-info.md`, `test/cast/{spell.md,cmake.cast}` (6). 2: `test/cases.md`, `tests/switch-state.sh` (2) |
| B | 1: `jam_Model.{h,cpp}`, `jam_AudioModel.h`, `jam_RunProcessor.cpp`, `jam_ModelContextServer.{h,cpp}` (6). 2: `EVETerminalProcessor.{h,cpp}`, `EVEProcessor.cpp`, `ToolServer.cpp`, `WHATDBGModel.cpp` (5). 3: `Relay.{h,cpp}`, `TITGitProcessor.cpp` (3) |
| C | 1: `TITProcessor.{h,cpp}`, `TITView.{h,cpp}`, `Main.cpp`, `project-info.md` (6). 2: `TITGitProcessor.{h,cpp}`, `ConfigModel.{h,cpp}` (4). 3: `TITStyle.{h,cpp}`, `Logo.{h,cpp}`, `BannerView.{h,cpp}` (6). 4: `TimelinePane.{h,cpp}`, `MenuView.cpp`, `RebaseView.cpp`, `ViewerPane.cpp`, `Separator.cpp` (6). 5: `BranchView.cpp`, `ConflictView.cpp` (2) |
| D | 1: `jam_UnicodeProperty.{h,cpp}`, `jam_FuzzyScoring.cpp`, `jam_FuzzyPattern.cpp`, `jam_FuzzyNormalize.cpp`, `jam_BonusMatrix.h` (6). 2: `jam_FuzzyAlgo.cpp`, `jam_FuzzyAlgoMatch.cpp`, `jam_FuzzyAlgoMatch2.cpp`, `jam_FuzzyAlgoV1.cpp`, `jam_FuzzyAlgoV2.cpp`, `jam_FuzzyAlgoV2b.cpp` (6). 3: `jam_FuzzyPatternMatch.cpp`, `jam_Search.cpp` (2) |
| E | 1: `project-info.md`, `cast/{spell.md,cmake.cast,source.cast}`, `help/HelpFrames.cpp`, `Source/Main.cpp` (6). 2 to 5: the 24 headers, 6 in each slice |

The post-audit Housekeeper doxygen pass of each part rewords the doc prose that names JUCE or `flush()`: `jam_Model.h:13,28` (Part B), `MenuView.h:31,78`, `RebaseView.h:28,100`, `TimelinePane.h:12,35` (Part C). G3 then finds no `juce::` in that prose.

## Rollback

1. Parts A to D do not install a binary. The installed `tit` stays the pristine JUCE binary until G7. A failed part changes no tool.
2. A red G8 copies `jam/cli-backup/tit` back to `~/.local/bin/tit` and opens the stage again. Check its SHA-256 first.
3. Part B changes JAM files that the parallel Stage 3 session also compiles (`jam_RunProcessor.cpp`, `jam_Model.{h,cpp}`). A compile error in `cast` from Part B is corrected in Part B, from the working tree.
4. Repair damaged files from the working tree (CAROL.md, Git). No step proposes a recovery from a commit.

## Tracker lines

| Part | Lines of `jam/TODO-jam-clean-room-juce.md` |
|---|---|
| A | 89 (letters A to E), 138 to 142 (Step 26), 240 (suite) |
| B | 183 (Step 52 keeps the `friend` item), 293 (`jam_tui` loses its `flush()` caller), 382 (`DEBT-20261216T124200` paid), 408 (R16 paid) |
| C | 89, 141 (Step 27, sources), 240 (`juce::` count), 381 (`tit` leaves `DEBT-20261210T105612`) |
| D | 89, 138 (Step 11), 265 (`jam_fuzzy` count 0) |
| E | 89, 141, 142 (Step 28), 240 (count 0, installed binary) |

Windows stays open on the tracker for each part, with its exact open items, until a Windows host builds and runs the suite.

## BLESSED Alignment

- **B:** `Model` owns its flush and its timer. No caller drives the machinery of `Model`.
- **L:** `classifyNonAscii` becomes a lookup. No object is split by line count. No clock type is added for a future need.
- **E (Explicit):** Each command target returns its values. No out-parameter remains in `TITView`.
- **S (SSOT):** One copy path for state (`copyState`). One letter test (`UnicodeProperty::isLetter`).
- **S (Stateless):** `setValue` writes the Model. The manual `flush()` calls go.
- **E (Encapsulation):** `Model::flush()` and `AudioModel::flushParameterValuesToValueTree()` are private, as in JUCE. Each attachment callback acts on the value that it receives.
- **D:** Two runs of the suite on the pristine binary are equal before each comparison.

## Risks / Open Questions

None. Facts that set the validation of some steps:

1. `eve` and `ling` do not configure today (Steps 8 and 10). Their changes are validated by a read. Stages 8 and 6 build them.
2. `tit` builds only after Step 13. Step 11 compiles in Part C.
3. The builds that need the words `build permission granted` are in "Validation Gate".
4. Part C uses the `lineEnding` overloads of `File` from Stage 3 (`cast/PLAN-cast-juce-free.md:162`). Part C starts after those overloads exist.
5. `AudioModel::flushParameterValuesToValueTree()` becomes private in Step 5. The JAM doxygen XML lists no caller outside `AudioModel` (`jam/docs/xml/classjam_1_1AudioModel.xml:436`). `eve` does not configure, so its compile proof comes in Stage 8.
