@echo off
echo =========================================
echo   SUICIDE Crosshair Build Script
echo =========================================

:: 1. Проверка на наличие CMake
cmake --version >nul 2>&1
if %ERRORLEVEL% neq 0 (
    echo [ERROR] CMake not found. Please install it.
    pause
    exit /b
)

:: 2. Конфигурация проекта
echo [*] Configuring CMake...
cmake -B build -A x64

:: 3. Сборка
echo [*] Building Project...
cmake --build build --config Release

:: 4. Поиск и открытие папки с EXE
echo [*] Opening output folder...
if exist "build\Release\SuicideCrosshair.exe" (
    echo [SUCCESS] Build complete!
    explorer "build\Release"
) else (
    echo [WARNING] Build finished, but EXE not found at standard path.
    echo Searching for EXE...
    for /r "build" %%f in (SuicideCrosshair.exe) do (
        echo [FOUND] %%f
        explorer "%%~dpf"
        goto :end
    )
    echo [ERROR] EXE not found anywhere in build folder.
)

:end
pause
