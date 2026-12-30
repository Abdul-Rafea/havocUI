cmake_minimum_required(VERSION 3.20)

# ROOT is the modular source tree and OUTPUT is the generated distributable header.
if(NOT DEFINED ROOT OR NOT DEFINED OUTPUT)
    message(FATAL_ERROR "ROOT and OUTPUT must be provided.")
endif()

file(REAL_PATH "${ROOT}" ROOT)
get_filename_component(OUTPUT_DIR "${OUTPUT}" DIRECTORY)
file(MAKE_DIRECTORY "${OUTPUT_DIR}")
set_property(GLOBAL PROPERTY HAVOCUI_EXPANDED_FILES "")

function(havocui_expand_file INPUT OUTPUT_VARIABLE)
    file(REAL_PATH "${INPUT}" _absolute_path)
    file(RELATIVE_PATH _relative_path "${ROOT}" "${_absolute_path}")
    string(REPLACE "\\" "/" _relative_path "${_relative_path}")
    set(_repeatable FALSE)
    # This header keeps its implementation section outside its include guard.
    if(_relative_path STREQUAL "imgui/imstb_textedit.h")
        set(_repeatable TRUE)
    endif()

    get_property(_expanded_files GLOBAL PROPERTY HAVOCUI_EXPANDED_FILES)
    if(_absolute_path IN_LIST _expanded_files AND NOT _repeatable)
        set("${OUTPUT_VARIABLE}" "" PARENT_SCOPE)
        return()
    endif()
    if(NOT _repeatable)
        set_property(GLOBAL APPEND PROPERTY HAVOCUI_EXPANDED_FILES "${_absolute_path}")
    endif()

    get_filename_component(_directory "${_absolute_path}" DIRECTORY)
    file(READ "${_absolute_path}" _source)
    string(LENGTH "${_source}" _source_length)
    set(_position 0)
    set(_line_number 1)
    # Keep compiler diagnostics mapped back to the original modular source file.
    set(_expanded "#line 1 \"${_relative_path}\"\n")

    while(_position LESS _source_length)
        string(SUBSTRING "${_source}" ${_position} -1 _remaining)
        string(FIND "${_remaining}" "\n" _newline)
        if(_newline EQUAL -1)
            set(_line "${_remaining}")
            set(_next_position "${_source_length}")
            set(_has_newline FALSE)
        else()
            string(SUBSTRING "${_remaining}" 0 ${_newline} _line)
            math(EXPR _next_position "${_position} + ${_newline} + 1")
            set(_has_newline TRUE)
        endif()

        # Inline quoted files from this repository; leave SDK and other system includes intact.
        if(_line MATCHES "^[ \t]*#[ \t]*include[ \t]*\"([^\"]+)\"")
            set(_include "${CMAKE_MATCH_1}")
            set(_resolved "")
            foreach(_base "${_directory}" "${ROOT}" "${ROOT}/imgui")
                if(EXISTS "${_base}/${_include}")
                    file(REAL_PATH "${_base}/${_include}" _candidate)
                    file(RELATIVE_PATH _candidate_relative "${ROOT}" "${_candidate}")
                    if(NOT IS_ABSOLUTE "${_candidate_relative}" AND NOT _candidate_relative MATCHES "^\\.\\.(/|$)")
                        set(_resolved "${_candidate}")
                        break()
                    endif()
                endif()
            endforeach()

            if(_resolved)
                havocui_expand_file("${_resolved}" _included_source)
                string(APPEND _expanded "${_included_source}\n")
                math(EXPR _restore_line "${_line_number} + 1")
                string(APPEND _expanded "#line ${_restore_line} \"${_relative_path}\"\n")
            else()
                string(APPEND _expanded "${_line}\n")
            endif()
        else()
            string(APPEND _expanded "${_line}\n")
        endif()

        set(_position "${_next_position}")
        math(EXPR _line_number "${_line_number} + 1")
        if(NOT _has_newline)
            break()
        endif()
    endwhile()

    set("${OUTPUT_VARIABLE}" "${_expanded}" PARENT_SCOPE)
endfunction()

# Public declarations must appear before the implementation code in the generated header.
havocui_expand_file("${ROOT}/havocUI" _public_header)

set(_output "#pragma once\n// Generated file. Edit the modular sources and regenerate this header.\n")
string(APPEND _output "#if defined(HAVOCUI_IMPLEMENTATION) && !defined(IMGUI_DEFINE_MATH_OPERATORS)\n")
string(APPEND _output "#define IMGUI_DEFINE_MATH_OPERATORS\n#endif\n")
string(APPEND _output "${_public_header}\n")
# Only the translation unit that defines HAVOCUI_IMPLEMENTATION receives these definitions.
string(APPEND _output "#ifdef HAVOCUI_IMPLEMENTATION\n#ifndef HAVOCUI_IMPLEMENTED\n#define HAVOCUI_IMPLEMENTED\n")
string(APPEND _output "#if defined(_MSC_VER)\n")
string(APPEND _output "#pragma comment(lib, \"d3d11.lib\")\n")
string(APPEND _output "#pragma comment(lib, \"d3dcompiler.lib\")\n")
string(APPEND _output "#pragma comment(lib, \"dxgi.lib\")\n")
string(APPEND _output "#pragma comment(lib, \"windowscodecs.lib\")\n")
string(APPEND _output "#pragma comment(lib, \"ole32.lib\")\n")
string(APPEND _output "#pragma comment(lib, \"dwmapi.lib\")\n")
string(APPEND _output "#endif\n")

set(_implementation_sources
    src/havocUI.cpp
    imgui/imgui.cpp
    imgui/imgui_draw.cpp
    imgui/imgui_tables.cpp
    imgui/imgui_widgets.cpp
    imgui/backends/imgui_impl_win32.cpp
    imgui/backends/imgui_impl_dx11.cpp
)
# Keep implementation sources in dependency order and emit each only once.
foreach(_source IN LISTS _implementation_sources)
    havocui_expand_file("${ROOT}/${_source}" _implementation)
    string(APPEND _output "\n${_implementation}\n")
endforeach()

string(APPEND _output "#endif\n#endif\n")
file(WRITE "${OUTPUT}" "${_output}")
message(STATUS "Generated single-header distribution: ${OUTPUT}")
