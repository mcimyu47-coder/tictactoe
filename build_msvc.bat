@echo off
REM Visual Studio (Developer Command Prompt) bilan yig'ish
cl /EHsc /std:c++17 /O2 /utf-8 main.cpp game.cpp logic.cpp render.cpp /Fe:krestik.exe /link /SUBSYSTEM:WINDOWS gdiplus.lib gdi32.lib user32.lib
pause
