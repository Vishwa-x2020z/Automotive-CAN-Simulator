@echo off
cd /d "%~dp0"
call "%ProgramFiles%\Microsoft Visual Studio\2022\Community\Common7\Tools\VsDevCmd.bat" -arch=x64
cmake -S . -B build -G "NMake Makefiles" && cmake --build build && ctest --test-dir build --output-on-failure && build\sim.exe %*
pause
