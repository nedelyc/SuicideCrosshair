@echo off
setlocal
title SUICIDE Crosshair - Portable Build
color 0B

echo ===================================================
echo  SUICIDE Crosshair - Auto Build (No Install)
echo ===================================================

:: 1. Скачиваем портативный компилятор
if not exist "mingw64\bin\g++.exe" (
    echo [*] Скачиваем компилятор (MinGW)... Пожалуйста, подождите.
    powershell -Command "Invoke-WebRequest -Uri 'https://github.com/skeeto/w64devkit/releases/download/v2.0.0/w64devkit-2.0.0.zip' -OutFile 'w64devkit.zip'"
    echo [*] Распаковка...
    powershell -Command "Expand-Archive -Path 'w64devkit.zip' -DestinationPath '.' -Force"
    ren w64devkit mingw64
    del w64devkit.zip
)

:: 2. Компилируем
echo [*] Компиляция main.cpp...
mingw64\bin\g++.exe -O2 -static -mwindows main.cpp -o SuicideCrosshair.exe -lcomctl32 -lgdi32 -luser32

if %ERRORLEVEL% neq 0 (
    echo [!] ОШИБКА КОМПИЛЯЦИИ.
    pause
    exit /b
)

echo.
echo ===================================================
echo  [УСПЕХ] Сборка завершена!
echo  Файл: SuicideCrosshair.exe
echo ===================================================
echo.
echo Запускаем прицел...
start "" "SuicideCrosshair.exe"
pause
