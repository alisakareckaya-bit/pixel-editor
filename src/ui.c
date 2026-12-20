#include "ui.h"
#include <stddef.h>
#define UI_MARGIN 8
#define UI_BUTTON_PADDING 14
#define UI_ACTION_BUTTON_WIDTH 44
#define UI_GROUP_GAP 12
#define UI_ROW2_Y (UI_MARGIN + UI_BUTTON_HEIGHT + 6)
#define UI_SIZE_BTN 24

UiToolbar ui_toolbar_create(void)
{
    UiToolbar tb = { 0 };
    tb.selected      = TOOL_PENCIL;
    tb.pressedAction = UI_ACTION_NONE;
    tb.currentColor  = RED;
    tb.brushSize     = 1;
    return tb;
}

void ui_toolbar_add_tool(UiToolbar *tb, ToolType tool, const char *label)
{
    if (tb->count >= UI_TOOLBAR_MAX_BUTTONS) return;
    UiButton *b = &tb->buttons[tb->count++];
    b->kind  = UI_BUTTON_TOOL;
    b->value = tool;
    b->label = label;
}

void ui_toolbar_add_action(UiToolbar *tb, int action)
{
    if (tb->count >= UI_TOOLBAR_MAX_BUTTONS) return;
    UiButton *b = &tb->buttons[tb->count++];
    b->kind  = UI_BUTTON_ACTION;
    b->value = action;
    b->label = NULL;
}

static float ui_button_width(const UiButton *b)
{
    if (b->kind == UI_BUTTON_TOOL)   return (float)MeasureText(b->label, 20) + UI_BUTTON_PADDING * 2;
    if (b->value == UI_ACTION_COLOR) return (float)UI_BUTTON_HEIGHT;
    if (b->value == UI_ACTION_CLEAR) return (float)MeasureText("Clear", 20) + UI_BUTTON_PADDING * 2;
    return (float)UI_ACTION_BUTTON_WIDTH;
}

static void ui_toolbar_layout(UiToolbar *tb)
{
    float x = UI_MARGIN;
    for (int i = 0; i < tb->count; i++) {
        UiButton *b = &tb->buttons[i];
        if (i > 0 && b->kind != tb->buttons[i - 1].kind) x += UI_GROUP_GAP;
        float w = ui_button_width(b);
        b->rect = (Rectangle){ x, UI_MARGIN, w, UI_BUTTON_HEIGHT };
        x += w + UI_MARGIN;
    }

    float x2 = UI_MARGIN + 52;
    tb->sizeDownBtn = (Rectangle){ x2, UI_ROW2_Y, UI_SIZE_BTN, UI_SIZE_BTN };
    x2 += UI_SIZE_BTN + 4;
    tb->sizeLabel   = (Rectangle){ x2, UI_ROW2_Y, 40, UI_SIZE_BTN };
    x2 += 40 + 4;
    tb->sizeUpBtn   = (Rectangle){ x2, UI_ROW2_Y, UI_SIZE_BTN, UI_SIZE_BTN };
    x2 += UI_SIZE_BTN + 16;

    tb->saveBtn   = (Rectangle){ x2, UI_ROW2_Y, (float)MeasureText("Save", 16) + 20, UI_SIZE_BTN };
    x2 += tb->saveBtn.width + 6;
    tb->loadBtn   = (Rectangle){ x2, UI_ROW2_Y, (float)MeasureText("Load", 16) + 20, UI_SIZE_BTN };
    x2 += tb->loadBtn.width + 6;
    tb->exportBtn = (Rectangle){ x2, UI_ROW2_Y, (float)MeasureText("Export", 16) + 20, UI_SIZE_BTN };
}

void ui_toolbar_update(UiToolbar *tb)
{
    ui_toolbar_layout(tb);

    Vector2 mouse = GetMousePosition();
    bool pressed = IsMouseButtonPressed(MOUSE_LEFT_BUTTON);

    tb->hovered         = false;
    tb->pressedAction   = UI_ACTION_NONE;
    tb->sizeDownClicked = false;
    tb->sizeUpClicked   = false;

    for (int i = 0; i < tb->count; i++) {
        const UiButton *b = &tb->buttons[i];
        if (!CheckCollisionPointRec(mouse, b->rect)) continue;

        tb->hovered = true;
        if (!pressed) continue;

        if (b->kind == UI_BUTTON_TOOL) {
            tb->selected = (ToolType)b->value;
        } else if (b->value == UI_ACTION_UNDO && tb->undoEnabled) {
            tb->pressedAction = UI_ACTION_UNDO;
        } else if (b->value == UI_ACTION_REDO && tb->redoEnabled) {
            tb->pressedAction = UI_ACTION_REDO;
        } else if (b->value == UI_ACTION_COLOR) {
            tb->pressedAction = UI_ACTION_COLOR;
        } else if (b->value == UI_ACTION_CLEAR) {
            tb->pressedAction = UI_ACTION_CLEAR;
        }
    }

    if (CheckCollisionPointRec(mouse, tb->sizeDownBtn)) {
        tb->hovered = true;
        if (pressed) tb->sizeDownClicked = true;
    }
    if (CheckCollisionPointRec(mouse, tb->sizeUpBtn)) {
        tb->hovered = true;
        if (pressed) tb->sizeUpClicked = true;
    }
    if (CheckCollisionPointRec(mouse, tb->saveBtn)) {
        tb->hovered = true;
        if (pressed) tb->pressedAction = UI_ACTION_SAVE;
    }
    if (CheckCollisionPointRec(mouse, tb->loadBtn)) {
        tb->hovered = true;
        if (pressed) tb->pressedAction = UI_ACTION_LOAD;
    }
    if (CheckCollisionPointRec(mouse, tb->exportBtn)) {
        tb->hovered = true;
        if (pressed) tb->pressedAction = UI_ACTION_EXPORT;
    }
}

static void ui_draw_undo_icon(Rectangle r, Color col)
{
    float cy = r.y + r.height / 2;
    Vector2 tip = { r.x + 14, cy };
    DrawLineEx((Vector2){ r.x + 30, cy }, tip, 2.0f, col);
    DrawLineEx((Vector2){ r.x + 20, cy - 5 }, tip, 2.0f, col);
    DrawLineEx((Vector2){ r.x + 20, cy + 5 }, tip, 2.0f, col);
}

static void ui_draw_redo_icon(Rectangle r, Color col)
{
    float cy = r.y + r.height / 2;
    Vector2 tip = { r.x + 30, cy };
    DrawLineEx((Vector2){ r.x + 14, cy }, tip, 2.0f, col);
    DrawLineEx((Vector2){ r.x + 24, cy - 5 }, tip, 2.0f, col);
    DrawLineEx((Vector2){ r.x + 24, cy + 5 }, tip, 2.0f, col);
}

static void ui_draw_small_button(Rectangle r, const char *label, Vector2 mouse)
{
    bool hover = CheckCollisionPointRec(mouse, r);
    DrawRectangleRec(r, hover ? (Color){ 95, 95, 95, 255 } : (Color){ 70, 70, 70, 255 });
    DrawRectangleLinesEx(r, 1.0f, (Color){ 25, 25, 25, 255 });
    float tw = (float)MeasureText(label, 16);
    DrawText(label, (int)(r.x + (r.width - tw) / 2), (int)(r.y + 4), 16, WHITE);
}

void ui_toolbar_draw(const UiToolbar *tb)
{
    Vector2 mouse = GetMousePosition();

    for (int i = 0; i < tb->count; i++) {
        const UiButton *b = &tb->buttons[i];
        bool hover = CheckCollisionPointRec(mouse, b->rect);

        bool enabled = true;
        if (b->kind == UI_BUTTON_ACTION &&
            b->value != UI_ACTION_COLOR && b->value != UI_ACTION_CLEAR) {
            enabled = (b->value == UI_ACTION_UNDO) ? tb->undoEnabled : tb->redoEnabled;
        }

        Color bg = (Color){ 70, 70, 70, 255 };
        if (b->kind == UI_BUTTON_TOOL && b->value == (int)tb->selected)      bg = (Color){ 130, 130, 130, 255 };
        else if (b->kind == UI_BUTTON_ACTION && b->value == UI_ACTION_CLEAR) bg = hover ? (Color){ 170, 80, 80, 255 } : (Color){ 140, 70, 70, 255 };
        else if (hover && enabled)                                           bg = (Color){ 95, 95, 95, 255 };
        if (!enabled)                                                        bg = (Color){ 55, 55, 55, 255 };

        DrawRectangleRec(b->rect, bg);
        DrawRectangleLinesEx(b->rect, 1.0f, (Color){ 25, 25, 25, 255 });

        if (b->kind == UI_BUTTON_TOOL) {
            float tw = (float)MeasureText(b->label, 20);
            DrawText(b->label, (int)(b->rect.x + (b->rect.width - tw) / 2),
                     (int)(b->rect.y + (b->rect.height - 20) / 2 - 2), 20, WHITE);
        } else if (b->value == UI_ACTION_COLOR) {
            DrawRectangleRec(b->rect, tb->currentColor);
            DrawRectangleLinesEx(b->rect, hover ? 2.0f : 1.0f, WHITE);
        } else if (b->value == UI_ACTION_CLEAR) {
            float tw = (float)MeasureText("Clear", 20);
            DrawText("Clear", (int)(b->rect.x + (b->rect.width - tw) / 2),
                     (int)(b->rect.y + (b->rect.height - 20) / 2 - 2), 20, WHITE);
        } else {
            Color icon = enabled ? WHITE : (Color){ 110, 110, 110, 255 };
            if (b->value == UI_ACTION_UNDO) ui_draw_undo_icon(b->rect, icon);
            else                            ui_draw_redo_icon(b->rect, icon);
        }
    }

    DrawText("brush", UI_MARGIN, (int)UI_ROW2_Y + 4, 16, LIGHTGRAY);
    ui_draw_small_button(tb->sizeDownBtn, "-", mouse);
    DrawText(TextFormat("%d", tb->brushSize),
             (int)tb->sizeLabel.x + 14, (int)tb->sizeLabel.y + 4, 16, LIGHTGRAY);
    ui_draw_small_button(tb->sizeUpBtn, "+", mouse);
    ui_draw_small_button(tb->saveBtn, "Save", mouse);
    ui_draw_small_button(tb->loadBtn, "Load", mouse);
    ui_draw_small_button(tb->exportBtn, "Export", mouse);
}