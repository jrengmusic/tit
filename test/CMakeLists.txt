#[[*****************************************************************************
                        Codegen Annotated Source of Truth
————————————————————————————————————————————————————————————————————————————————

            ░░████████████░░████████████░░████████████░░████████████
            ░░████  ░░████░░████  ░░████░░████  ░░████    ░░████
            ░░████        ░░████  ░░████░░████            ░░████
            ░░████        ░░████████████░░████████████    ░░████
            ░░████        ░░████  ░░████        ░░████    ░░████
            ░░████  ░░████░░████  ░░████░░████  ░░████    ░░████
            ░░████████████░░████  ░░████░░████████████    ░░████

————————————————————————————————————————————————————————————————————————————————
                         FOR YOUR EYES ONLY, DO NOT EDIT
******************************************************************************]]

cmake_minimum_required(VERSION 3.25)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON CACHE INTERNAL "")

cmake_host_system_information(RESULT CAST_HOST_PROCESSOR QUERY OS_PLATFORM)

set(CMAKE_OSX_DEPLOYMENT_TARGET 11.0 CACHE STRING "macOS deployment target")

if(APPLE)
    set(CMAKE_OSX_ARCHITECTURES "${CAST_HOST_PROCESSOR}" CACHE STRING "macOS architectures")
elseif(WIN32)
    set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
endif()

project(tit_test
    VERSION "0.0.1"
    LANGUAGES C CXX
    DESCRIPTION "tit conformance test harness"
)

if(APPLE)
    enable_language(OBJC OBJCXX)
endif()

set(CAST_MODULE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/../../jam")

find_package(Threads REQUIRED)

add_library(jam_core INTERFACE)
file(GLOB _jam_mod_sources_jam_core CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/../../jam/jam_core/jam_core.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../jam/jam_core/jam_core_*.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../jam/jam_core/jam_core.cc"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../jam/jam_core/jam_core_*.cc"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../jam/jam_core/jam_core.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../jam/jam_core/jam_core_*.cpp")
foreach(_jam_mod_src IN LISTS _jam_mod_sources_jam_core)
    if(APPLE)
        string(REGEX REPLACE "\\.cpp$" ".mm" _jam_mod_mm "${_jam_mod_src}")
        if(NOT "${_jam_mod_mm}" STREQUAL "${_jam_mod_src}" AND EXISTS "${_jam_mod_mm}")
            set(_jam_mod_src "${_jam_mod_mm}")
        endif()
    endif()
    target_sources(jam_core INTERFACE "${_jam_mod_src}")
    set_source_files_properties("${_jam_mod_src}" PROPERTIES SKIP_PRECOMPILE_HEADERS ON)
    if("${_jam_mod_src}" MATCHES "\\.c$")
        set_source_files_properties("${_jam_mod_src}" PROPERTIES LANGUAGE C C_STANDARD 11 C_STANDARD_REQUIRED ON)
        if(MSVC AND NOT CMAKE_C_COMPILER_ID MATCHES "Clang")
            set_source_files_properties("${_jam_mod_src}" PROPERTIES COMPILE_OPTIONS "/experimental:c11atomics")
        endif()
    endif()
endforeach()
target_include_directories(jam_core INTERFACE "${CMAKE_CURRENT_SOURCE_DIR}/../../jam")
target_compile_definitions(jam_core INTERFACE
    JAM_MODULE_AVAILABLE_jam_core=1
    $<$<NOT:$<CONFIG:Debug>>:NDEBUG=1>
)

add_library(jam_events INTERFACE)
file(GLOB _jam_mod_sources_jam_events CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/../../jam/jam_events/jam_events.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../jam/jam_events/jam_events_*.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../jam/jam_events/jam_events.cc"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../jam/jam_events/jam_events_*.cc"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../jam/jam_events/jam_events.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../jam/jam_events/jam_events_*.cpp")
foreach(_jam_mod_src IN LISTS _jam_mod_sources_jam_events)
    if(APPLE)
        string(REGEX REPLACE "\\.cpp$" ".mm" _jam_mod_mm "${_jam_mod_src}")
        if(NOT "${_jam_mod_mm}" STREQUAL "${_jam_mod_src}" AND EXISTS "${_jam_mod_mm}")
            set(_jam_mod_src "${_jam_mod_mm}")
        endif()
    endif()
    target_sources(jam_events INTERFACE "${_jam_mod_src}")
    set_source_files_properties("${_jam_mod_src}" PROPERTIES SKIP_PRECOMPILE_HEADERS ON)
    if("${_jam_mod_src}" MATCHES "\\.c$")
        set_source_files_properties("${_jam_mod_src}" PROPERTIES LANGUAGE C C_STANDARD 11 C_STANDARD_REQUIRED ON)
        if(MSVC AND NOT CMAKE_C_COMPILER_ID MATCHES "Clang")
            set_source_files_properties("${_jam_mod_src}" PROPERTIES COMPILE_OPTIONS "/experimental:c11atomics")
        endif()
    endif()
endforeach()
target_include_directories(jam_events INTERFACE "${CMAKE_CURRENT_SOURCE_DIR}/../../jam")
target_compile_definitions(jam_events INTERFACE
    JAM_MODULE_AVAILABLE_jam_events=1
    $<$<NOT:$<CONFIG:Debug>>:NDEBUG=1>
)

add_library(jam_data_structures INTERFACE)
file(GLOB _jam_mod_sources_jam_data_structures CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/../../jam/jam_data_structures/jam_data_structures.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../jam/jam_data_structures/jam_data_structures_*.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../jam/jam_data_structures/jam_data_structures.cc"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../jam/jam_data_structures/jam_data_structures_*.cc"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../jam/jam_data_structures/jam_data_structures.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../jam/jam_data_structures/jam_data_structures_*.cpp")
foreach(_jam_mod_src IN LISTS _jam_mod_sources_jam_data_structures)
    if(APPLE)
        string(REGEX REPLACE "\\.cpp$" ".mm" _jam_mod_mm "${_jam_mod_src}")
        if(NOT "${_jam_mod_mm}" STREQUAL "${_jam_mod_src}" AND EXISTS "${_jam_mod_mm}")
            set(_jam_mod_src "${_jam_mod_mm}")
        endif()
    endif()
    target_sources(jam_data_structures INTERFACE "${_jam_mod_src}")
    set_source_files_properties("${_jam_mod_src}" PROPERTIES SKIP_PRECOMPILE_HEADERS ON)
    if("${_jam_mod_src}" MATCHES "\\.c$")
        set_source_files_properties("${_jam_mod_src}" PROPERTIES LANGUAGE C C_STANDARD 11 C_STANDARD_REQUIRED ON)
        if(MSVC AND NOT CMAKE_C_COMPILER_ID MATCHES "Clang")
            set_source_files_properties("${_jam_mod_src}" PROPERTIES COMPILE_OPTIONS "/experimental:c11atomics")
        endif()
    endif()
endforeach()
target_include_directories(jam_data_structures INTERFACE "${CMAKE_CURRENT_SOURCE_DIR}/../../jam")
target_compile_definitions(jam_data_structures INTERFACE
    JAM_MODULE_AVAILABLE_jam_data_structures=1
    $<$<NOT:$<CONFIG:Debug>>:NDEBUG=1>
)

add_library(jam_document INTERFACE)
file(GLOB _jam_mod_sources_jam_document CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/../../jam/jam_document/jam_document.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../jam/jam_document/jam_document_*.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../jam/jam_document/jam_document.cc"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../jam/jam_document/jam_document_*.cc"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../jam/jam_document/jam_document.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../jam/jam_document/jam_document_*.cpp")
foreach(_jam_mod_src IN LISTS _jam_mod_sources_jam_document)
    if(APPLE)
        string(REGEX REPLACE "\\.cpp$" ".mm" _jam_mod_mm "${_jam_mod_src}")
        if(NOT "${_jam_mod_mm}" STREQUAL "${_jam_mod_src}" AND EXISTS "${_jam_mod_mm}")
            set(_jam_mod_src "${_jam_mod_mm}")
        endif()
    endif()
    target_sources(jam_document INTERFACE "${_jam_mod_src}")
    set_source_files_properties("${_jam_mod_src}" PROPERTIES SKIP_PRECOMPILE_HEADERS ON)
    if("${_jam_mod_src}" MATCHES "\\.c$")
        set_source_files_properties("${_jam_mod_src}" PROPERTIES LANGUAGE C C_STANDARD 11 C_STANDARD_REQUIRED ON)
        if(MSVC AND NOT CMAKE_C_COMPILER_ID MATCHES "Clang")
            set_source_files_properties("${_jam_mod_src}" PROPERTIES COMPILE_OPTIONS "/experimental:c11atomics")
        endif()
    endif()
endforeach()
target_include_directories(jam_document INTERFACE "${CMAKE_CURRENT_SOURCE_DIR}/../../jam")
target_compile_definitions(jam_document INTERFACE
    JAM_MODULE_AVAILABLE_jam_document=1
    $<$<NOT:$<CONFIG:Debug>>:NDEBUG=1>
)

add_library(jam_web INTERFACE)
file(GLOB _jam_mod_sources_jam_web CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/../../jam/jam_web/jam_web.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../jam/jam_web/jam_web_*.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../jam/jam_web/jam_web.cc"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../jam/jam_web/jam_web_*.cc"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../jam/jam_web/jam_web.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../jam/jam_web/jam_web_*.cpp")
foreach(_jam_mod_src IN LISTS _jam_mod_sources_jam_web)
    if(APPLE)
        string(REGEX REPLACE "\\.cpp$" ".mm" _jam_mod_mm "${_jam_mod_src}")
        if(NOT "${_jam_mod_mm}" STREQUAL "${_jam_mod_src}" AND EXISTS "${_jam_mod_mm}")
            set(_jam_mod_src "${_jam_mod_mm}")
        endif()
    endif()
    target_sources(jam_web INTERFACE "${_jam_mod_src}")
    set_source_files_properties("${_jam_mod_src}" PROPERTIES SKIP_PRECOMPILE_HEADERS ON)
    if("${_jam_mod_src}" MATCHES "\\.c$")
        set_source_files_properties("${_jam_mod_src}" PROPERTIES LANGUAGE C C_STANDARD 11 C_STANDARD_REQUIRED ON)
        if(MSVC AND NOT CMAKE_C_COMPILER_ID MATCHES "Clang")
            set_source_files_properties("${_jam_mod_src}" PROPERTIES COMPILE_OPTIONS "/experimental:c11atomics")
        endif()
    endif()
endforeach()
target_include_directories(jam_web INTERFACE "${CMAKE_CURRENT_SOURCE_DIR}/../../jam")
target_compile_definitions(jam_web INTERFACE
    JAM_MODULE_AVAILABLE_jam_web=1
    $<$<NOT:$<CONFIG:Debug>>:NDEBUG=1>
)

add_library(jam_markdown INTERFACE)
file(GLOB _jam_mod_sources_jam_markdown CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/../../jam/jam_markdown/jam_markdown.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../jam/jam_markdown/jam_markdown_*.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../jam/jam_markdown/jam_markdown.cc"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../jam/jam_markdown/jam_markdown_*.cc"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../jam/jam_markdown/jam_markdown.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../jam/jam_markdown/jam_markdown_*.cpp")
foreach(_jam_mod_src IN LISTS _jam_mod_sources_jam_markdown)
    if(APPLE)
        string(REGEX REPLACE "\\.cpp$" ".mm" _jam_mod_mm "${_jam_mod_src}")
        if(NOT "${_jam_mod_mm}" STREQUAL "${_jam_mod_src}" AND EXISTS "${_jam_mod_mm}")
            set(_jam_mod_src "${_jam_mod_mm}")
        endif()
    endif()
    target_sources(jam_markdown INTERFACE "${_jam_mod_src}")
    set_source_files_properties("${_jam_mod_src}" PROPERTIES SKIP_PRECOMPILE_HEADERS ON)
    if("${_jam_mod_src}" MATCHES "\\.c$")
        set_source_files_properties("${_jam_mod_src}" PROPERTIES LANGUAGE C C_STANDARD 11 C_STANDARD_REQUIRED ON)
        if(MSVC AND NOT CMAKE_C_COMPILER_ID MATCHES "Clang")
            set_source_files_properties("${_jam_mod_src}" PROPERTIES COMPILE_OPTIONS "/experimental:c11atomics")
        endif()
    endif()
endforeach()
target_include_directories(jam_markdown INTERFACE "${CMAKE_CURRENT_SOURCE_DIR}/../../jam")
target_compile_definitions(jam_markdown INTERFACE
    JAM_MODULE_AVAILABLE_jam_markdown=1
    $<$<NOT:$<CONFIG:Debug>>:NDEBUG=1>
)

add_library(jam_style INTERFACE)
file(GLOB _jam_mod_sources_jam_style CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/../../jam/jam_style/jam_style.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../jam/jam_style/jam_style_*.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../jam/jam_style/jam_style.cc"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../jam/jam_style/jam_style_*.cc"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../jam/jam_style/jam_style.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../jam/jam_style/jam_style_*.cpp")
foreach(_jam_mod_src IN LISTS _jam_mod_sources_jam_style)
    if(APPLE)
        string(REGEX REPLACE "\\.cpp$" ".mm" _jam_mod_mm "${_jam_mod_src}")
        if(NOT "${_jam_mod_mm}" STREQUAL "${_jam_mod_src}" AND EXISTS "${_jam_mod_mm}")
            set(_jam_mod_src "${_jam_mod_mm}")
        endif()
    endif()
    target_sources(jam_style INTERFACE "${_jam_mod_src}")
    set_source_files_properties("${_jam_mod_src}" PROPERTIES SKIP_PRECOMPILE_HEADERS ON)
    if("${_jam_mod_src}" MATCHES "\\.c$")
        set_source_files_properties("${_jam_mod_src}" PROPERTIES LANGUAGE C C_STANDARD 11 C_STANDARD_REQUIRED ON)
        if(MSVC AND NOT CMAKE_C_COMPILER_ID MATCHES "Clang")
            set_source_files_properties("${_jam_mod_src}" PROPERTIES COMPILE_OPTIONS "/experimental:c11atomics")
        endif()
    endif()
endforeach()
target_include_directories(jam_style INTERFACE "${CMAKE_CURRENT_SOURCE_DIR}/../../jam")
target_compile_definitions(jam_style INTERFACE
    JAM_MODULE_AVAILABLE_jam_style=1
    $<$<NOT:$<CONFIG:Debug>>:NDEBUG=1>
)

add_library(jam_graphics INTERFACE)
file(GLOB _jam_mod_sources_jam_graphics CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/../../jam/jam_graphics/jam_graphics.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../jam/jam_graphics/jam_graphics_*.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../jam/jam_graphics/jam_graphics.cc"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../jam/jam_graphics/jam_graphics_*.cc"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../jam/jam_graphics/jam_graphics.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../jam/jam_graphics/jam_graphics_*.cpp")
foreach(_jam_mod_src IN LISTS _jam_mod_sources_jam_graphics)
    if(APPLE)
        string(REGEX REPLACE "\\.cpp$" ".mm" _jam_mod_mm "${_jam_mod_src}")
        if(NOT "${_jam_mod_mm}" STREQUAL "${_jam_mod_src}" AND EXISTS "${_jam_mod_mm}")
            set(_jam_mod_src "${_jam_mod_mm}")
        endif()
    endif()
    target_sources(jam_graphics INTERFACE "${_jam_mod_src}")
    set_source_files_properties("${_jam_mod_src}" PROPERTIES SKIP_PRECOMPILE_HEADERS ON)
    if("${_jam_mod_src}" MATCHES "\\.c$")
        set_source_files_properties("${_jam_mod_src}" PROPERTIES LANGUAGE C C_STANDARD 11 C_STANDARD_REQUIRED ON)
        if(MSVC AND NOT CMAKE_C_COMPILER_ID MATCHES "Clang")
            set_source_files_properties("${_jam_mod_src}" PROPERTIES COMPILE_OPTIONS "/experimental:c11atomics")
        endif()
    endif()
endforeach()
target_include_directories(jam_graphics INTERFACE "${CMAKE_CURRENT_SOURCE_DIR}/../../jam")
target_compile_definitions(jam_graphics INTERFACE
    JAM_MODULE_AVAILABLE_jam_graphics=1
    $<$<NOT:$<CONFIG:Debug>>:NDEBUG=1>
)

add_library(jam_gui_basics INTERFACE)
file(GLOB _jam_mod_sources_jam_gui_basics CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/../../jam/jam_gui_basics/jam_gui_basics.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../jam/jam_gui_basics/jam_gui_basics_*.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../jam/jam_gui_basics/jam_gui_basics.cc"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../jam/jam_gui_basics/jam_gui_basics_*.cc"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../jam/jam_gui_basics/jam_gui_basics.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../jam/jam_gui_basics/jam_gui_basics_*.cpp")
foreach(_jam_mod_src IN LISTS _jam_mod_sources_jam_gui_basics)
    if(APPLE)
        string(REGEX REPLACE "\\.cpp$" ".mm" _jam_mod_mm "${_jam_mod_src}")
        if(NOT "${_jam_mod_mm}" STREQUAL "${_jam_mod_src}" AND EXISTS "${_jam_mod_mm}")
            set(_jam_mod_src "${_jam_mod_mm}")
        endif()
    endif()
    target_sources(jam_gui_basics INTERFACE "${_jam_mod_src}")
    set_source_files_properties("${_jam_mod_src}" PROPERTIES SKIP_PRECOMPILE_HEADERS ON)
    if("${_jam_mod_src}" MATCHES "\\.c$")
        set_source_files_properties("${_jam_mod_src}" PROPERTIES LANGUAGE C C_STANDARD 11 C_STANDARD_REQUIRED ON)
        if(MSVC AND NOT CMAKE_C_COMPILER_ID MATCHES "Clang")
            set_source_files_properties("${_jam_mod_src}" PROPERTIES COMPILE_OPTIONS "/experimental:c11atomics")
        endif()
    endif()
endforeach()
target_include_directories(jam_gui_basics INTERFACE "${CMAKE_CURRENT_SOURCE_DIR}/../../jam")
target_compile_definitions(jam_gui_basics INTERFACE
    JAM_MODULE_AVAILABLE_jam_gui_basics=1
    $<$<NOT:$<CONFIG:Debug>>:NDEBUG=1>
)

add_library(jam_mermaid_diagram INTERFACE)
file(GLOB _jam_mod_sources_jam_mermaid_diagram CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/../../jam/jam_mermaid_diagram/jam_mermaid_diagram.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../jam/jam_mermaid_diagram/jam_mermaid_diagram_*.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../jam/jam_mermaid_diagram/jam_mermaid_diagram.cc"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../jam/jam_mermaid_diagram/jam_mermaid_diagram_*.cc"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../jam/jam_mermaid_diagram/jam_mermaid_diagram.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../jam/jam_mermaid_diagram/jam_mermaid_diagram_*.cpp")
foreach(_jam_mod_src IN LISTS _jam_mod_sources_jam_mermaid_diagram)
    if(APPLE)
        string(REGEX REPLACE "\\.cpp$" ".mm" _jam_mod_mm "${_jam_mod_src}")
        if(NOT "${_jam_mod_mm}" STREQUAL "${_jam_mod_src}" AND EXISTS "${_jam_mod_mm}")
            set(_jam_mod_src "${_jam_mod_mm}")
        endif()
    endif()
    target_sources(jam_mermaid_diagram INTERFACE "${_jam_mod_src}")
    set_source_files_properties("${_jam_mod_src}" PROPERTIES SKIP_PRECOMPILE_HEADERS ON)
    if("${_jam_mod_src}" MATCHES "\\.c$")
        set_source_files_properties("${_jam_mod_src}" PROPERTIES LANGUAGE C C_STANDARD 11 C_STANDARD_REQUIRED ON)
        if(MSVC AND NOT CMAKE_C_COMPILER_ID MATCHES "Clang")
            set_source_files_properties("${_jam_mod_src}" PROPERTIES COMPILE_OPTIONS "/experimental:c11atomics")
        endif()
    endif()
endforeach()
target_include_directories(jam_mermaid_diagram INTERFACE "${CMAKE_CURRENT_SOURCE_DIR}/../../jam")
target_compile_definitions(jam_mermaid_diagram INTERFACE
    JAM_MODULE_AVAILABLE_jam_mermaid_diagram=1
    $<$<NOT:$<CONFIG:Debug>>:NDEBUG=1>
)

add_library(jam_markdown_graphics INTERFACE)
file(GLOB _jam_mod_sources_jam_markdown_graphics CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/../../jam/jam_markdown_graphics/jam_markdown_graphics.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../jam/jam_markdown_graphics/jam_markdown_graphics_*.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../jam/jam_markdown_graphics/jam_markdown_graphics.cc"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../jam/jam_markdown_graphics/jam_markdown_graphics_*.cc"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../jam/jam_markdown_graphics/jam_markdown_graphics.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../jam/jam_markdown_graphics/jam_markdown_graphics_*.cpp")
foreach(_jam_mod_src IN LISTS _jam_mod_sources_jam_markdown_graphics)
    if(APPLE)
        string(REGEX REPLACE "\\.cpp$" ".mm" _jam_mod_mm "${_jam_mod_src}")
        if(NOT "${_jam_mod_mm}" STREQUAL "${_jam_mod_src}" AND EXISTS "${_jam_mod_mm}")
            set(_jam_mod_src "${_jam_mod_mm}")
        endif()
    endif()
    target_sources(jam_markdown_graphics INTERFACE "${_jam_mod_src}")
    set_source_files_properties("${_jam_mod_src}" PROPERTIES SKIP_PRECOMPILE_HEADERS ON)
    if("${_jam_mod_src}" MATCHES "\\.c$")
        set_source_files_properties("${_jam_mod_src}" PROPERTIES LANGUAGE C C_STANDARD 11 C_STANDARD_REQUIRED ON)
        if(MSVC AND NOT CMAKE_C_COMPILER_ID MATCHES "Clang")
            set_source_files_properties("${_jam_mod_src}" PROPERTIES COMPILE_OPTIONS "/experimental:c11atomics")
        endif()
    endif()
endforeach()
target_include_directories(jam_markdown_graphics INTERFACE "${CMAKE_CURRENT_SOURCE_DIR}/../../jam")
target_compile_definitions(jam_markdown_graphics INTERFACE
    JAM_MODULE_AVAILABLE_jam_markdown_graphics=1
    $<$<NOT:$<CONFIG:Debug>>:NDEBUG=1>
)

add_library(jam_terminal INTERFACE)
file(GLOB _jam_mod_sources_jam_terminal CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/../../jam/jam_terminal/jam_terminal.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../jam/jam_terminal/jam_terminal_*.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../jam/jam_terminal/jam_terminal.cc"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../jam/jam_terminal/jam_terminal_*.cc"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../jam/jam_terminal/jam_terminal.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../jam/jam_terminal/jam_terminal_*.cpp")
foreach(_jam_mod_src IN LISTS _jam_mod_sources_jam_terminal)
    if(APPLE)
        string(REGEX REPLACE "\\.cpp$" ".mm" _jam_mod_mm "${_jam_mod_src}")
        if(NOT "${_jam_mod_mm}" STREQUAL "${_jam_mod_src}" AND EXISTS "${_jam_mod_mm}")
            set(_jam_mod_src "${_jam_mod_mm}")
        endif()
    endif()
    target_sources(jam_terminal INTERFACE "${_jam_mod_src}")
    set_source_files_properties("${_jam_mod_src}" PROPERTIES SKIP_PRECOMPILE_HEADERS ON)
    if("${_jam_mod_src}" MATCHES "\\.c$")
        set_source_files_properties("${_jam_mod_src}" PROPERTIES LANGUAGE C C_STANDARD 11 C_STANDARD_REQUIRED ON)
        if(MSVC AND NOT CMAKE_C_COMPILER_ID MATCHES "Clang")
            set_source_files_properties("${_jam_mod_src}" PROPERTIES COMPILE_OPTIONS "/experimental:c11atomics")
        endif()
    endif()
endforeach()
target_include_directories(jam_terminal INTERFACE "${CMAKE_CURRENT_SOURCE_DIR}/../../jam")
target_compile_definitions(jam_terminal INTERFACE
    JAM_MODULE_AVAILABLE_jam_terminal=1
    $<$<NOT:$<CONFIG:Debug>>:NDEBUG=1>
)

add_library(jam_audio_basics INTERFACE)
file(GLOB _jam_mod_sources_jam_audio_basics CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/../../jam/jam_audio_basics/jam_audio_basics.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../jam/jam_audio_basics/jam_audio_basics_*.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../jam/jam_audio_basics/jam_audio_basics.cc"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../jam/jam_audio_basics/jam_audio_basics_*.cc"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../jam/jam_audio_basics/jam_audio_basics.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../jam/jam_audio_basics/jam_audio_basics_*.cpp")
foreach(_jam_mod_src IN LISTS _jam_mod_sources_jam_audio_basics)
    if(APPLE)
        string(REGEX REPLACE "\\.cpp$" ".mm" _jam_mod_mm "${_jam_mod_src}")
        if(NOT "${_jam_mod_mm}" STREQUAL "${_jam_mod_src}" AND EXISTS "${_jam_mod_mm}")
            set(_jam_mod_src "${_jam_mod_mm}")
        endif()
    endif()
    target_sources(jam_audio_basics INTERFACE "${_jam_mod_src}")
    set_source_files_properties("${_jam_mod_src}" PROPERTIES SKIP_PRECOMPILE_HEADERS ON)
    if("${_jam_mod_src}" MATCHES "\\.c$")
        set_source_files_properties("${_jam_mod_src}" PROPERTIES LANGUAGE C C_STANDARD 11 C_STANDARD_REQUIRED ON)
        if(MSVC AND NOT CMAKE_C_COMPILER_ID MATCHES "Clang")
            set_source_files_properties("${_jam_mod_src}" PROPERTIES COMPILE_OPTIONS "/experimental:c11atomics")
        endif()
    endif()
endforeach()
target_include_directories(jam_audio_basics INTERFACE "${CMAKE_CURRENT_SOURCE_DIR}/../../jam")
target_compile_definitions(jam_audio_basics INTERFACE
    JAM_MODULE_AVAILABLE_jam_audio_basics=1
    $<$<NOT:$<CONFIG:Debug>>:NDEBUG=1>
)

add_library(jam_audio_devices INTERFACE)
file(GLOB _jam_mod_sources_jam_audio_devices CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/../../jam/jam_audio_devices/jam_audio_devices.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../jam/jam_audio_devices/jam_audio_devices_*.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../jam/jam_audio_devices/jam_audio_devices.cc"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../jam/jam_audio_devices/jam_audio_devices_*.cc"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../jam/jam_audio_devices/jam_audio_devices.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../jam/jam_audio_devices/jam_audio_devices_*.cpp")
foreach(_jam_mod_src IN LISTS _jam_mod_sources_jam_audio_devices)
    if(APPLE)
        string(REGEX REPLACE "\\.cpp$" ".mm" _jam_mod_mm "${_jam_mod_src}")
        if(NOT "${_jam_mod_mm}" STREQUAL "${_jam_mod_src}" AND EXISTS "${_jam_mod_mm}")
            set(_jam_mod_src "${_jam_mod_mm}")
        endif()
    endif()
    target_sources(jam_audio_devices INTERFACE "${_jam_mod_src}")
    set_source_files_properties("${_jam_mod_src}" PROPERTIES SKIP_PRECOMPILE_HEADERS ON)
    if("${_jam_mod_src}" MATCHES "\\.c$")
        set_source_files_properties("${_jam_mod_src}" PROPERTIES LANGUAGE C C_STANDARD 11 C_STANDARD_REQUIRED ON)
        if(MSVC AND NOT CMAKE_C_COMPILER_ID MATCHES "Clang")
            set_source_files_properties("${_jam_mod_src}" PROPERTIES COMPILE_OPTIONS "/experimental:c11atomics")
        endif()
    endif()
endforeach()
target_include_directories(jam_audio_devices INTERFACE "${CMAKE_CURRENT_SOURCE_DIR}/../../jam")
target_compile_definitions(jam_audio_devices INTERFACE
    JAM_MODULE_AVAILABLE_jam_audio_devices=1
    $<$<NOT:$<CONFIG:Debug>>:NDEBUG=1>
)

add_library(jam_tui INTERFACE)
file(GLOB _jam_mod_sources_jam_tui CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/../../jam/jam_tui/jam_tui.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../jam/jam_tui/jam_tui_*.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../jam/jam_tui/jam_tui.cc"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../jam/jam_tui/jam_tui_*.cc"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../jam/jam_tui/jam_tui.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../jam/jam_tui/jam_tui_*.cpp")
foreach(_jam_mod_src IN LISTS _jam_mod_sources_jam_tui)
    if(APPLE)
        string(REGEX REPLACE "\\.cpp$" ".mm" _jam_mod_mm "${_jam_mod_src}")
        if(NOT "${_jam_mod_mm}" STREQUAL "${_jam_mod_src}" AND EXISTS "${_jam_mod_mm}")
            set(_jam_mod_src "${_jam_mod_mm}")
        endif()
    endif()
    target_sources(jam_tui INTERFACE "${_jam_mod_src}")
    set_source_files_properties("${_jam_mod_src}" PROPERTIES SKIP_PRECOMPILE_HEADERS ON)
    if("${_jam_mod_src}" MATCHES "\\.c$")
        set_source_files_properties("${_jam_mod_src}" PROPERTIES LANGUAGE C C_STANDARD 11 C_STANDARD_REQUIRED ON)
        if(MSVC AND NOT CMAKE_C_COMPILER_ID MATCHES "Clang")
            set_source_files_properties("${_jam_mod_src}" PROPERTIES COMPILE_OPTIONS "/experimental:c11atomics")
        endif()
    endif()
endforeach()
target_include_directories(jam_tui INTERFACE "${CMAKE_CURRENT_SOURCE_DIR}/../../jam")
target_compile_definitions(jam_tui INTERFACE
    JAM_MODULE_AVAILABLE_jam_tui=1
    $<$<NOT:$<CONFIG:Debug>>:NDEBUG=1>
)


target_link_libraries(jam_core              INTERFACE Threads::Threads)
target_link_libraries(jam_events            INTERFACE jam_core)
target_link_libraries(jam_data_structures   INTERFACE jam_core jam_events)
target_link_libraries(jam_document          INTERFACE jam_core)
target_link_libraries(jam_web               INTERFACE jam_core)
target_link_libraries(jam_markdown          INTERFACE jam_core jam_document jam_web)
target_link_libraries(jam_style             INTERFACE jam_core)
target_link_libraries(jam_graphics          INTERFACE jam_core jam_data_structures jam_events jam_style)
target_link_libraries(jam_gui_basics        INTERFACE jam_core jam_events jam_graphics jam_data_structures jam_style jam_document)
target_link_libraries(jam_mermaid_diagram   INTERFACE jam_core jam_document jam_web)
target_link_libraries(jam_markdown_graphics INTERFACE jam_core jam_document jam_graphics jam_gui_basics jam_markdown jam_mermaid_diagram jam_style jam_terminal)
target_link_libraries(jam_terminal          INTERFACE jam_core jam_events jam_data_structures)
target_link_libraries(jam_audio_basics      INTERFACE jam_core)
target_link_libraries(jam_audio_devices     INTERFACE jam_core jam_events jam_data_structures jam_audio_basics)
target_link_libraries(jam_tui               INTERFACE jam_core jam_events jam_graphics jam_style jam_markdown jam_markdown_graphics jam_gui_basics jam_terminal jam_audio_devices)

include("${CAST_MODULE_PATH}/generated/jam_Banner.cmake")

function(jam_link_module_libraries CAST_MODULE CAST_MODULE_FRAMEWORKS CAST_MODULE_WINDOWS_LIBS CAST_MODULE_LINUX_LIBS CAST_MODULE_SEARCH_PATHS)
    if(TARGET ${CAST_MODULE})
        string(REGEX MATCHALL "[^, \n]+" CAST_SEARCH_PATHS "${CAST_MODULE_SEARCH_PATHS}")
        list(TRANSFORM CAST_SEARCH_PATHS PREPEND "${CAST_MODULE_PATH}/${CAST_MODULE}/")
        target_include_directories(${CAST_MODULE} INTERFACE ${CAST_SEARCH_PATHS})

        if(APPLE)
            string(REGEX MATCHALL "[^, \n]+" CAST_LIBRARIES "${CAST_MODULE_FRAMEWORKS}")
            list(TRANSFORM CAST_LIBRARIES PREPEND "-framework ")
        elseif(WIN32)
            string(REGEX MATCHALL "[^, \n]+" CAST_LIBRARIES "${CAST_MODULE_WINDOWS_LIBS}")
        else()
            string(REGEX MATCHALL "[^, \n]+" CAST_LIBRARIES "${CAST_MODULE_LINUX_LIBS}")
        endif()

        target_link_libraries(${CAST_MODULE} INTERFACE ${CAST_LIBRARIES})
    endif()
endfunction()

jam_link_module_libraries(jam_animation              ""                                                              ""                                                                                         ""       "")
jam_link_module_libraries(jam_audio_basics           "Accelerate"                                                    ""                                                                                         ""       "")
jam_link_module_libraries(jam_audio_devices          "CoreAudio, CoreMIDI, AudioToolbox, CoreFoundation, Foundation" "ole32 winmm avrt ksuser dxguid"                                                           ""       "../sdk/ASIO")
jam_link_module_libraries(jam_audio_processors       "AudioToolbox, CoreFoundation, Cocoa"                           "user32"                                                                                   "dl"     "../sdk/CLAP ../sdk/VST2 ../sdk/VST3")
jam_link_module_libraries(jam_audio_utils            "CoreAudioKit, DiscRecording"                                   "ole32 oleaut32"                                                                           ""       "")
jam_link_module_libraries(jam_core                   "CoreFoundation, CoreServices, IOKit, Security"                 "advapi32 shell32 ole32 version ws2_32 iphlpapi user32 dbghelp"                            ""       "")
jam_link_module_libraries(jam_cryptography           "Security"                                                      "bcrypt"                                                                                   ""       "")
jam_link_module_libraries(jam_data_structures        ""                                                              ""                                                                                         ""       "")
jam_link_module_libraries(jam_debug                  ""                                                              ""                                                                                         ""       "")
jam_link_module_libraries(jam_document               ""                                                              ""                                                                                         ""       "")
jam_link_module_libraries(jam_js                     ""                                                              ""                                                                                         ""       "")
jam_link_module_libraries(jam_dsp                    "Accelerate"                                                    ""                                                                                         ""       "")
jam_link_module_libraries(jam_events                 "CoreFoundation, CoreServices"                                  "user32 ws2_32 shell32 ole32"                                                              ""       "")
jam_link_module_libraries(jam_finder                 ""                                                              ""                                                                                         ""       "")
jam_link_module_libraries(jam_fuzzy                  ""                                                              ""                                                                                         ""       "")
jam_link_module_libraries(jam_git                    ""                                                              ""                                                                                         ""       "")
jam_link_module_libraries(jam_graphics               "CoreText, CoreFoundation, CoreGraphics, CoreVideo, ImageIO"    "d2d1 dwmapi dwrite windowscodecs shlwapi ole32 user32"                                    ""       "fonts/freetype/include fonts/harfbuzz unicode/sheenbidi/Headers image_formats/zlib")
jam_link_module_libraries(jam_gui_basics             "Cocoa, CoreGraphics, QuartzCore"                               "dwmapi user32 imm32 gdi32 shell32 comctl32 ole32 oleaut32 runtimeobject uiautomationcore" ""       "")
jam_link_module_libraries(jam_markdown               ""                                                              ""                                                                                         ""       "")
jam_link_module_libraries(jam_markdown_graphics      ""                                                              ""                                                                                         ""       "")
jam_link_module_libraries(jam_mermaid_diagram        ""                                                              ""                                                                                         ""       "")
jam_link_module_libraries(jam_model_context_protocol ""                                                              ""                                                                                         ""       "")
jam_link_module_libraries(jam_opentype               ""                                                              ""                                                                                         ""       "")
jam_link_module_libraries(jam_pdf                    ""                                                              ""                                                                                         ""       "")
jam_link_module_libraries(jam_plugin_client          "AudioToolbox, CoreAudio, CoreFoundation, Cocoa"                ""                                                                                         ""       "../sdk/CLAP ../sdk/VST2 ../sdk/VST3 ../sdk/AAX/Interfaces ../sdk/AAX/Interfaces/ACF")
jam_link_module_libraries(jam_profiler               ""                                                              ""                                                                                         ""       "")
jam_link_module_libraries(jam_style                  ""                                                              ""                                                                                         ""       ".")
jam_link_module_libraries(jam_syntax_tree            ""                                                              ""                                                                                         ""       "")
jam_link_module_libraries(jam_terminal               ""                                                              ""                                                                                         ""       "")
jam_link_module_libraries(jam_tui                    ""                                                              ""                                                                                         ""       "")
jam_link_module_libraries(jam_vulkan                 "Cocoa QuartzCore Metal IOSurface"                              "d3d11 dxgi dcomp"                                                                         "vulkan" "")
jam_link_module_libraries(jam_web                    ""                                                              ""                                                                                         ""       ".")
jam_link_module_libraries(jam_analytics              ""                                                              ""                                                                                         ""       "")
jam_link_module_libraries(jam_audio_formats          "AudioToolbox, CoreFoundation"                                  "mfplat mfreadwrite mfuuid ole32"                                                          ""       "")
jam_link_module_libraries(jam_box2d                  ""                                                              ""                                                                                         ""       "")
jam_link_module_libraries(jam_gui_extra              "Cocoa, UserNotifications"                                      "shell32 ole32"                                                                            ""       "")
jam_link_module_libraries(jam_http                   "Foundation"                                                    "winhttp"                                                                                  ""       "")
jam_link_module_libraries(jam_json_filter            ""                                                              ""                                                                                         ""       "")
jam_link_module_libraries(jam_midi_ci                ""                                                              ""                                                                                         ""       "")
jam_link_module_libraries(jam_osc                    ""                                                              ""                                                                                         ""       "")
jam_link_module_libraries(jam_oversampling           ""                                                              ""                                                                                         ""       "")
jam_link_module_libraries(jam_video                  "AVFoundation, AVKit, CoreMedia, CoreVideo, QuartzCore"         "mf mfplat mfreadwrite mfuuid ole32 oleaut32"                                              ""       "")

add_executable(${PROJECT_NAME})
set_target_properties(${PROJECT_NAME} PROPERTIES
    OUTPUT_NAME "tit_test"
    CXX_STANDARD 17
    CXX_STANDARD_REQUIRED ON
    CXX_EXTENSIONS OFF
)
target_compile_definitions(${PROJECT_NAME} PUBLIC
    $<$<PLATFORM_ID:Windows>:_CONSOLE=1>
)

file(GLOB_RECURSE CAST_SOURCE_FILES CONFIGURE_DEPENDS
${CMAKE_CURRENT_SOURCE_DIR}/Source/*.cpp
${CMAKE_CURRENT_SOURCE_DIR}/Source/*.h
)

target_sources(${PROJECT_NAME} PRIVATE ${CAST_SOURCE_FILES})

set(CAST_COMPILE_DEFINITIONS
"$<$<PLATFORM_ID:Windows>:WIN32_LEAN_AND_MEAN=1>"
"$<$<PLATFORM_ID:Windows>:NOMINMAX=1>"
"$<$<PLATFORM_ID:Windows>:_WIN32_IE=0x0A00>"
HAVE_FREETYPE
"$<$<NOT:$<PLATFORM_ID:Windows>>:HAVE_UNISTD_H>"
"$<$<CONFIG:Debug>:DEBUG=1;_DEBUG=1>"
"$<$<NOT:$<CONFIG:Debug>>:NDEBUG=1>"
)

target_compile_definitions(${PROJECT_NAME} PUBLIC ${CAST_COMPILE_DEFINITIONS})

target_include_directories(${PROJECT_NAME} PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/Source/generated")
set(CAST_HEADER_MODULES_${PROJECT_NAME}
jam_core
jam_events
jam_data_structures
jam_document
jam_web
jam_markdown
jam_style
jam_graphics
jam_gui_basics
jam_mermaid_diagram
jam_markdown_graphics
jam_terminal
jam_audio_basics
jam_audio_devices
jam_tui
)
set(CAST_HEADER_DIRECTORY_${PROJECT_NAME} "${CMAKE_CURRENT_BINARY_DIR}/jam_header_${PROJECT_NAME}")
set(CAST_HEADER_INCLUDES_${PROJECT_NAME} "")
foreach(CAST_HEADER_MODULE IN LISTS CAST_HEADER_MODULES_${PROJECT_NAME})
    string(APPEND CAST_HEADER_INCLUDES_${PROJECT_NAME} "#include <${CAST_HEADER_MODULE}/${CAST_HEADER_MODULE}.h>\n")
endforeach()
file(CONFIGURE
    OUTPUT "${CAST_HEADER_DIRECTORY_${PROJECT_NAME}}/jam.h"
    CONTENT "#pragma once\n\n${CAST_HEADER_INCLUDES_${PROJECT_NAME}}\n#if __has_include (<BinaryData.h>)\n#include <BinaryData.h>\n#endif\n"
    @ONLY
)
target_include_directories(${PROJECT_NAME} PRIVATE "${CAST_HEADER_DIRECTORY_${PROJECT_NAME}}")
target_precompile_headers(${PROJECT_NAME} PRIVATE "$<$<COMPILE_LANGUAGE:CXX>:<jam.h$<ANGLE-R>>")
if(CMAKE_CXX_COMPILER_ID MATCHES "Clang")
    target_compile_options(${PROJECT_NAME} PRIVATE "SHELL:-Xclang -fno-pch-timestamp")
endif()

target_link_libraries(${PROJECT_NAME} PRIVATE
jam_core
jam_events
jam_data_structures
jam_document
jam_web
jam_markdown
jam_style
jam_graphics
jam_gui_basics
jam_mermaid_diagram
jam_markdown_graphics
jam_terminal
jam_audio_basics
jam_audio_devices
jam_tui
)

if(MSVC)
    set_source_files_properties("${CAST_MODULE_PATH}/jam_graphics/jam_graphics_FreeType.cpp" PROPERTIES COMPILE_FLAGS "/wd4005 /wd4804")
else()
    set_source_files_properties("${CAST_MODULE_PATH}/jam_graphics/jam_graphics_FreeType.cpp" PROPERTIES COMPILE_FLAGS "-Wno-macro-redefined")
endif()
if(MSVC)
    set_source_files_properties("${CAST_MODULE_PATH}/jam_graphics/jam_graphics_FreeType.mm" PROPERTIES COMPILE_FLAGS "")
else()
    set_source_files_properties("${CAST_MODULE_PATH}/jam_graphics/jam_graphics_FreeType.mm" PROPERTIES COMPILE_FLAGS "-Wno-macro-redefined")
endif()
if(MSVC)
    set_source_files_properties("${CAST_MODULE_PATH}/jam_graphics/jam_graphics_HarfBuzz.cpp" PROPERTIES COMPILE_FLAGS "")
else()
    set_source_files_properties("${CAST_MODULE_PATH}/jam_graphics/jam_graphics_HarfBuzz.cpp" PROPERTIES COMPILE_FLAGS "-Wno-nontrivial-memcall")
endif()
if(MSVC)
    set_source_files_properties("${CAST_MODULE_PATH}/jam_vulkan/jam_vulkan.cpp" PROPERTIES COMPILE_FLAGS "")
else()
    set_source_files_properties("${CAST_MODULE_PATH}/jam_vulkan/jam_vulkan.cpp" PROPERTIES COMPILE_FLAGS "-Wno-nullability-completeness -Wno-nullability-extension -fno-strict-aliasing")
endif()
if(MSVC)
    set_source_files_properties("${CAST_MODULE_PATH}/jam_vulkan/jam_vulkan.mm" PROPERTIES COMPILE_FLAGS "")
else()
    set_source_files_properties("${CAST_MODULE_PATH}/jam_vulkan/jam_vulkan.mm" PROPERTIES COMPILE_FLAGS "-Wno-nullability-completeness -Wno-nullability-extension -fno-strict-aliasing")
endif()
