cmake_minimum_required(VERSION 3.15)
project(SuicideCrosshair CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 1. Скачиваем ImGui
include(FetchContent)
FetchContent_Declare(
    imgui
    GIT_REPOSITORY https://github.com/ocornut/imgui.git
    GIT_TAG master
)
FetchContent_MakeAvailable(imgui)

# 2. Собираем наше приложение (включая файлы ImGui напрямую в него)
add_executable(SuicideCrosshair 
    main.cpp
    ${imgui_SOURCE_DIR}/imgui.cpp
    ${imgui_SOURCE_DIR}/imgui_draw.cpp
    ${imgui_SOURCE_DIR}/imgui_tables.cpp
    ${imgui_SOURCE_DIR}/imgui_widgets.cpp
    ${imgui_SOURCE_DIR}/backends/imgui_impl_dx11.cpp
    ${imgui_SOURCE_DIR}/backends/imgui_impl_win32.cpp
)

# 3. Указываем пути к заголовкам
target_include_directories(SuicideCrosshair PRIVATE
    ${imgui_SOURCE_DIR}
    ${imgui_SOURCE_DIR}/backends
)

# 4. Линкуем стандартные библиотеки Windows (без /MT, с обычным рантаймом)
target_link_libraries(SuicideCrosshair PRIVATE d3d11 dxgi dwmapi)

# 5. Настройки для MSVC: скрываем консоль
if (MSVC)
    target_link_options(SuicideCrosshair PRIVATE /SUBSYSTEM:WINDOWS /ENTRY:WinMainCRTStartup)
endif()
