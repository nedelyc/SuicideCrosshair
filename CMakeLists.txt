cmake_minimum_required(VERSION 3.15)
project(SuicideCrosshair CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)
FetchContent_Declare(
    imgui
    GIT_REPOSITORY https://github.com/ocornut/imgui.git
    GIT_TAG master
)
FetchContent_MakeAvailable(imgui)

add_library(imgui STATIC
    ${imgui_SOURCE_DIR}/imgui.cpp
    ${imgui_SOURCE_DIR}/imgui_draw.cpp
    ${imgui_SOURCE_DIR}/imgui_tables.cpp
    ${imgui_SOURCE_DIR}/imgui_widgets.cpp
    ${imgui_SOURCE_DIR}/backends/imgui_impl_dx11.cpp
    ${imgui_SOURCE_DIR}/backends/imgui_impl_win32.cpp
)

target_include_directories(imgui PUBLIC
    ${imgui_SOURCE_DIR}
    ${imgui_SOURCE_DIR}/backends
)

target_link_libraries(imgui PUBLIC d3d11 dxgi dwmapi)

add_executable(SuicideCrosshair main.cpp)
target_link_libraries(SuicideCrosshair PRIVATE imgui d3d11 dxgi dwmapi libcmt)

if (MSVC)
    target_link_options(SuicideCrosshair PRIVATE /SUBSYSTEM:WINDOWS /ENTRY:WinMainCRTStartup)
    target_compile_options(SuicideCrosshair PRIVATE /MT)
endif()
