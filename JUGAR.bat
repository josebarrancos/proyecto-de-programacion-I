@echo off
cd /d "%~dp0"
set "PATH=C:\msys64\ucrt64\bin;%PATH%"
g++ cuatro_en_raya.cpp -o cuatro_en_raya.exe -lraylib -lopengl32 -lgdi32 -lwinmm
if errorlevel 1 (
    echo No se pudo compilar. Revisa si instalaste raylib.
    pause
    exit /b
)
cuatro_en_raya.exe
if errorlevel 1 pause
