@echo off
setlocal
title SUICIDE Crosshair Builder
color 0B
cls

echo ===================================================
echo  SUICIDE Crosshair - Auto Build System
echo ===================================================
echo.

:: 1. Проверка CMake
where cmake >nul 2>nul
if %ERRORLEVEL% neq 0 (
    echo [!] ОШИБКА: CMake не установлен или не добавлен в PATH.
    echo     Скачай его с https://cmake.org/download/ и при установке выбери "Add to PATH".
    pause
    exit /b
)

:: 2. Очистка старой сборки
if exist "build" (
    echo [*] Очистка старой папки build...
    rmdir /s /q build
)
mkdir build

:: 3. Конфигурация
echo [*] Конфигурация CMake (Visual Studio 2022 x64)...
cmake -B build -G "Visual Studio 17 2022" -A x64
if %ERRORLEVEL% neq 0 (
    echo [!] ОШИБКА: Не удалось сконфигурировать проект. Проверь, установлена ли Visual Studio 2022.
    pause
    exit /b
)

:: 4. Сборка
echo.
echo [*] Сборка проекта (Release)...
cmake --build build --config Release
if %ERRORLEVEL% neq 0 (
    echo [!] ОШИБКА: Компиляция не удалась. Смотри текст ошибки выше.
    pause
    exit /b
)

:: 5. Поиск и запуск EXE
echo.
echo [*] Поиск готового файла...
set "EXE_PATH="
for /r "build" %%f in (SuicideCrosshair.exe) do (
    set "EXE_PATH=%%f"
)

if defined EXE_PATH (
    echo ===================================================
    echo  [УСПЕХ] Сборка завершена!
    echo  Файл: !EXE_PATH!
    echo ===================================================
    echo.
    echo Запуск SUICIDE Crosshair...
    start "" "!EXE_PATH!"
) else (
    echo [!] ОШИБКА: EXE не найден. Проверь папку build вручную.
)

pause
