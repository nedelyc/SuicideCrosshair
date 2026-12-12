@echo off
setlocal
title SUICIDE Crosshair Builder
color 0B
cls

echo ===================================================
echo  SUICIDE Crosshair - ImGui Build System
echo ===================================================
echo.

where cmake >nul 2>nul
if %ERRORLEVEL% neq 0 ( echo [!] CMake не найден. & pause & exit /b )

where git >nul 2>nul
if %ERRORLEVEL% neq 0 ( echo [!] Git не найден. Скачай с git-scm.com & pause & exit /b )

if exist "build" rmdir /s /q build
mkdir build

echo [*] Поиск Visual Studio...
set "VS_GEN="
cmake -B build -G "Visual Studio 17 2022" -A x64 >nul 2>nul
if %ERRORLEVEL% equ 0 ( set "VS_GEN=Visual Studio 17 2022" & goto :build )
cmake -B build -G "Visual Studio 16 2019" -A x64 >nul 2>nul
if %ERRORLEVEL% equ 0 ( set "VS_GEN=Visual Studio 16 2019" & goto :build )
cmake -B build -G "Visual Studio 18 2026" -A x64 >nul 2>nul
if %ERRORLEVEL% equ 0 ( set "VS_GEN=Visual Studio 18 2026" & goto :build )

echo [!] Visual Studio не найдена. Установи VS с компонентом C++.
pause
exit /b

:build
echo [*] Конфигурация через %VS_GEN%...
cmake -B build -G "%VS_GEN%" -A x64
if %ERRORLEVEL% neq 0 ( echo [!] Ошибка конфигурации. & pause & exit /b )

echo [*] Сборка...
cmake --build build --config Release
if %ERRORLEVEL% neq 0 ( echo [!] Ошибка компиляции. & pause & exit /b )

echo.
echo ===================================================
echo  [УСПЕХ] Сборка завершена!
echo  Файл: build\Release\SuicideCrosshair.exe
echo ===================================================
pause
