cmake_minimum_required(VERSION 3.20)

project(havocUI LANGUAGES CXX)

# The runtime currently uses Win32, DirectX 11, and Windows Imaging Component.
if(NOT WIN32)
    message(FATAL_ERROR "Havoc UI currently requires Windows, DirectX 11, and WIC.")
endif()

# The distributable header is regenerated from the modular source tree.
set(HAVOCUI_GENERATED_HEADER "${CMAKE_CURRENT_SOURCE_DIR}/dist/havocUI.hpp")

# Track modular headers so edits trigger another amalgamation.
file(GLOB_RECURSE HAVOCUI_PUBLIC_HEADERS CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/backend/*.hpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/components/*.hpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/imgui/*.h"
)

# Expand project includes and append the implementation behind its one-TU macro.
add_custom_command(
    OUTPUT "${HAVOCUI_GENERATED_HEADER}"
    COMMAND "${CMAKE_COMMAND}"
        "-DROOT=${CMAKE_CURRENT_SOURCE_DIR}"
        "-DOUTPUT=${HAVOCUI_GENERATED_HEADER}"
        -P "${CMAKE_CURRENT_SOURCE_DIR}/tools/amalgamate.cmake"
    DEPENDS
        "${CMAKE_CURRENT_SOURCE_DIR}/tools/amalgamate.cmake"
        "${CMAKE_CURRENT_SOURCE_DIR}/havocUI"
        "${CMAKE_CURRENT_SOURCE_DIR}/global.hpp"
        "${CMAKE_CURRENT_SOURCE_DIR}/src/havocUI.cpp"
        "${CMAKE_CURRENT_SOURCE_DIR}/imgui/imgui.cpp"
        "${CMAKE_CURRENT_SOURCE_DIR}/imgui/imgui_draw.cpp"
        "${CMAKE_CURRENT_SOURCE_DIR}/imgui/imgui_tables.cpp"
        "${CMAKE_CURRENT_SOURCE_DIR}/imgui/imgui_widgets.cpp"
        "${CMAKE_CURRENT_SOURCE_DIR}/imgui/backends/imgui_impl_win32.cpp"
        "${CMAKE_CURRENT_SOURCE_DIR}/imgui/backends/imgui_impl_dx11.cpp"
        ${HAVOCUI_PUBLIC_HEADERS}
    VERBATIM
)

add_custom_target(havocUI_amalgamate DEPENDS "${HAVOCUI_GENERATED_HEADER}")

add_executable(havocUI_test WIN32
    test/test.cpp
    "${HAVOCUI_GENERATED_HEADER}"
)
add_dependencies(havocUI_test havocUI_amalgamate)
target_include_directories(havocUI_test PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/dist")
target_compile_features(havocUI_test PRIVATE cxx_std_17)
target_compile_definitions(havocUI_test PRIVATE UNICODE _UNICODE)
# These system libraries are also auto-linked by the generated header on MSVC.
target_link_libraries(havocUI_test PRIVATE
    d3d11
    d3dcompiler
    dxgi
    windowscodecs
    ole32
    dwmapi
)
set_property(TARGET havocUI_test PROPERTY VS_DEBUGGER_WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}")
