@echo off
setlocal
title SUICIDE Crosshair Builder
color 0B
cls

echo ===================================================
echo  SUICIDE Crosshair - Build for VS 2026
echo ===================================================
echo.

where cmake >nul 2>nul
if %ERRORLEVEL% neq 0 ( echo [!] CMake не найден. & pause & exit /b )

where git >nul 2>nul
if %ERRORLEVEL% neq 0 ( echo [!] Git не найден. & pause & exit /b )

if exist "build" rmdir /s /q build
mkdir build

echo [*] Конфигурация с Visual Studio 18 2026...
cmake -B build -G "Visual Studio 18 2026" -A x64
if %ERRORLEVEL% neq 0 (
    echo.
    echo [!] ОШИБКА КОНФИГУРАЦИИ.
    echo 1. Убедись, что в Visual Studio Installer стоит компонент "Разработка классических приложений на C++".
    echo 2. Если ошибка сохраняется, попробуй версию 17 (2022), если она тоже установлена.
    pause & exit /b
)

echo.
echo [*] Сборка...
cmake --build build --config Release
if %ERRORLEVEL% neq 0 (
    echo [!] ОШИБКА КОМПИЛЯЦИИ.
    pause & exit /b
)

echo.
echo ===================================================
echo  [УСПЕХ] Сборка завершена!
echo  Файл: build\Release\SuicideCrosshair.exe
echo ===================================================
pause
