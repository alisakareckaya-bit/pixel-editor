@echo off
gcc src/*.c third_party/lodepng/lodepng.c -Ithird_party/lodepng -o pixel_editor.exe -std=c11 -O2 -Wall -Wextra -Wno-missing-braces -lraylib -lopengl32 -lgdi32 -lwinmm -lcomdlg32
if %errorlevel% neq 0 (
    echo BUILD FAILED
    exit /b 1
)
echo BUILD OK