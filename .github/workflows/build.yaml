name: Build Crosshair
on: [push, workflow_dispatch]
jobs:
  build:
    runs-on: windows-latest
    steps:
      - uses: actions/checkout@v4
      
      - name: Setup MSBuild
        uses: microsoft/setup-msbuild@v1.3
        
      - name: Configure CMake
        run: cmake -B build -A x64
        
      - name: Build
        run: cmake --build build --config Release
        
      # Этот шаг ищет .exe по всей папке build и копирует его в корень
      - name: Find EXE
        run: |
          $exe = Get-ChildItem -Path build -Filter "SuicideCrosshair.exe" -Recurse | Select-Object -First 1
          if ($exe) {
            Copy-Item $exe.FullName -Destination .
            Write-Host "Found and copied: $($exe.FullName)"
          } else {
            Write-Error "EXE not found in build directory!"
            exit 1
          }

      - name: Upload EXE
        uses: actions/upload-artifact@v4
        with:
          name: SuicideCrosshair
          path: SuicideCrosshair.exe
