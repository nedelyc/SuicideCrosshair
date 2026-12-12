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

echo [*] Поиск Visual Studio...
set "VS_GEN="

:: 1. Проверяем 2022
cmake -B build -G "Visual Studio 17 2022" -A x64 >nul 2>nul
if %ERRORLEVEL% equ 0 (
    set "VS_GEN=Visual Studio 17 2022"
    goto :build
)
echo    2022 не найдена или не настроена.

:: 2. Проверяем 2019
cmake -B build -G "Visual Studio 16 2019" -A x64 >nul 2>nul
if %ERRORLEVEL% equ 0 (
    set "VS_GEN=Visual Studio 16 2019"
    goto :build
)
echo    2019 не найдена или не настроена.

:: 3. Проверяем 2026 (если она есть, у неё номер 18)
cmake -B build -G "Visual Studio 18 2026" -A x64 >nul 2>nul
if %ERRORLEVEL% equ 0 (
    set "VS_GEN=Visual Studio 18 2026"
    goto :build
)
echo    2026 не найдена или не настроена.

:: Если ничего не нашли
echo.
echo ===================================================
echo [!] ОШИБКА: Ни одна версия Visual Studio не найдена.
echo 1. Открой Visual Studio Installer.
echo 2. Нажми "Изменить" напротив ЛЮБОЙ версии (2022 или 2026).
echo 3. Поставь галочку на "Разработка классических приложений на C++".
echo 4. После установки запусти build.bat снова.
echo ===================================================
pause
exit /b

:build
echo [*] Используем: %VS_GEN%
echo [*] Конфигурация...
cmake -B build -G "%VS_GEN%" -A x64
if %ERRORLEVEL% neq 0 (
    echo [!] Ошибка конфигурации.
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
