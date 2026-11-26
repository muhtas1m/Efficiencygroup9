@echo off
rem Builds calc.exe from the four C files and starts it.
rem Needs gcc (MinGW-w64) on the PATH. Double-click this file, or run it
rem from the project folder (the folder that holds src, data, results, matlab).
cd /d "%~dp0"
gcc -Wall -std=c99 -o calc.exe src\main.c src\heat.c src\heatpump.c src\cost.c -lm
if errorlevel 1 goto failed
echo Build complete. Starting the calculator...
calc.exe
goto end
:failed
echo Build failed. Check that gcc (MinGW-w64) is installed and on the PATH.
:end
pause
