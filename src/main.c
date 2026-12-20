#include <math.h>
#include "raylib.h"
#include "canvas.h"
#include "renderer.h"
#include "tools.h"
#include "history.h"
#include "ui.h"
#include "palette.h"
#include "algorithms.h"

#define CANVAS_WIDTH  128
#define CANVAS_HEIGHT 128

int main(void)
{
    InitWindow(1000, 700, "Pixel Editor");
    SetTargetFPS(60);

    Canvas canvas = canvas_create(CANVAS_WIDTH, CANVAS_HEIGHT, WHITE);
    if (canvas.pixels == NULL) return 1;

    Renderer    renderer = renderer_create(&canvas);
    PencilState pencil   = { 0 };
    ShapeState  shape    = { 0 };
    History     history  = history_create(CANVAS_WIDTH, CANVAS_HEIGHT);
    Palette     palette  = palette_create();

    UiToolbar toolbar = ui_toolbar_create();
    ui_toolbar_add_tool(&toolbar, TOOL_PENCIL,  "Pencil");
    ui_toolbar_add_tool(&toolbar, TOOL_LINE,    "Line");
    ui_toolbar_add_tool(&toolbar, TOOL_RECT,    "Rect");
    ui_toolbar_add_tool(&toolbar, TOOL_ELLIPSE, "Ellipse");
    ui_toolbar_add_tool(&toolbar, TOOL_FILL,    "Fill");
    ui_toolbar_add_action(&toolbar, UI_ACTION_UNDO);
    ui_toolbar_add_action(&toolbar, UI_ACTION_REDO);
    ToolType tool = toolbar.selected;

    while (!WindowShouldClose())
    {
        Vector2 mouseScreen  = GetMousePosition();
        Vector2 mouseCanvasF = renderer_screen_to_canvas(&renderer, mouseScreen);
        int  cx     = (int)floorf(mouseCanvasF.x);
        int  cy     = (int)floorf(mouseCanvasF.y);
        bool inside = canvas_in_bounds(&canvas, cx, cy);

        Color currentColor = palette_current(&palette);

        toolbar.undoEnabled = history_can_undo(&history);
        toolbar.redoEnabled = history_can_redo(&history);
        ui_toolbar_update(&toolbar);
        palette_update(&palette);

        if (toolbar.selected != tool) tool = toolbar.selected;

        if (toolbar.pressedAction == UI_ACTION_UNDO) history_undo(&history, &canvas);
        if (toolbar.pressedAction == UI_ACTION_REDO) history_redo(&history, &canvas);
        if (IsKeyDown(KEY_LEFT_CONTROL) && IsKeyPressed(KEY_Z)) history_undo(&history, &canvas);
        if (IsKeyDown(KEY_LEFT_CONTROL) && IsKeyPressed(KEY_Y)) history_redo(&history, &canvas);

        Vector2 wheel = GetMouseWheelMoveV();
        if (!toolbar.hovered && !palette.hovered) {
            if (IsKeyDown(KEY_LEFT_CONTROL) || IsKeyDown(KEY_RIGHT_CONTROL)) {
                if (wheel.y != 0.0f) {
                    renderer_zoom_at(&renderer, mouseScreen, wheel.y > 0 ? 1.1f : 0.9f);
                }
            } else {
                renderer.offset.x += wheel.x * 32.0f;
                renderer.offset.y -= wheel.y * 32.0f;
            }
        }

        if (IsMouseButtonDown(MOUSE_MIDDLE_BUTTON)) {
            Vector2 delta = GetMouseDelta();
            renderer.offset.x += delta.x;
            renderer.offset.y += delta.y;
        }

        bool canDraw = inside && !toolbar.hovered && !palette.hovered;

        if (canDraw && IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
            history_begin_stroke(&history, &canvas);
            if (tool == TOOL_PENCIL) {
                pencil_press(&pencil, &canvas, cx, cy, currentColor);
            } else if (tool == TOOL_FILL) {
                algo_flood_fill(&canvas, cx, cy, currentColor);
                history_end_stroke(&history, &canvas);
            } else {
                shape_press(&shape, tool, &canvas, cx, cy);
            }
        }
        if (canDraw && IsMouseButtonDown(MOUSE_LEFT_BUTTON)) {
            if (tool == TOOL_PENCIL) pencil_move(&pencil, &canvas, cx, cy, currentColor);
            else                     shape_move(&shape, &canvas, cx, cy, currentColor);
        }
        if (IsMouseButtonReleased(MOUSE_LEFT_BUTTON)) {
            bool wasActive = pencil.active || shape.active;
            pencil_release(&pencil);
            shape_release(&shape);
            if (wasActive) history_end_stroke(&history, &canvas);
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

        ui_toolbar_draw(&toolbar);
        palette_draw(&palette);

        DrawRectangle(10, 66, 24, 24, currentColor);
        DrawRectangleLinesEx((Rectangle){ 10, 66, 24, 24 }, 1.0f, WHITE);
        DrawText(TextFormat("zoom: x%.0f | pos: %d,%d | 2 fingers = pan, pinch = zoom, Ctrl+Z/Y = undo/redo",
                 renderer.zoom, cx, cy), 42, 70, 20, LIGHTGRAY);
        EndDrawing();
    }

    history_free(&history);
    renderer_free(&renderer);
    canvas_free(&canvas);
    CloseWindow();
    return 0;
}