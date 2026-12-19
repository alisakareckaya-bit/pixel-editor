@echo off
gcc src/*.c -o pixel_editor.exe -std=c11 -O2 -Wall -Wextra -Wno-missing-braces -lraylib -lopengl32 -lgdi32 -lwinmm
if %errorlevel% neq 0 (
    echo BUILD FAILED
    exit /b 1
)
echo BUILD OK