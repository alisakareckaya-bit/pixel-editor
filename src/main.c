#include <stddef.h>
#include <math.h>
#include "raylib.h"
#include "canvas.h"
#include "renderer.h"
#include "tools.h"

#define CANVAS_WIDTH  32
#define CANVAS_HEIGHT 32

int main(void)
{
    InitWindow(1000, 700, "Pixel Editor");
    SetTargetFPS(60);

    Canvas   canvas   = canvas_create(CANVAS_WIDTH, CANVAS_HEIGHT, WHITE);
    if (canvas.pixels == NULL) return 1;

    Renderer    renderer = renderer_create(&canvas);
    PencilState pencil   = { 0 };
    Color       currentColor = RED;

    while (!WindowShouldClose())
    {
        Vector2 mouseCanvasF = renderer_screen_to_canvas(&renderer, GetMousePosition());
        int  cx     = (int)floorf(mouseCanvasF.x);
        int  cy     = (int)floorf(mouseCanvasF.y);
        bool inside = canvas_in_bounds(&canvas, cx, cy);


        float wheel = GetMouseWheelMove();
        if (wheel != 0.0f) {
            renderer_zoom_at(&renderer, GetMousePosition(), wheel > 0 ? 1.25f : 0.8f);
        }
        if (IsMouseButtonDown(MOUSE_MIDDLE_BUTTON)) {
            Vector2 delta = GetMouseDelta();
            renderer.offset.x += delta.x;
            renderer.offset.y += delta.y;
        }

        if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
            if (inside) pencil_press(&pencil, &canvas, cx, cy, currentColor);
        } else if (IsMouseButtonDown(MOUSE_LEFT_BUTTON)) {
            pencil_move(&pencil, &canvas, cx, cy, currentColor);
        }
        if (IsMouseButtonReleased(MOUSE_LEFT_BUTTON)) {
            pencil_release(&pencil);
        }

        renderer_sync_texture(&renderer, &canvas);

        BeginDrawing();
        ClearBackground((Color){ 40, 40, 40, 255 });
        renderer_draw(&renderer, &canvas);

        if (inside) {
            Rectangle cell = { renderer.offset.x + cx * renderer.zoom,
                               renderer.offset.y + cy * renderer.zoom,
                               renderer.zoom, renderer.zoom };
            DrawRectangleLinesEx(cell, 1.0f, (Color){ 255, 255, 0, 200 });
        }

        DrawText(TextFormat("zoom: x%.0f | pos: %d,%d | LMB = draw",
                 renderer.zoom, cx, cy), 10, 10, 20, LIGHTGRAY);
        EndDrawing();
    }

    renderer_free(&renderer);
    canvas_free(&canvas);
    CloseWindow();
    return 0;
}