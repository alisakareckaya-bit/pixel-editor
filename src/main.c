#include <math.h>
#include "raylib.h"
#include "canvas.h"
#include "renderer.h"
#include "tools.h"
#include "history.h"
#include "ui.h"
#include "animation.h"
#include "timeline.h"
#include "colorpicker.h"
#include "algorithms.h"

#define CANVAS_WIDTH  128
#define CANVAS_HEIGHT 128

int main(void)
{
    SetConfigFlags(FLAG_WINDOW_RESIZABLE);
    InitWindow(1000, 700, "Pixel Editor");
    SetWindowSize(GetMonitorWidth(0) - 80, GetMonitorHeight(0) - 120);
    SetWindowPosition(40, 40);
    SetTargetFPS(60);

    Animation anim = animation_create(CANVAS_WIDTH, CANVAS_HEIGHT, BLANK);
    if (anim.frames[0].pixels == NULL) return 1;

    Canvas     *canvas   = animation_current(&anim);
    Renderer    renderer = renderer_create(canvas);
    PencilState pencil   = { 0 };
    ShapeState  shape    = { 0 };
    History     history  = history_create(CANVAS_WIDTH, CANVAS_HEIGHT);
    Timeline    timeline = timeline_create(CANVAS_WIDTH, CANVAS_HEIGHT);
    ColorPicker picker   = colorpicker_create();
    timeline_sync_frame(&timeline, 0, canvas);

    UiToolbar toolbar = ui_toolbar_create();
    ui_toolbar_add_tool(&toolbar, TOOL_PENCIL,   "Pencil");
    ui_toolbar_add_tool(&toolbar, TOOL_ERASER,   "Eraser");
    ui_toolbar_add_tool(&toolbar, TOOL_LINE,     "Line");
    ui_toolbar_add_tool(&toolbar, TOOL_RECT,     "Rect");
    ui_toolbar_add_tool(&toolbar, TOOL_ELLIPSE,  "Ellipse");
    ui_toolbar_add_tool(&toolbar, TOOL_TRIANGLE, "Tri");
    ui_toolbar_add_tool(&toolbar, TOOL_DIAMOND,  "Diamond");
    ui_toolbar_add_tool(&toolbar, TOOL_STAR,     "Star");
    ui_toolbar_add_tool(&toolbar, TOOL_FILL,     "Fill");
    ui_toolbar_add_action(&toolbar, UI_ACTION_UNDO);
    ui_toolbar_add_action(&toolbar, UI_ACTION_REDO);
    ui_toolbar_add_action(&toolbar, UI_ACTION_COLOR);
    ToolType tool = toolbar.selected;

    Color currentColor = RED;
    float playTimer = 0.0f;
    int lastW = GetScreenWidth();
    int lastH = GetScreenHeight();

    while (!WindowShouldClose())
    {

        if (GetScreenWidth() != lastW || GetScreenHeight() != lastH) {
            lastW = GetScreenWidth();
            lastH = GetScreenHeight();
            renderer.offset.x = (lastW - canvas->width  * renderer.zoom) / 2.0f;
            renderer.offset.y = (lastH - canvas->height * renderer.zoom) / 2.0f;
        }

        Vector2 mouseScreen  = GetMousePosition();
        Vector2 mouseCanvasF = renderer_screen_to_canvas(&renderer, mouseScreen);
        int  cx     = (int)floorf(mouseCanvasF.x);
        int  cy     = (int)floorf(mouseCanvasF.y);
        bool inside = canvas_in_bounds(canvas, cx, cy);

        toolbar.currentColor = currentColor;
        toolbar.undoEnabled = history_can_undo(&history) && !anim.playing;
        toolbar.redoEnabled = history_can_redo(&history) && !anim.playing;
        ui_toolbar_update(&toolbar);
        timeline_update(&timeline, &anim);

        if (toolbar.selected != tool) tool = toolbar.selected;

        bool consumeClick = false;
        bool pickerJustOpened = false;

        if (toolbar.pressedAction == UI_ACTION_COLOR) {
            if (picker.open) {
                picker.open = false;
            } else {
                colorpicker_open(&picker, currentColor);
                pickerJustOpened = true;
            }
            consumeClick = true;
        }

        if (picker.open && !pickerJustOpened) {
            colorpicker_update(&picker, mouseScreen);
            if (picker.wantClose) {
                picker.open = false;
            } else {
                if (picker.hovered) consumeClick = true;
                currentColor = colorpicker_color(&picker);
            }
        } else if (picker.open) {
            currentColor = colorpicker_color(&picker);
        }

        if (!anim.playing) {
            if (toolbar.pressedAction == UI_ACTION_UNDO) history_undo(&history, canvas);
            if (toolbar.pressedAction == UI_ACTION_REDO) history_redo(&history, canvas);
            if (IsKeyDown(KEY_LEFT_CONTROL) && IsKeyPressed(KEY_Z)) history_undo(&history, canvas);
            if (IsKeyDown(KEY_LEFT_CONTROL) && IsKeyPressed(KEY_Y)) history_redo(&history, canvas);
        }

        if (timeline.playClicked) {
            anim.playing = !anim.playing;
            playTimer = 0.0f;
        }
        if (timeline.fpsDownClicked && anim.fps > 1) anim.fps--;
        if (timeline.fpsUpClicked && anim.fps < 24) anim.fps++;

        if (anim.playing) {
            playTimer += GetFrameTime();
            float interval = 1.0f / (float)anim.fps;
            while (playTimer >= interval) {
                playTimer -= interval;
                anim.current = (anim.current + 1) % anim.count;
                canvas = animation_current(&anim);
                history_reset(&history);
            }
        }

        bool strokeActive = pencil.active || shape.active;

        if (!strokeActive && !anim.playing) {
            if (timeline.clickedFrame >= 0 && timeline.clickedFrame != anim.current) {
                animation_select(&anim, timeline.clickedFrame);
                canvas = animation_current(&anim);
                history_reset(&history);
            }
            if (timeline.addClicked && animation_add_frame(&anim)) {
                canvas = animation_current(&anim);
                history_reset(&history);
                for (int i = 0; i < anim.count; i++) {
                    timeline_sync_frame(&timeline, i, animation_frame(&anim, i));
                }
            }
            if (timeline.delClicked && animation_remove_frame(&anim, anim.current)) {
                canvas = animation_current(&anim);
                history_reset(&history);
                for (int i = 0; i < anim.count; i++) {
                    timeline_sync_frame(&timeline, i, animation_frame(&anim, i));
                }
            }
        }

        Vector2 wheel = GetMouseWheelMoveV();
        if (!toolbar.hovered && !timeline.hovered && !(picker.open && picker.hovered)) {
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

        bool canDraw = inside && !toolbar.hovered && !timeline.hovered &&
                       !consumeClick && !anim.playing &&
                       !(picker.open && picker.hovered);

        Color strokeColor = (tool == TOOL_ERASER) ? BLANK : currentColor;

        if (canDraw && IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
            history_begin_stroke(&history, canvas);
            if (tool == TOOL_PENCIL || tool == TOOL_ERASER) {
                pencil_press(&pencil, canvas, cx, cy, strokeColor);
            } else if (tool == TOOL_FILL) {
                algo_flood_fill(canvas, cx, cy, currentColor);
                history_end_stroke(&history, canvas);
            } else {
                shape_press(&shape, tool, canvas, cx, cy);
            }
        }
        if (canDraw && IsMouseButtonDown(MOUSE_LEFT_BUTTON)) {
            if (tool == TOOL_PENCIL || tool == TOOL_ERASER) {
                pencil_move(&pencil, canvas, cx, cy, strokeColor);
            } else {
                shape_move(&shape, canvas, cx, cy, currentColor);
            }
        }
        if (IsMouseButtonReleased(MOUSE_LEFT_BUTTON)) {
            bool wasActive = pencil.active || shape.active;
            pencil_release(&pencil);
            shape_release(&shape);
            if (wasActive) history_end_stroke(&history, canvas);
        }

        renderer_sync_texture(&renderer, canvas);
        timeline_sync_frame(&timeline, anim.current, canvas);

        BeginDrawing();
        ClearBackground((Color){ 40, 40, 40, 255 });
        renderer_draw(&renderer, canvas);

        if (inside && !anim.playing) {
            Rectangle cell = { renderer.offset.x + cx * renderer.zoom,
                               renderer.offset.y + cy * renderer.zoom,
                               renderer.zoom, renderer.zoom };
            DrawRectangleLinesEx(cell, 1.0f, (Color){ 255, 255, 0, 200 });
        }

        ui_toolbar_draw(&toolbar);
        timeline_draw(&timeline, &anim);

        DrawText(TextFormat("zoom: x%.0f | pos: %d,%d | frame: %d/%d | %s | Ctrl+Z/Y undo/redo",
                 renderer.zoom, cx, cy, anim.current + 1, anim.count,
                 anim.playing ? "PLAYING" : "editing"), 10, 48, 20, LIGHTGRAY);
        colorpicker_draw(&picker);
        EndDrawing();
    }

    colorpicker_free(&picker);
    timeline_free(&timeline);
    history_free(&history);
    renderer_free(&renderer);
    animation_free(&anim);
    CloseWindow();
    return 0;
}