$env:PICOTOOL_FETCH_FROM_GIT_PATH = Join-Path $env:LOCALAPPDATA "Pico\picotool"
$env:TEMP = Join-Path $env:LOCALAPPDATA "Temp"
$env:TMP = $env:TEMP

Remove-Item -Recurse -Force build
cmake -S . -B build -G "MinGW Makefiles" 
cmake --build build --target lcd