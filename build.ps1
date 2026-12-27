Remove-Item -Recurse -Force build
cmake -S . -B build -G "MinGW Makefiles" 
cmake --build build