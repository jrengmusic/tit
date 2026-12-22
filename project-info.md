# Project Info

## index

+--------------+----------------------------------------------+
| alias        | symbol                                       |
+==============+==============================================+
| @char        | const char* const                            |
| @module-path | ${CMAKE_CURRENT_SOURCE_DIR}/../jam           |
| @source      | ${CMAKE_CURRENT_SOURCE_DIR}/Source           |
| @generated   | ${CMAKE_CURRENT_SOURCE_DIR}/Source/generated |
+--------------+----------------------------------------------+

## root

+------+--------------+--------------------+
| name | value        | description        |
+======+==============+====================+
| jam  | @module-path | JAM framework root |
+------+--------------+--------------------+

## project info

```
@brief Project metadata — the ProjectInfo namespace, generated.

Every field is a complete literal; nothing downstream derives, concatenates, or restates a value.
```

+------------------+-------+--------------------------------------------------+-----------+----------------------------+
| name             | type  | value                                            | format    | description                |
+==================+=======+==================================================+===========+============================+
| projectName      | @char | tit                                              | toLiteral | Terminal Interface for git |
| companyName      | @char | JRENG                                            | toLiteral | Company name.              |
| legalCompanyName | @char | Jubilant Research of Eclectic Novelty Generation | toLiteral | Full legal company name.   |
| versionString    | @char | 0.0.1                                            | toLiteral | Product version string.    |
| productWebsite   | @char | `https://jrengmusic.com`                         |           | Product website URL.       |
| companyEmail     | @char | info@jrengmusic.com                              | toLiteral | Company contact email.     |
+------------------+-------+--------------------------------------------------+-----------+----------------------------+

## cmake

+-----------------------------+----------------------------------------------------------------------+-------------------------------------+
| key                         | value                                                                | description                         |
+=============================+======================================================================+=====================================+
| projectDescription          | Terminal Interface for git                                           | Project description, single line    |
+-----------------------------+----------------------------------------------------------------------+-------------------------------------+
| minimumVersion              | 3.25                                                                 | CMake minimum version               |
+-----------------------------+----------------------------------------------------------------------+-------------------------------------+
| cxxStandard                 | 17                                                                   | C++ language standard               |
+-----------------------------+----------------------------------------------------------------------+-------------------------------------+
| deploymentTarget            | `11.0`                                                               | Minimum macOS deployment target     |
+-----------------------------+----------------------------------------------------------------------+-------------------------------------+
| architecture                | x86_64;arm64                                                         | macOS architectures                 |
+-----------------------------+----------------------------------------------------------------------+-------------------------------------+
| msvcRuntime                 | `MultiThreaded$<$<CONFIG:Debug>:Debug>`                              | MSVC runtime library selection      |
+-----------------------------+----------------------------------------------------------------------+-------------------------------------+
| modulePath                  | @module-path                                                         | User module root                    |
+-----------------------------+----------------------------------------------------------------------+-------------------------------------+
| installDirectory            | $<IF:$<PLATFORM_ID:Windows>,$ENV{USERPROFILE},$ENV{HOME}>/.local/bin | Installed binary directory          |
+-----------------------------+----------------------------------------------------------------------+-------------------------------------+
| bundleIdentifier            | com.jrengmusic.tit                                                   | Bundle identifier                   |
+-----------------------------+----------------------------------------------------------------------+-------------------------------------+
| targetName                  | tit                                                                  | CMake target name                   |
+-----------------------------+----------------------------------------------------------------------+-------------------------------------+
| productName                 | tit                                                                  | Product name                        |
+-----------------------------+----------------------------------------------------------------------+-------------------------------------+
| buildVersion                | 0.0.1                                                                | Build version                       |
+-----------------------------+----------------------------------------------------------------------+-------------------------------------+
| interproceduralOptimization | ON                                                                   | CMAKE_INTERPROCEDURAL_OPTIMIZATION  |
+-----------------------------+----------------------------------------------------------------------+-------------------------------------+
| compileJobMemory            | 1280                                                                 | Compile pool RAM per job, MiB       |
+-----------------------------+----------------------------------------------------------------------+-------------------------------------+
| repository                  | jrengmusic/tit                                                       | GitHub repository of the release    |
+-----------------------------+----------------------------------------------------------------------+-------------------------------------+
| installerResourceDirectory  | ${CMAKE_SOURCE_DIR}/cast/installer/resources                         | Installer artwork directory         |
+-----------------------------+----------------------------------------------------------------------+-------------------------------------+
| installDirectoryWindows     | $PROFILE\\.local\\bin                                                | Windows installer default directory |
+-----------------------------+----------------------------------------------------------------------+-------------------------------------+

## modules

+--------------+-----------------------+-----------------------------------------------------------------------------------------------------------+--------------------------------------------------------------------------------------------------+
| root         | name                  | dependencies                                                                                              | description                                                                                      |
+==============+=======================+===========================================================================================================+==================================================================================================+
| @module-path | jam_core              | Threads::Threads                                                                                          | JAM Core                                                                                         |
| @module-path | jam_events            | jam_core                                                                                                  | Clean-room MessageManager, Timer, MessageUpdater, ChangeBroadcaster, and IPC                     |
| @module-path | jam_document          | jam_core                                                                                                  | Universal line break and reflow (UAX #14)                                                        |
| @module-path | jam_web               | jam_core                                                                                                  | HTML authored-subset and CSS Syntax Level 3 subset tokenizers and parsers                        |
| @module-path | jam_markdown          | jam_core jam_document jam_web                                                                             | Clean-room native CommonMark + GFM markdown parsing and rendering                                |
| @module-path | jam_style             | jam_core                                                                                                  | JAM Style — colour, font, icon and metric ids                                                    |
| @module-path | jam_data_structures   | jam_core jam_events                                                                                       | Properties tree, lock-free Parameters, and the Model over both                                   |
| @module-path | jam_graphics          | jam_core jam_data_structures jam_events jam_style                                                         | Graphics utilities, blur, shadows, colours, fonts, mesh                                          |
| @module-path | jam_gui_basics        | jam_core jam_events jam_graphics jam_data_structures jam_style jam_document                               | GUI foundation — Component, Window, widgets and style                                            |
| @module-path | jam_mermaid_diagram   | jam_core jam_document jam_web                                                                             | Clean-room native mermaid diagram parsing over jam::Document producing the semantic Element tree |
| @module-path | jam_terminal          | jam_core jam_events jam_data_structures                                                                   | VT read-side engine, TTY, protocol vocabulary, keyboard encoding                                 |
| @module-path | jam_markdown_graphics | jam_core jam_document jam_graphics jam_gui_basics jam_markdown jam_mermaid_diagram jam_style jam_terminal | Markdown and mermaid materialisation, layout and view component                                  |
| @module-path | jam_audio_basics      | jam_core                                                                                                  | Clean-room audio buffers, MIDI, decibels, and load measurement                                   |
| @module-path | jam_audio_devices     | jam_core jam_events jam_data_structures jam_audio_basics                                                  | JAM Audio Device Abstractions                                                                    |
| @module-path | jam_tui               | jam_core jam_events jam_graphics jam_style jam_markdown jam_markdown_graphics jam_gui_basics jam_terminal | Terminal user interface components, painted through the terminal graphics context                |
| @module-path | jam_fuzzy             | jam_core                                                                                                  | Fuzzy search (Levenshtein) and fzf-algorithm matching engine                                     |
| @module-path | jam_syntax_tree       | jam_core                                                                                                  | Programming-language tokenizers and parsers over jam::Document                                   |
+--------------+-----------------------+-----------------------------------------------------------------------------------------------------------+--------------------------------------------------------------------------------------------------+

## source glob

+---------+-----------+-------------------------------------+
| path    | extension | description                         |
+=========+===========+=====================================+
| @source | cpp       | Source .cpp files                   |
| @source | h         | Source headers, including generated |
+---------+-----------+-------------------------------------+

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

## include

+-----------+------------+-------------------+
| name      | value      | description       |
+===========+============+===================+
| generated | @generated | Generated headers |
+-----------+------------+-------------------+

## help

+------------+-------------------------------+------------------------------------+
| name       | value                         | description                        |
+============+===============================+====================================+
| help       | Source/HELP.md                | Help document source               |
| styleSheet | ../jam/jam_tui/page/style.css | Stylesheet, embedded as BinaryData |
+------------+-------------------------------+------------------------------------+

## binary

+-------------+--------------------------------+------------------------------------------------+
| name        | value                          | description                                    |
+=============+================================+================================================+
| styleSheet  | Source/style.css               | Stylesheet, embedded as BinaryData             |
| menu        | Source/menu.md                 | Menu texts, embedded as BinaryData             |
| settings    | Source/settings.md             | Default preferences, embedded as BinaryData    |
| theme       | Source/theme.md                | Default theme header, embedded as BinaryData   |
| gitIgnore   | Source/gitignore               | Default .gitignore, embedded as BinaryData     |
| logo        | Assets/tit_logo.svg            | TIT logo, embedded as BinaryData               |
| parameters  | Source/parameters.md           | Model parameters, embedded as BinaryData       |
| panelLayout | Source/layout/PanelLayout.html | Panel layout, embedded as BinaryData           |
| viewLayout  | Source/layout/ViewLayout.html  | View layout, embedded as BinaryData            |
| scrollbar   | Assets/scrollbar.svg           | Default flex scrollbar, embedded as BinaryData |
+-------------+--------------------------------+------------------------------------------------+

## help binary

+------+--------------------+----------------------------------+
| name | value              | description                      |
+======+====================+==================================+
| help | ${CAST_HELP_FILES} | Help documents BinaryData inputs |
+------+--------------------+----------------------------------+

## app binary

+--------+------------------------------------------+------------------------------------+
| name   | value                                    | description                        |
+========+==========================================+====================================+
| binary | ${CAST_FRAME_FILES} ${CAST_BINARY_FILES} | Application BinaryData input files |
+--------+------------------------------------------+------------------------------------+

## toolchain

+----------+---------+----------------------------------------------------------------------------+
| argument | command | flag                                                                       |
+==========+=========+============================================================================+
|          | cast    | ../jam/cast/spell.md                                                       |
+----------+---------+----------------------------------------------------------------------------+
|          | cmake   | -S . -B Builds/Release -G Ninja -DCMAKE_BUILD_TYPE=Release -DCAST_SIGN=ON  |
+----------+---------+----------------------------------------------------------------------------+
|          | ninja   | -C Builds/Release                                                          |
+----------+---------+----------------------------------------------------------------------------+
|          | cmake   | -P gh.cmake                                                                |
+----------+---------+----------------------------------------------------------------------------+
| debug    | cast    | ../jam/cast/spell.md                                                       |
+----------+---------+----------------------------------------------------------------------------+
| debug    | cmake   | -S . -B Builds/Debug -G Ninja -DCMAKE_BUILD_TYPE=Debug                     |
+----------+---------+----------------------------------------------------------------------------+
| debug    | ninja   | -C Builds/Debug                                                            |
+----------+---------+----------------------------------------------------------------------------+
| no-sign  | cast    | ../jam/cast/spell.md                                                       |
+----------+---------+----------------------------------------------------------------------------+
| no-sign  | cmake   | -S . -B Builds/Release -G Ninja -DCMAKE_BUILD_TYPE=Release -DCAST_SIGN=OFF |
+----------+---------+----------------------------------------------------------------------------+
| no-sign  | ninja   | -C Builds/Release                                                          |
+----------+---------+----------------------------------------------------------------------------+

## pack

+----------+------------+------------+-----------------------------------+
| name     | mac        | win        | description                       |
+==========+============+============+===================================+
| folder   | ../Release | ../Release | Archive folder                    |
| format   | pkg        | exe        | Archive format                    |
| platform | macOS      | Windows    | Platform word in the archive name |
+----------+------------+------------+-----------------------------------+

## release notes

+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
| note                                                                                                                                                                                        |
+=============================================================================================================================================================================================+
| Release lane: a signed macOS pkg and Windows x64 and arm64 installers, uploaded to the GitHub release.                                                                                      |
+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
| First C++ release: JAM replaces Go, Bubble Tea, and Lip Gloss. The binary is tit. The Go tit and its .toml files keep working.                                                              |
+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
| **State** -- the state of the repository decides the menu. An action that git would reject is not in the menu.                                                                              |
+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
| **Menus and keys** -- one menu for each operation state. Every key is a row of ~/.config/tit/settings.md.                                                                                   |
+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
| **History** -- one browser: the commits, the files of a commit, the diff of a file. Search, function history, incoming and outgoing commits, and working tree changes use the same browser. |
+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
| **Protocols** -- dirty operations, the conflict resolver, time travel, pin, the branch picker, and three rebase actions that never need a force push.                                       |
+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
| **Setup** -- the SSH wizard, init, clone, remotes, preferences, auto-update, themes, and Git LFS.                                                                                           |
+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
| **Banner** -- the TIT logo in tit --help and beside the menu.                                                                                                                               |
+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+

## release

+-------------------------+--------------------------------+----------------+------------+--------+------------------------------------------------------------------------------+
| name                    | mac                            | win            | clangCl    | stage  | description                                                                  |
+=========================+================================+================+============+========+==============================================================================+
| shadow                  | -Wno-shadow                    | /wd4456        |            |        | Lambda captures / declarations may shadow intentionally                      |
+-------------------------+--------------------------------+----------------+------------+--------+------------------------------------------------------------------------------+
| unusedParameter         | -Wno-unused-parameter          | /wd4100        |            |        | Debug/template code may not use all parameters                               |
+-------------------------+--------------------------------+----------------+------------+--------+------------------------------------------------------------------------------+
| floatEqual              | -Wno-float-equal               |                |            |        | Exact float comparisons                                                      |
+-------------------------+--------------------------------+----------------+------------+--------+------------------------------------------------------------------------------+
| signConversion          | -Wno-sign-conversion           |                |            |        | Array indexing, safe in this context                                         |
+-------------------------+--------------------------------+----------------+------------+--------+------------------------------------------------------------------------------+
| switchEnum              | -Wno-switch-enum               |                |            |        | Enum switches may omit unhandled values                                      |
+-------------------------+--------------------------------+----------------+------------+--------+------------------------------------------------------------------------------+
| floatToDoubleConversion | -Wno-implicit-float-conversion | /wd4244        |            |        | Conversions between float and double                                         |
+-------------------------+--------------------------------+----------------+------------+--------+------------------------------------------------------------------------------+
| permissiveMinus         |                                | /permissive-   |            |        | Standards conformance matching clang — Function::Map identity-cast deduction |
|                         |                                |                |            |        | needs it                                                                     |
+-------------------------+--------------------------------+----------------+------------+--------+------------------------------------------------------------------------------+
| rvalueCast              |                                | /Zc:rvalueCast |            |        | Off by default, not implied by /permissive- — needed for correct T deduction |
+-------------------------+--------------------------------+----------------+------------+--------+------------------------------------------------------------------------------+
| warningLevel4           |                                | /W4            |            |        | Warning level 4                                                              |
+-------------------------+--------------------------------+----------------+------------+--------+------------------------------------------------------------------------------+
| fullPathInPdb           |                                | /FC            |            |        | Full path in PDB, required for debugger source-line resolution               |
+-------------------------+--------------------------------+----------------+------------+--------+------------------------------------------------------------------------------+
| optimization            | -O3                            | /O2            | /clang:-O3 |        | Full optimization                                                            |
+-------------------------+--------------------------------+----------------+------------+--------+------------------------------------------------------------------------------+
| linkTimeOptimization    | -flto=thin                     | /GL            |            |        | Link-time optimization codegen                                               |
+-------------------------+--------------------------------+----------------+------------+--------+------------------------------------------------------------------------------+
| linkTimeCodegen         |                                | /LTCG          |            | linker | MSVC whole-program link-time codegen                                         |
+-------------------------+--------------------------------+----------------+------------+--------+------------------------------------------------------------------------------+
| deadCodeStripping       | -dead_strip                    | /OPT:REF       |            | linker | Strip unreferenced functions and data                                        |
+-------------------------+--------------------------------+----------------+------------+--------+------------------------------------------------------------------------------+
| deadDylibStripping      | -Wl,-dead_strip_dylibs         |                |            | linker | Drop the libraries that no live code references.                             |
+-------------------------+--------------------------------+----------------+------------+--------+------------------------------------------------------------------------------+
| exportedSymbols         | -Wl,-exported_symbol,_main     |                |            | linker | Export the entry point only.                                                 |
+-------------------------+--------------------------------+----------------+------------+--------+------------------------------------------------------------------------------+
| identicalCodeFolding    |                                | /OPT:ICF       |            | linker | Fold identical COMDATs                                                       |
+-------------------------+--------------------------------+----------------+------------+--------+------------------------------------------------------------------------------+

## debug

+-------------------------+--------------------------------+----------------+---------+-------+------------------------------------------------------------------------------+
| name                    | mac                            | win            | clangCl | stage | description                                                                  |
+=========================+================================+================+=========+=======+==============================================================================+
| shadow                  | -Wno-shadow                    | /wd4456        |         |       | Lambda captures / declarations may shadow intentionally                      |
+-------------------------+--------------------------------+----------------+---------+-------+------------------------------------------------------------------------------+
| unusedParameter         | -Wno-unused-parameter          | /wd4100        |         |       | Debug/template code may not use all parameters                               |
+-------------------------+--------------------------------+----------------+---------+-------+------------------------------------------------------------------------------+
| floatEqual              | -Wno-float-equal               |                |         |       | Exact float comparisons                                                      |
+-------------------------+--------------------------------+----------------+---------+-------+------------------------------------------------------------------------------+
| signConversion          | -Wno-sign-conversion           |                |         |       | Array indexing, safe in this context                                         |
+-------------------------+--------------------------------+----------------+---------+-------+------------------------------------------------------------------------------+
| switchEnum              | -Wno-switch-enum               |                |         |       | Enum switches may omit unhandled values                                      |
+-------------------------+--------------------------------+----------------+---------+-------+------------------------------------------------------------------------------+
| floatToDoubleConversion | -Wno-implicit-float-conversion | /wd4244        |         |       | Conversions between float and double                                         |
+-------------------------+--------------------------------+----------------+---------+-------+------------------------------------------------------------------------------+
| permissiveMinus         |                                | /permissive-   |         |       | Standards conformance matching clang — Function::Map identity-cast deduction |
|                         |                                |                |         |       | needs it                                                                     |
+-------------------------+--------------------------------+----------------+---------+-------+------------------------------------------------------------------------------+
| rvalueCast              |                                | /Zc:rvalueCast |         |       | Off by default, not implied by /permissive- — needed for correct T deduction |
+-------------------------+--------------------------------+----------------+---------+-------+------------------------------------------------------------------------------+
| warningLevel4           |                                | /W4            |         |       | Warning level 4                                                              |
+-------------------------+--------------------------------+----------------+---------+-------+------------------------------------------------------------------------------+
| fullPathInPdb           |                                | /FC            |         |       | Full path in PDB, required for debugger source-line resolution               |
+-------------------------+--------------------------------+----------------+---------+-------+------------------------------------------------------------------------------+
| optimization            | -O0                            | /Od            |         |       | No optimization                                                              |
+-------------------------+--------------------------------+----------------+---------+-------+------------------------------------------------------------------------------+
| debugSymbols            | -g                             | /Zi            | /Z7     |       | Debug symbols                                                                |
+-------------------------+--------------------------------+----------------+---------+-------+------------------------------------------------------------------------------+
