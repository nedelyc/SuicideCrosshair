@echo off
setlocal
title SUICIDE Crosshair Builder
color 0B

where cmake >nul 2>nul
if %ERRORLEVEL% neq 0 (
    echo [!] CMake не найден. Установи его с cmake.org и добавь в PATH.
    pause
    exit /b
)

if exist "build" rmdir /s /q build
mkdir build

echo [*] Конфигурация...
cmake -B build -A x64
if %ERRORLEVEL% neq 0 (
    echo [!] Ошибка конфигурации. Проверь Visual Studio 2022.
    pause
    exit /b
)

echo [*] Сборка...
cmake --build build --config Release
if %ERRORLEVEL% neq 0 (
    echo [!] Ошибка компиляции.
    pause
    exit /b
)

echo.
echo ===================================================
echo  [УСПЕХ] Сборка завершена!
echo  Файл: build\Release\SuicideCrosshair.exe
echo ===================================================
echo.
pause
