# Project Info

## index

| alias        | symbol                                |
| ------------ | ------------------------------------- |
| @char        | const char* const                     |
| @module-path | ${CMAKE_CURRENT_SOURCE_DIR}/../../jam |
| @source      | ${CMAKE_CURRENT_SOURCE_DIR}/Source    |

## project info

```
@brief Project metadata for the zero-JUCE tit test harness.
```

| name             | type  | value                                            | format    | description                |
| ---------------- | ----- | ------------------------------------------------ | --------- | -------------------------- |
| projectName      | @char | tit_test                                         | toLiteral | Test harness product name. |
| versionString    | @char | 0.0.1                                            | toLiteral | Product version string.    |
| companyName      | @char | JRENG                                            | toLiteral | Company name.              |
| legalCompanyName | @char | Jubilant Research of Eclectic Novelty Generation | toLiteral | Full legal company name.   |

## cmake

| key                | value                                   | description                     |
| ------------------ | --------------------------------------- | ------------------------------- |
| projectDescription | tit conformance test harness            | Project description             |
| targetName         | tit_test                                | CMake target name               |
| productName        | tit_test                                | Executable output name          |
| minimumVersion     | 3.25                                    | CMake minimum version           |
| cxxStandard        | 17                                      | C++ language standard           |
| deploymentTarget   | 11.0                                    | Minimum macOS deployment target |
| architecture       | ${CAST_HOST_PROCESSOR}                  | macOS architectures             |
| msvcRuntime        | `MultiThreaded$<$<CONFIG:Debug>:Debug>` | MSVC runtime library            |
| modulePath         | @module-path                            | User module root                |

## modules

| root         | name                  | dependencies                                                                                                                | description                                                                                      |
| ------------ | --------------------- | --------------------------------------------------------------------------------------------------------------------------- | ------------------------------------------------------------------------------------------------ |
| @module-path | jam_core              | Threads::Threads                                                                                                            | JAM Core                                                                                         |
| @module-path | jam_events            | jam_core                                                                                                                    | Event loop, Timer, AsyncUpdater, ApplicationBase                                                 |
| @module-path | jam_data_structures   | jam_core jam_events                                                                                                         | Properties, Model, Parameters                                                                    |
| @module-path | jam_document          | jam_core                                                                                                                    | Universal line break and reflow (UAX #14)                                                        |
| @module-path | jam_web               | jam_core                                                                                                                    | HTML authored-subset and CSS Syntax Level 3 subset tokenizers and parsers                        |
| @module-path | jam_markdown          | jam_core jam_document jam_web                                                                                               | Clean-room native CommonMark + GFM markdown parsing and rendering                                |
| @module-path | jam_style             | jam_core                                                                                                                    | JAM Style — colour, font, icon and metric ids                                                    |
| @module-path | jam_graphics          | jam_core jam_data_structures jam_events jam_style                                                                           | Graphics utilities, blur, shadows, colours, fonts, mesh                                          |
| @module-path | jam_gui_basics        | jam_core jam_events jam_graphics jam_data_structures jam_style jam_document                                                 | GUI foundation — Component, Window, widgets and style                                            |
| @module-path | jam_mermaid_diagram   | jam_core jam_document jam_web                                                                                               | Clean-room native mermaid diagram parsing over jam::Document producing the semantic Element tree |
| @module-path | jam_markdown_graphics | jam_core jam_document jam_graphics jam_gui_basics jam_markdown jam_mermaid_diagram jam_style jam_terminal                   | Markdown and mermaid materialisation, layout and view component                                  |
| @module-path | jam_terminal          | jam_core jam_events jam_data_structures                                                                                     | Terminal emulator core, PTY, reflow buffer                                                       |
| @module-path | jam_audio_basics      | jam_core                                                                                                                    | Clean-room audio buffers, MIDI, decibels, and load measurement                                   |
| @module-path | jam_audio_devices     | jam_core jam_events jam_data_structures jam_audio_basics                                                                    | VirtualDevice clock for RunProcessor                                                             |
| @module-path | jam_tui               | jam_core jam_events jam_graphics jam_style jam_markdown jam_markdown_graphics jam_gui_basics jam_terminal jam_audio_devices | Terminal user interface components and RunProcessor                                              |

## source glob

| path    | extension |
| ------- | --------- |
| @source | cpp       |
| @source | h         |

## macro

+------------------+---------------------------------------------------+-------------------------------------------------+
| name             | value                                             | description                                     |
+==================+===================================================+=================================================+
| win32LeanAndMean | `$<$<PLATFORM_ID:Windows>:WIN32_LEAN_AND_MEAN=1>` | Exclude rarely used Windows headers             |
| nominmax         | `$<$<PLATFORM_ID:Windows>:NOMINMAX=1>`            | No Windows min/max macros                       |
| win32Ie          | `$<$<PLATFORM_ID:Windows>:_WIN32_IE=0x0A00>`      | Windows IE platform version                     |
| haveFreetype     | HAVE_FREETYPE                                     | FreeType font backend, consumed by jam_graphics |
| haveUnistdH      | `$<$<NOT:$<PLATFORM_ID:Windows>>:HAVE_UNISTD_H>`  | POSIX unistd.h present, non-Windows             |
| debugConfig      | `$<$<CONFIG:Debug>:DEBUG=1;_DEBUG=1>`             | Enable JAM_DEBUG in Debug builds                |
| releaseConfig    | `$<$<NOT:$<CONFIG:Debug>>:NDEBUG=1>`              | Disable assertions in Release builds            |
+------------------+---------------------------------------------------+-------------------------------------------------+

## toolchain

| argument | command | flag                                              |
| -------- | ------- | ------------------------------------------------- |
| debug    | cast    | ../../jam/cast/spell.md                           |
| debug    | cmake   | -B Builds/Debug -G Ninja -DCMAKE_BUILD_TYPE=Debug |
| debug    | cmake   | --build Builds/Debug                              |
