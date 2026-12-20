# Spell

## index

| alias         | symbol                            |
| ------------- | --------------------------------- |
| @jam          | ../../../jam/cast/jam.cast        |
| @modules      | ../../../jam/modules.md           |
| @code         | ../../../jam/cast/code.cast       |
| @cmake        | cmake.cast                        |
| @project-info | ../project-info.md                |
| @CMakeLists   | ../CMakeLists.txt                 |
| @ProjectInfo  | ../Source/generated/ProjectInfo.h |

## headers

+---------------+-----------------------------------------------------------------+---------------------------+
| file          | brief                                                           | description               |
+===============+=================================================================+===========================+
| ProjectInfo.h | ```                                                             | Product name and version. |
|               | @file ProjectInfo.h                                             |                           |
|               | @brief Project metadata — the ProjectInfo namespace, generated. |                           |
|               | ```                                                             |                           |
+---------------+-----------------------------------------------------------------+---------------------------+

## output

+----------------------------------------+-----------+-------------------------------------------+--------------+
| list                                   | separator | structure                                 | file         |
+========================================+===========+===========================================+==============+
| - [list]: @project-info:cmake          |           | @cmake:cmake                              | @CMakeLists  |
| - [list]: @project-info:project info   |           |                                           |              |
| - [list]: @modules:framework           |           |                                           |              |
| - [list]: @project-info:modules        |           | - [list]: @jam:module                     |              |
| - [list]: @project-info:modules        |           | - [list]: @jam:module-link                |              |
| - [list]: @project-info:source glob    |           | - [list]: @cmake:glob-pattern             |              |
| - [list]: @project-info:macro          |           | - [list]: @cmake:value                    |              |
| - [list]: @project-info:modules        |           | - [list]: @cmake:link                     |              |
| - [list]: @modules:source flag         |           | - [list]: @jam:source-flag                |              |
|                                        |           | - module-libraries: @jam:module-libraries |              |
| - [list]: @modules:library             |           | - [list]: @jam:module-library             |              |
|                                        |           | - console-app: @jam:console-app           |              |
|                                        |           | - app-header: @jam:framework-header       |              |
|                                        |           | - target: ${PROJECT_NAME}                 |              |
| - [list]: @project-info:modules        |           | - [list]: @cmake:link                     |              |
+----------------------------------------+-----------+-------------------------------------------+--------------+
| > - [list]: @project-info:project info |           | @code:namespace                           | @ProjectInfo |
|                                        |           | - macro: #pragma once                     |              |
|                                        |           | - name: ProjectInfo                       |              |
|                                        |           | - [description]: @headers:brief           |              |
|                                        |           | > - [list]: @code:constant                |              |
+----------------------------------------+-----------+-------------------------------------------+--------------+
