## index

+-------------------+----------------------------------------+
| alias             | symbol                                 |
+===================+========================================+
| @code             | ../../jam/cast/code.cast               |
| @project-info     | ../project-info.md                     |
| @modules          | ../../jam/modules.md                   |
| @jam              | ../../jam/cast/jam.cast                |
| @signing          | signing.md                             |
| @ProjectInfo      | ../Source/generated/ProjectInfo.h      |
| @cmake            | cmake.cast                             |
| @CMakeLists       | ../CMakeLists.txt                      |
| @Entitlements     | ../entitlements.plist                  |
| @semicolon        | ;                                      |
| @installer        | installer.cast                         |
| @Distribution     | installer/mac/distribution.xml         |
| @Installer        | installer/win/installer.nsi            |
| @Gh               | ../gh.cmake                            |
| @Release          | ../RELEASE.md                          |
| @help             | help.cast                              |
| @Help             | ../Source/HELP.md                      |
| @source           | source.cast                            |
| @identifiers      | identifiers.md                         |
| @Identifiers      | ../Source/generated/Identifiers.h      |
| @text             | text.md                                |
| @git              | git.md                                 |
| @binaryFiles      | files.md                               |
| @Text             | ../Source/generated/Text.h             |
| @Files            | ../Source/generated/Files.h            |
| @GeneratedSource  | ../Source/generated/Generated.cpp      |
| @Generated        | ../Source/generated/Generated.h        |
| @bimap            | jam::Bimap<int>                        |
| @bimapIdentifier  | jam::Bimap<int, jam::Identifier>       |
| @confirmationText | jam::LookupTable<int, const char*, 27> |
+-------------------+----------------------------------------+

## headers

+---------------+---------------------------------------------------------------------------+-------------------------------------------+
| file          | brief                                                                     | description                               |
+===============+===========================================================================+===========================================+
| ProjectInfo.h | ```                                                                       | Product name, version, and source commit. |
|               | @file ProjectInfo.h                                                       |                                           |
|               | @brief Project metadata — the generated ProjectInfo namespace.            |                                           |
|               | ```                                                                       |                                           |
+---------------+---------------------------------------------------------------------------+-------------------------------------------+
| Identifiers.h | ```                                                                       | Every Id:: name.                          |
|               | @file Identifiers.h                                                       |                                           |
|               | @brief TIT vocabulary.                                                    |                                           |
|               | ```                                                                       |                                           |
+---------------+---------------------------------------------------------------------------+-------------------------------------------+
| Text.h        | ```                                                                       | One string per failure.                   |
|               | @file Text.h                                                              |                                           |
|               | @brief tit message strings — one constant per failure.                    |                                           |
|               | ```                                                                       |                                           |
+---------------+---------------------------------------------------------------------------+-------------------------------------------+
| Files.h       | ```                                                                       | File names tit reads.                     |
|               | @file Files.h                                                             |                                           |
|               | @brief tit's own file names, referenced by the program.                   |                                           |
|               | ```                                                                       |                                           |
+---------------+---------------------------------------------------------------------------+-------------------------------------------+
| Generated.h   | ```                                                                       | Include umbrella for every generated      |
|               | @file Generated.h                                                         | header.                                   |
|               | @brief tit's generated-header umbrella — includes every generated header. |                                           |
|               | ```                                                                       |                                           |
+---------------+---------------------------------------------------------------------------+-------------------------------------------+

## output

+-----------------------------------------------+---------------------------+----------------------------------------------------------------+------------------+
| list                                          | separator                 | structure                                                      | file             |
+===============================================+===========================+================================================================+==================+
| - [list]: @project-info:cmake                 | - [list]: @semicolon      | @cmake:cmake                                                   | @CMakeLists      |
| - [list]: @project-info:project info          |                           |                                                                |                  |
| - [list]: @signing:signing                    |                           |                                                                |                  |
| - [list]: @modules:framework                  |                           |                                                                |                  |
| - [list]: @project-info:release:stage=        | - [list]: @semicolon      | - [list]: @cmake:mac                                           |                  |
| - [list]: @project-info:release:stage=linker  | - [list]: @semicolon      | - [list]: @cmake:mac                                           |                  |
| - [list]: @project-info:debug:stage=          | - [list]: @semicolon      | - [list]: @cmake:mac                                           |                  |
| - [list]: @project-info:release:stage=        | - [list]: @semicolon      | - [list]: @cmake:win                                           |                  |
| - [list]: @project-info:release:stage=linker  | - [list]: @semicolon      | - [list]: @cmake:win                                           |                  |
| - [list]: @project-info:debug:stage=          | - [list]: @semicolon      | - [list]: @cmake:win                                           |                  |
| - [list]: @project-info:release:stage=        | - [list]: @semicolon      | - [list]: @cmake:clangCl                                       |                  |
| - [list]: @project-info:release:stage=linker  | - [list]: @semicolon      | - [list]: @cmake:win                                           |                  |
| - [list]: @project-info:debug:stage=          | - [list]: @semicolon      | - [list]: @cmake:clangCl                                       |                  |
| - [list]: @project-info:modules               |                           | - [list]: @jam:module                                          |                  |
| - [list]: @project-info:modules               |                           | - [list]: @jam:module-link                                     |                  |
| - [list]: @project-info:source glob           |                           | - [list]: @cmake:glob-pattern                                  |                  |
| - [list]: @project-info:macro                 |                           | - [list]: @cmake:value                                         |                  |
| - [list]: @project-info:include               |                           | - [list]: @cmake:value                                         |                  |
| - [list]: @project-info:modules               |                           | - [list]: @cmake:link                                          |                  |
| - [list]: @project-info:modules               |                           | - [list]: @cmake:link                                          |                  |
| - [list]: @modules:source flag                |                           | - [list]: @jam:source-flag                                     |                  |
| - [list]: @project-info:help                  |                           | - [list]: @cmake:value                                         |                  |
| - [list]: @project-info:binary                |                           | - [list]: @cmake:value                                         |                  |
| - [list]: @project-info:pack                  |                           | - [list]: @cmake:pack-value                                    |                  |
|                                               |                           | - strip: @cmake:strip                                          |                  |
|                                               |                           | - codesign: @cmake:codesign                                    |                  |
|                                               |                           | - notarize: @cmake:notarize                                    |                  |
|                                               |                           | - install: @jam:install                                        |                  |
|                                               |                           | - postinstall: @cmake:postinstall                              |                  |
|                                               |                           | - xattr: @cmake:xattr                                          |                  |
|                                               |                           | - verify: @cmake:verify                                        |                  |
|                                               |                           | - pkg-staging: @cmake:pkg-staging                              |                  |
|                                               |                           | - pkgbuild: @cmake:pkgbuild                                    |                  |
|                                               |                           | - productsign: @cmake:productsign                              |                  |
|                                               |                           | - staple: @cmake:staple                                        |                  |
|                                               |                           | - productbuild: @cmake:productbuild                            |                  |
|                                               |                           | - makensis: @cmake:makensis                                    |                  |
|                                               |                           | - module-libraries: @jam:module-libraries                      |                  |
| - [list]: @modules:library                    |                           | - [list]: @jam:module-library                                  |                  |
|                                               |                           | - console-app: @jam:console-app                                |                  |
|                                               |                           | - app-header: @jam:framework-header                            |                  |
|                                               |                           | - target: ${PROJECT_NAME}                                      |                  |
| - [list]: @project-info:modules               |                           | - [list]: @cmake:link                                          |                  |
|                                               |                           | - help-frames: @jam:help-frames                                |                  |
|                                               |                           | - help-header: @jam:framework-header                           |                  |
|                                               |                           | - target: ${PROJECT_NAME}_HelpFrames                           |                  |
| - [list]: @project-info:modules               |                           | - [list]: @cmake:link                                          |                  |
|                                               |                           | - help-binary: @jam:binary-data                                |                  |
|                                               |                           | - target: ${PROJECT_NAME}_HelpDocuments                        |                  |
|                                               |                           | - namespace: BinaryData                                        |                  |
|                                               |                           | - header: BinaryData.h                                         |                  |
| > - [list]: @project-info:help binary         |                           | > - [list]: @cmake:value                                       |                  |
| > - [list]: @project-info:help binary         |                           | > - [list]: @cmake:value                                       |                  |
|                                               |                           |                                                                |                  |
|                                               |                           | - app-binary: @jam:binary-data                                 |                  |
|                                               |                           | - target: ${PROJECT_NAME}_BinaryData                           |                  |
|                                               |                           | - namespace: BinaryData                                        |                  |
|                                               |                           | - header: BinaryData.h                                         |                  |
| > - [list]: @project-info:app binary          |                           | > - [list]: @cmake:value                                       |                  |
| > - [list]: @project-info:app binary          |                           | > - [list]: @cmake:value                                       |                  |
+-----------------------------------------------+---------------------------+----------------------------------------------------------------+------------------+
| - [list]: @project-info:cmake                 |                           | @installer:distribution                                        | @Distribution    |
| - [list]: @project-info:project info          |                           |                                                                |                  |
+-----------------------------------------------+---------------------------+----------------------------------------------------------------+------------------+
| - [list]: @project-info:project info          |                           | @installer:installer                                           | @Installer       |
| - [list]: @project-info:cmake                 |                           |                                                                |                  |
| - [list]: @signing:signing                    |                           |                                                                |                  |
+-----------------------------------------------+---------------------------+----------------------------------------------------------------+------------------+
| - [list]: @project-info:cmake                 |                           | @cmake:gh                                                      | @Gh              |
| - [list]: @project-info:project info          |                           | - [list]: @cmake:pack-value                                    |                  |
| - [list]: @project-info:pack                  |                           |                                                                |                  |
+-----------------------------------------------+---------------------------+----------------------------------------------------------------+------------------+
| - [list]: @project-info:cmake                 |                           | @installer:[no-banner]release                                  | @Release         |
| - [list]: @project-info:release notes         |                           | - [list]: @installer:note                                      |                  |
+-----------------------------------------------+---------------------------+----------------------------------------------------------------+------------------+
| - [list]: @project-info:cmake                 |                           | @help:[no-banner]help                                          | @Help            |
+-----------------------------------------------+---------------------------+----------------------------------------------------------------+------------------+
| > - [list]: @signing:signing:type=entitlement |                           | @code:[xml]entitlements                                        | @Entitlements    |
|                                               |                           | > - [list]: @code:entitlement                                  |                  |
+-----------------------------------------------+---------------------------+----------------------------------------------------------------+------------------+
| > - [list]: @project-info:project info        |                           | @code:namespace                                                | @ProjectInfo     |
|                                               |                           | - macro: #pragma once                                          |                  |
|                                               |                           | - name: ProjectInfo                                            |                  |
|                                               |                           | - [description]: @headers:brief                                |                  |
|                                               |                           | > - [list]: @code:constant                                     |                  |
+-----------------------------------------------+---------------------------+----------------------------------------------------------------+------------------+
| - [list]: @identifiers:identifiers            |                           | @code:namespace                                                | @Identifiers     |
|                                               |                           | - macro: #pragma once                                          |                  |
|                                               |                           | - generated:                                                   |                  |
|                                               |                           | - name: Id                                                     |                  |
|                                               |                           | - [description]: @headers:brief                                |                  |
|                                               |                           | - [list]: @code:identifier                                     |                  |
+-----------------------------------------------+---------------------------+----------------------------------------------------------------+------------------+
| > > > - [list]: @identifiers:GitEnvironment   | - [list]: @code:linebreak | @code:namespace                                                | @Identifiers     |
|                                               |                           | - name: map                                                    |                  |
| > > - [list]: @identifiers:GitEnvironment     |                           |                                                                |                  |
|                                               |                           | @code:bimap                                                    |                  |
|                                               |                           | - name: GitEnvironment                                         |                  |
|                                               |                           | - [description]: The readiness of git and SSH on this machine. |                  |
|                                               |                           | - base: @bimap                                                 |                  |
|                                               |                           | - keyType: int                                                 |                  |
|                                               |                           | - valueType: jam::String                                       |                  |
|                                               |                           | > > > - [list]: @code:name-entry                               |                  |
|                                               |                           | > > - [list]: @code:enum-entry                                 |                  |
+-----------------------------------------------+---------------------------+----------------------------------------------------------------+------------------+
| > > > - [list]: @identifiers:WorkingTree      | - [list]: @code:linebreak | @code:namespace                                                | @Identifiers     |
|                                               |                           | - name: map                                                    |                  |
| > > - [list]: @identifiers:WorkingTree        |                           |                                                                |                  |
|                                               |                           | @code:bimap                                                    |                  |
|                                               |                           | - name: WorkingTree                                            |                  |
|                                               |                           | - [description]: The local file changes.                       |                  |
|                                               |                           | - base: @bimap                                                 |                  |
|                                               |                           | - keyType: int                                                 |                  |
|                                               |                           | - valueType: jam::String                                       |                  |
|                                               |                           | > > > - [list]: @code:name-entry                               |                  |
|                                               |                           | > > - [list]: @code:enum-entry                                 |                  |
+-----------------------------------------------+---------------------------+----------------------------------------------------------------+------------------+
| > > > - [list]: @identifiers:Timeline         | - [list]: @code:linebreak | @code:namespace                                                | @Identifiers     |
|                                               |                           | - name: map                                                    |                  |
| > > - [list]: @identifiers:Timeline           |                           |                                                                |                  |
|                                               |                           | @code:bimap                                                    |                  |
|                                               |                           | - name: Timeline                                               |                  |
|                                               |                           | - [description]: The local branch against its remote.          |                  |
|                                               |                           | - base: @bimap                                                 |                  |
|                                               |                           | - keyType: int                                                 |                  |
|                                               |                           | - valueType: jam::String                                       |                  |
|                                               |                           | > > > - [list]: @code:name-entry                               |                  |
|                                               |                           | > > - [list]: @code:enum-entry                                 |                  |
+-----------------------------------------------+---------------------------+----------------------------------------------------------------+------------------+
| > > > - [list]: @identifiers:Operation        | - [list]: @code:linebreak | @code:namespace                                                | @Identifiers     |
|                                               |                           | - name: map                                                    |                  |
| > > - [list]: @identifiers:Operation          |                           |                                                                |                  |
|                                               |                           | @code:bimap                                                    |                  |
|                                               |                           | - name: Operation                                              |                  |
|                                               |                           | - [description]: The git operation in progress.                |                  |
|                                               |                           | - base: @bimap                                                 |                  |
|                                               |                           | - keyType: int                                                 |                  |
|                                               |                           | - valueType: jam::String                                       |                  |
|                                               |                           | > > > - [list]: @code:name-entry                               |                  |
|                                               |                           | > > - [list]: @code:enum-entry                                 |                  |
+-----------------------------------------------+---------------------------+----------------------------------------------------------------+------------------+
| > > > - [list]: @identifiers:Remote           | - [list]: @code:linebreak | @code:namespace                                                | @Identifiers     |
|                                               |                           | - name: map                                                    |                  |
| > > - [list]: @identifiers:Remote             |                           |                                                                |                  |
|                                               |                           | @code:bimap                                                    |                  |
|                                               |                           | - name: Remote                                                 |                  |
|                                               |                           | - [description]: The presence of a remote.                     |                  |
|                                               |                           | - base: @bimap                                                 |                  |
|                                               |                           | - keyType: int                                                 |                  |
|                                               |                           | - valueType: jam::String                                       |                  |
|                                               |                           | > > > - [list]: @code:name-entry                               |                  |
|                                               |                           | > > - [list]: @code:enum-entry                                 |                  |
+-----------------------------------------------+---------------------------+----------------------------------------------------------------+------------------+
| > > > - [list]: @identifiers:Pane             | - [list]: @code:linebreak | @code:namespace                                                | @Identifiers     |
|                                               |                           | - name: map                                                    |                  |
| > > - [list]: @identifiers:Pane               |                           |                                                                |                  |
|                                               |                           | @code:bimap                                                    |                  |
|                                               |                           | - name: Pane                                                   |                  |
|                                               |                           | - [description]: The panes of the history browser.             |                  |
|                                               |                           | - base: @bimap                                                 |                  |
|                                               |                           | - keyType: int                                                 |                  |
|                                               |                           | - valueType: jam::String                                       |                  |
|                                               |                           | > > > - [list]: @code:name-entry                               |                  |
|                                               |                           | > > - [list]: @code:enum-entry                                 |                  |
+-----------------------------------------------+---------------------------+----------------------------------------------------------------+------------------+
| > > > - [list]: @identifiers:HistoryModal     | - [list]: @code:linebreak | @code:namespace                                                | @Identifiers     |
|                                               |                           | - name: map                                                    |                  |
| > > - [list]: @identifiers:HistoryModal       |                           |                                                                |                  |
|                                               |                           | @code:bimap                                                    |                  |
|                                               |                           | - name: HistoryModal                                           |                  |
|                                               |                           | - [description]: Modal overlays of the history explorer.       |                  |
|                                               |                           | - base: @bimap                                                 |                  |
|                                               |                           | - keyType: int                                                 |                  |
|                                               |                           | - valueType: jam::String                                       |                  |
|                                               |                           | > > > - [list]: @code:name-entry                               |                  |
|                                               |                           | > > - [list]: @code:enum-entry                                 |                  |
+-----------------------------------------------+---------------------------+----------------------------------------------------------------+------------------+
| > > > - [list]: @identifiers:HistoryState     | - [list]: @code:linebreak | @code:namespace                                                | @Identifiers     |
|                                               |                           | - name: map                                                    |                  |
| > > - [list]: @identifiers:HistoryState       |                           |                                                                |                  |
|                                               |                           | @code:bimap                                                    |                  |
|                                               |                           | - name: HistoryState                                           |                  |
|                                               |                           | - [description]: Layout states of the history explorer.        |                  |
|                                               |                           | - base: @bimap                                                 |                  |
|                                               |                           | - keyType: int                                                 |                  |
|                                               |                           | - valueType: jam::String                                       |                  |
|                                               |                           | > > > - [list]: @code:name-entry                               |                  |
|                                               |                           | > > - [list]: @code:enum-entry                                 |                  |
+-----------------------------------------------+---------------------------+----------------------------------------------------------------+------------------+
| > > > - [list]: @identifiers:ConflictPane     | - [list]: @code:linebreak | @code:namespace                                                | @Identifiers     |
|                                               |                           | - name: map                                                    |                  |
| > > - [list]: @identifiers:ConflictPane       |                           |                                                                |                  |
|                                               |                           | @code:bimap                                                    |                  |
|                                               |                           | - name: ConflictPane                                           |                  |
|                                               |                           | - [description]: The panes of the conflict resolver.           |                  |
|                                               |                           | - base: @bimap                                                 |                  |
|                                               |                           | - keyType: int                                                 |                  |
|                                               |                           | - valueType: jam::String                                       |                  |
|                                               |                           | > > > - [list]: @code:name-entry                               |                  |
|                                               |                           | > > - [list]: @code:enum-entry                                 |                  |
+-----------------------------------------------+---------------------------+----------------------------------------------------------------+------------------+
| > > > - [list]: @identifiers:SetupStep        | - [list]: @code:linebreak | @code:namespace                                                | @Identifiers     |
|                                               |                           | - name: map                                                    |                  |
| > > - [list]: @identifiers:SetupStep          |                           |                                                                |                  |
|                                               |                           | @code:bimap                                                    |                  |
|                                               |                           | - name: SetupStep                                              |                  |
|                                               |                           | - [description]: The steps of the setup wizard.                |                  |
|                                               |                           | - base: @bimap                                                 |                  |
|                                               |                           | - keyType: int                                                 |                  |
|                                               |                           | - valueType: jam::String                                       |                  |
|                                               |                           | > > > - [list]: @code:name-entry                               |                  |
|                                               |                           | > > - [list]: @code:enum-entry                                 |                  |
+-----------------------------------------------+---------------------------+----------------------------------------------------------------+------------------+
| > > > - [list]: @identifiers:CommandId        | - [list]: @code:linebreak | @code:namespace                                                | @Identifiers     |
|                                               |                           | - name: map                                                    |                  |
| > > - [list]: @identifiers:CommandId          |                           |                                                                |                  |
|                                               |                           | @code:bimap                                                    |                  |
|                                               |                           | - name: CommandId                                              |                  |
|                                               |                           | - [description]: Command-id to command-name map.               |                  |
|                                               |                           | - base: @bimapIdentifier                                       |                  |
|                                               |                           | - keyType: int                                                 |                  |
|                                               |                           | - valueType: jam::Identifier                                   |                  |
|                                               |                           | > > > - [list]: @code:identifier-entry                         |                  |
|                                               |                           | > > - [list]: @code:enum-entry                                 |                  |
+-----------------------------------------------+---------------------------+----------------------------------------------------------------+------------------+
| > > > - [list]: @identifiers:Confirmation     | - [list]: @code:linebreak | @code:namespace                                                | @Identifiers     |
|                                               |                           | - name: map                                                    |                  |
| > > - [list]: @identifiers:Confirmation       |                           |                                                                |                  |
|                                               |                           | @code:bimap                                                    |                  |
|                                               |                           | - name: Confirmation                                           |                  |
|                                               |                           | - [description]: Confirmation dialogs of TIT.                  |                  |
|                                               |                           | - base: @bimap                                                 |                  |
|                                               |                           | - keyType: int                                                 |                  |
|                                               |                           | - valueType: jam::String                                       |                  |
|                                               |                           | > > > - [list]: @code:name-entry                               |                  |
|                                               |                           | > > - [list]: @code:enum-entry                                 |                  |
+-----------------------------------------------+---------------------------+----------------------------------------------------------------+------------------+
| > > > - [list]: @identifiers:Chain            | - [list]: @code:linebreak | @code:namespace                                                | @Identifiers     |
|                                               |                           | - name: map                                                    |                  |
| > > - [list]: @identifiers:Chain              |                           |                                                                |                  |
|                                               |                           | @code:bimap                                                    |                  |
|                                               |                           | - name: Chain                                                  |                  |
|                                               |                           | - [description]: Terminal chain subtrees of TIT.               |                  |
|                                               |                           | - base: @bimapIdentifier                                       |                  |
|                                               |                           | - keyType: int                                                 |                  |
|                                               |                           | - valueType: jam::Identifier                                   |                  |
|                                               |                           | > > > - [list]: @code:identifier-entry                         |                  |
|                                               |                           | > > - [list]: @code:enum-entry                                 |                  |
+-----------------------------------------------+---------------------------+----------------------------------------------------------------+------------------+
| > - [list]: @identifiers:identifiers          |                           | @source:source                                                 | @GeneratedSource |
|                                               |                           | - file: Generated.h                                            |                  |
| - [list]: @modules:framework                  |                           |                                                                |                  |
| - [list]:                                     |                           | @code:namespace                                                |                  |
|                                               |                           | - name: Id                                                     |                  |
|                                               |                           | > - [list]: @code:identifier-definition                        |                  |
+-----------------------------------------------+---------------------------+----------------------------------------------------------------+------------------+
| - [list]: @binaryFiles:files                  |                           | @code:namespace                                                | @GeneratedSource |
|                                               |                           | - name: files                                                  |                  |
|                                               |                           | - [list]: @code:identifier-definition                          |                  |
+-----------------------------------------------+---------------------------+----------------------------------------------------------------+------------------+
| > - [list]: @text:diagnostics                 |                           | @code:namespace                                                | @Text            |
|                                               |                           | - macro: #pragma once                                          |                  |
|                                               |                           | - name: text                                                   |                  |
|                                               |                           | - [description]: @headers:brief                                |                  |
|                                               |                           |                                                                |                  |
|                                               |                           | @code:struct                                                   |                  |
|                                               |                           | - name: Diagnostics                                            |                  |
|                                               |                           | > - [list]: @code:char                                         |                  |
+-----------------------------------------------+---------------------------+----------------------------------------------------------------+------------------+
| > - [list]: @text:header                      |                           | @code:namespace                                                | @Text            |
|                                               |                           | - name: text                                                   |                  |
|                                               |                           |                                                                |                  |
|                                               |                           | @code:struct                                                   |                  |
|                                               |                           | - name: Header                                                 |                  |
|                                               |                           | > - [list]: @code:char                                         |                  |
+-----------------------------------------------+---------------------------+----------------------------------------------------------------+------------------+
| > - [list]: @text:footer                      |                           | @code:namespace                                                | @Text            |
|                                               |                           | - name: text                                                   |                  |
|                                               |                           |                                                                |                  |
|                                               |                           | @code:struct                                                   |                  |
|                                               |                           | - name: Footer                                                 |                  |
|                                               |                           | > - [list]: @code:char                                         |                  |
+-----------------------------------------------+---------------------------+----------------------------------------------------------------+------------------+
| > > - [list]: @text:confirmationTitle         | - [list]: @code:linebreak | @code:namespace                                                | @Text            |
|                                               |                           | - name: map                                                    |                  |
|                                               |                           |                                                                |                  |
|                                               |                           | @code:static-value-lookup-table                                |                  |
|                                               |                           | - type: @confirmationText                                      |                  |
|                                               |                           | - name: confirmationTitle                                      |                  |
|                                               |                           | > > - [list]: @code:value-entry                                |                  |
+-----------------------------------------------+---------------------------+----------------------------------------------------------------+------------------+
| > > - [list]: @text:confirmationExplanation   | - [list]: @code:linebreak | @code:namespace                                                | @Text            |
|                                               |                           | - name: map                                                    |                  |
|                                               |                           |                                                                |                  |
|                                               |                           | @code:static-value-lookup-table                                |                  |
|                                               |                           | - type: @confirmationText                                      |                  |
|                                               |                           | - name: confirmationExplanation                                |                  |
|                                               |                           | > > - [list]: @code:value-entry                                |                  |
+-----------------------------------------------+---------------------------+----------------------------------------------------------------+------------------+
| > > - [list]: @text:confirmationYes           | - [list]: @code:linebreak | @code:namespace                                                | @Text            |
|                                               |                           | - name: map                                                    |                  |
|                                               |                           |                                                                |                  |
|                                               |                           | @code:static-value-lookup-table                                |                  |
|                                               |                           | - type: @confirmationText                                      |                  |
|                                               |                           | - name: confirmationYes                                        |                  |
|                                               |                           | > > - [list]: @code:value-entry                                |                  |
+-----------------------------------------------+---------------------------+----------------------------------------------------------------+------------------+
| > > - [list]: @text:confirmationNo            | - [list]: @code:linebreak | @code:namespace                                                | @Text            |
|                                               |                           | - name: map                                                    |                  |
|                                               |                           |                                                                |                  |
|                                               |                           | @code:static-value-lookup-table                                |                  |
|                                               |                           | - type: @confirmationText                                      |                  |
|                                               |                           | - name: confirmationNo                                         |                  |
|                                               |                           | > > - [list]: @code:value-entry                                |                  |
+-----------------------------------------------+---------------------------+----------------------------------------------------------------+------------------+
| > - [list]: @text:reading                     |                           | @code:namespace                                                | @Text            |
|                                               |                           | - name: text                                                   |                  |
|                                               |                           |                                                                |                  |
|                                               |                           | @code:struct                                                   |                  |
|                                               |                           | - name: Reading                                                |                  |
|                                               |                           | > - [list]: @code:char                                         |                  |
+-----------------------------------------------+---------------------------+----------------------------------------------------------------+------------------+
| > - [list]: @text:conflict                    |                           | @code:namespace                                                | @Text            |
|                                               |                           | - name: text                                                   |                  |
|                                               |                           |                                                                |                  |
|                                               |                           | @code:struct                                                   |                  |
|                                               |                           | - name: Conflict                                               |                  |
|                                               |                           | > - [list]: @code:char                                         |                  |
+-----------------------------------------------+---------------------------+----------------------------------------------------------------+------------------+
| > - [list]: @text:branch                      |                           | @code:namespace                                                | @Text            |
|                                               |                           | - name: text                                                   |                  |
|                                               |                           |                                                                |                  |
|                                               |                           | @code:struct                                                   |                  |
|                                               |                           | - name: Branch                                                 |                  |
|                                               |                           | > - [list]: @code:char                                         |                  |
+-----------------------------------------------+---------------------------+----------------------------------------------------------------+------------------+
| > - [list]: @text:rebase                      |                           | @code:namespace                                                | @Text            |
|                                               |                           | - name: text                                                   |                  |
|                                               |                           |                                                                |                  |
|                                               |                           | @code:struct                                                   |                  |
|                                               |                           | - name: Rebase                                                 |                  |
|                                               |                           | > - [list]: @code:char                                         |                  |
+-----------------------------------------------+---------------------------+----------------------------------------------------------------+------------------+
| > - [list]: @text:setup                       |                           | @code:namespace                                                | @Text            |
|                                               |                           | - name: text                                                   |                  |
|                                               |                           |                                                                |                  |
|                                               |                           | @code:struct                                                   |                  |
|                                               |                           | - name: Setup                                                  |                  |
|                                               |                           | > - [list]: @code:char                                         |                  |
+-----------------------------------------------+---------------------------+----------------------------------------------------------------+------------------+
| > - [list]: @text:repository                  |                           | @code:namespace                                                | @Text            |
|                                               |                           | - name: text                                                   |                  |
|                                               |                           |                                                                |                  |
|                                               |                           | @code:struct                                                   |                  |
|                                               |                           | - name: Repository                                             |                  |
|                                               |                           | > - [list]: @code:char                                         |                  |
+-----------------------------------------------+---------------------------+----------------------------------------------------------------+------------------+
| > - [list]: @text:preferences                 |                           | @code:namespace                                                | @Text            |
|                                               |                           | - name: text                                                   |                  |
|                                               |                           |                                                                |                  |
|                                               |                           | @code:struct                                                   |                  |
|                                               |                           | - name: Preferences                                            |                  |
|                                               |                           | > - [list]: @code:char                                         |                  |
+-----------------------------------------------+---------------------------+----------------------------------------------------------------+------------------+
| > - [list]: @git:git                          |                           | @code:namespace                                                | @Text            |
|                                               |                           | - name: text                                                   |                  |
|                                               |                           |                                                                |                  |
|                                               |                           | @code:struct                                                   |                  |
|                                               |                           | - name: Git                                                    |                  |
|                                               |                           | > - [list]: @code:char                                         |                  |
+-----------------------------------------------+---------------------------+----------------------------------------------------------------+------------------+
| - [list]: @binaryFiles:files                  |                           | @code:namespace                                                | @Files           |
|                                               |                           | - macro: #pragma once                                          |                  |
|                                               |                           | - name: files                                                  |                  |
|                                               |                           | - [description]: @headers:brief                                |                  |
|                                               |                           | - [list]: @code:identifier                                     |                  |
+-----------------------------------------------+---------------------------+----------------------------------------------------------------+------------------+

## output index

+---------------------------------------+-----------+-------------------------+------------+
| list                                  | separator | structure               | file       |
+=======================================+===========+=========================+============+
| - [list]: @headers:file=ProjectInfo.h |           | @code:line              | @Generated |
|                                       |           | - macro: #pragma once   |            |
|                                       |           |                         |            |
|                                       |           | - [list]: @code:include |            |
+---------------------------------------+-----------+-------------------------+------------+
| - [list]: @headers:file=Identifiers.h |           | @code:line              | @Generated |
|                                       |           | - macro: #pragma once   |            |
|                                       |           |                         |            |
|                                       |           | - [list]: @code:include |            |
+---------------------------------------+-----------+-------------------------+------------+
| - [list]: @headers:file=Text.h        |           | @code:line              | @Generated |
|                                       |           | - macro: #pragma once   |            |
|                                       |           |                         |            |
|                                       |           | - [list]: @code:include |            |
+---------------------------------------+-----------+-------------------------+------------+
| - [list]: @headers:file=Files.h       |           | @code:line              | @Generated |
|                                       |           | - macro: #pragma once   |            |
|                                       |           |                         |            |
|                                       |           | - [list]: @code:include |            |
+---------------------------------------+-----------+-------------------------+------------+
