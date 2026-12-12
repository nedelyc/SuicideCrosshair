@echo off
setlocal
title SUICIDE Crosshair Builder
color 0B
cls

echo ===================================================
echo  SUICIDE Crosshair - Diagnostic Build
echo ===================================================
echo.

echo [1/4] Проверка CMake...
where cmake >nul 2>nul
if %ERRORLEVEL% neq 0 (
    echo [!] ОШИБКА: CMake не найден в PATH.
    pause & exit /b
)
echo     OK.

echo [2/4] Проверка Git...
where git >nul 2>nul
if %ERRORLEVEL% neq 0 (
    echo [!] ОШИБКА: Git не найден в PATH.
    echo     Скачай с https://git-scm.com/download/win и установи.
    pause & exit /b
)
echo     OK.

echo [3/4] Поиск Visual Studio...
set "VS_GEN="
:: Проверяем 2022 через vswhere (стандартный путь)
if exist "%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe" (
    for /f "tokens=*" %%i in ('"%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe" -latest -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationVersion') do (
        set "VS_VER=%%i"
    )
)

if defined VS_VER (
    echo     Найдена Visual Studio версии: !VS_VER!
    if "!VS_VER:~0,2!"=="17" set "VS_GEN=Visual Studio 17 2022"
    if "!VS_VER:~0,2!"=="16" set "VS_GEN=Visual Studio 16 2019"
    if "!VS_VER:~0,2!"=="18" set "VS_GEN=Visual Studio 18 2026"
)

if not defined VS_GEN (
    echo [!] ОШИБКА: Visual Studio с компонентом C++ не найдена.
    echo     Открой Visual Studio Installer и установи компонент
    echo     "Разработка классических приложений на C++".
    pause & exit /b
)
echo     Используем генератор: %VS_GEN%

echo [4/4] Очистка и конфигурация...
if exist "build" rmdir /s /q build
mkdir build

cmake -B build -G "%VS_GEN%" -A x64
if %ERRORLEVEL% neq 0 (
    echo [!] ОШИБКА КОНФИГУРАЦИИ. Смотри текст ошибки выше.
    pause & exit /b
)

echo.
echo [*] Сборка (ждать 2-4 минуты)...
cmake --build build --config Release
if %ERRORLEVEL% neq 0 (
    echo [!] ОШИБКА КОМПИЛЯЦИИ. Смотри текст ошибки выше.
    pause & exit /b
)

echo.
echo ===================================================
echo  [УСПЕХ] Сборка завершена!
echo  Файл: build\Release\SuicideCrosshair.exe
echo ===================================================
pause
