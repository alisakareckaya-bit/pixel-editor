#include "raylib.h"

int main(void)
{
    InitWindow(1000, 700, "Pixel Editor - setup test");
    SetTargetFPS(60);

    while (!WindowShouldClose())
    {
        BeginDrawing();
        ClearBackground(RAYWHITE);
        DrawText("Environment OK!", 380, 320, 30, DARKGRAY);
        EndDrawing();
    }

    CloseWindow();
    return 0;
}