@echo off
setlocal
title SUICIDE Crosshair Builder
color 0B

where cmake >nul 2>nul
if %ERRORLEVEL% neq 0 (
    echo [!] CMake не найден. Установи его с cmake.org.
    pause
    exit /b
)

if exist "build" rmdir /s /q build
mkdir build

echo [*] Конфигурация с Visual Studio 2022...
:: Жестко указываем генератор 2022
cmake -B build -G "Visual Studio 17 2022" -A x64
if %ERRORLEVEL% neq 0 (
    echo.
    echo [!] ОШИБКА: Не удалось найти Visual Studio 2022.
    echo     Убедись, что она установлена с компонентами C++.
    pause
    exit /b
)

echo.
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
