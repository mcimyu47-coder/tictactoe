@echo off
REM MinGW (g++) bilan yig'ish. Natija: krestik.exe
g++ -std=c++17 -O2 -mwindows -static-libgcc -static-libstdc++ main.cpp game.cpp logic.cpp render.cpp -o krestik.exe -lgdiplus -lgdi32 -luser32 -lole32
if %errorlevel%==0 (echo OK: krestik.exe tayyor) else (echo XATO)
pause
