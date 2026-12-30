@echo off
setlocal
cd /d "%~dp0"
call "%ProgramFiles%\Microsoft Visual Studio\2022\Community\Common7\Tools\VsDevCmd.bat" -arch=x64
if errorlevel 1 goto fail
cd /d "%~dp0"
set opts=/nologo /EHsc /std:c++17 /W4 /WX /I.
cl %opts% main.cpp ECU.cpp CANCodec.cpp /Fe:sim.exe || goto fail
cl %opts% tests\priority.cpp /Fe:priority.exe || goto fail
cl %opts% tests\diagnostics.cpp CANCodec.obj /Fe:diagnostics.exe || goto fail
priority.exe && diagnostics.exe && sim.exe --normal --fast >nul && sim.exe %* || goto fail
pause
exit /b 0
:fail
echo Build or test failed.
pause
exit /b 1
