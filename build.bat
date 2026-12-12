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

:: ВАЖНО: Мы жестко указываем генератор Visual Studio 17 2022.
:: Если у тебя Visual Studio 2019, замени "Visual Studio 17 2022" на "Visual Studio 16 2019".
echo [*] Конфигурация...
cmake -B build -G "Visual Studio 17 2022" -A x64
if %ERRORLEVEL% neq 0 (
    echo.
    echo ===================================================
    echo [!] ОШИБКА КОНФИГУРАЦИИ.
    echo 1. Убедись, что установлена Visual Studio 2022.
    echo 2. При установке отметь компонент "Разработка классических приложений на C++".
    echo ===================================================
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
