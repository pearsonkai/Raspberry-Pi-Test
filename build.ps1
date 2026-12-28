$env:PICOTOOL_FETCH_FROM_GIT_PATH = Join-Path $env:LOCALAPPDATA "Pico\picotool"

Remove-Item -Recurse -Force build
cmake -S . -B build -G "MinGW Makefiles" 
cmake --build build --target sort