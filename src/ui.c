#include "ui.h"
#include <stddef.h>

#define UI_MARGIN 8
#define UI_BUTTON_PADDING 14
#define UI_ACTION_BUTTON_WIDTH 44
#define UI_GROUP_GAP 12

UiToolbar ui_toolbar_create(void)
{
    UiToolbar tb = { 0 };
    tb.selected      = TOOL_PENCIL;
    tb.pressedAction = UI_ACTION_NONE;
    tb.currentColor  = RED;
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

static void ui_toolbar_layout(UiToolbar *tb)
{
    float x = UI_MARGIN;
    for (int i = 0; i < tb->count; i++) {
        UiButton *b = &tb->buttons[i];
        if (i > 0 && b->kind != tb->buttons[i - 1].kind) x += UI_GROUP_GAP;

        float w;
        if (b->kind == UI_BUTTON_TOOL)        w = (float)MeasureText(b->label, 20) + UI_BUTTON_PADDING * 2;
        else if (b->value == UI_ACTION_COLOR) w = (float)UI_BUTTON_HEIGHT;
        else                                  w = (float)UI_ACTION_BUTTON_WIDTH;

        b->rect = (Rectangle){ x, UI_MARGIN, w, UI_BUTTON_HEIGHT };
        x += w + UI_MARGIN;
    }
}

void ui_toolbar_update(UiToolbar *tb)
{
    ui_toolbar_layout(tb);

    Vector2 mouse = GetMousePosition();
    tb->hovered       = false;
    tb->pressedAction = UI_ACTION_NONE;

    for (int i = 0; i < tb->count; i++) {
        const UiButton *b = &tb->buttons[i];
        if (!CheckCollisionPointRec(mouse, b->rect)) continue;

        tb->hovered = true;
        if (!IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) continue;

        if (b->kind == UI_BUTTON_TOOL) {
            tb->selected = (ToolType)b->value;
        } else if (b->value == UI_ACTION_UNDO && tb->undoEnabled) {
            tb->pressedAction = UI_ACTION_UNDO;
        } else if (b->value == UI_ACTION_REDO && tb->redoEnabled) {
            tb->pressedAction = UI_ACTION_REDO;
        } else if (b->value == UI_ACTION_COLOR) {
            tb->pressedAction = UI_ACTION_COLOR;
        }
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

void ui_toolbar_draw(const UiToolbar *tb)
{
    Vector2 mouse = GetMousePosition();

    for (int i = 0; i < tb->count; i++) {
        const UiButton *b = &tb->buttons[i];
        bool hover = CheckCollisionPointRec(mouse, b->rect);

        bool enabled = true;
        if (b->kind == UI_BUTTON_ACTION && b->value != UI_ACTION_COLOR) {
            enabled = (b->value == UI_ACTION_UNDO) ? tb->undoEnabled : tb->redoEnabled;
        }

        Color bg = (Color){ 70, 70, 70, 255 };
        if (b->kind == UI_BUTTON_TOOL && b->value == (int)tb->selected) bg = (Color){ 130, 130, 130, 255 };
        else if (hover && enabled)                                      bg = (Color){ 95, 95, 95, 255 };
        if (!enabled)                                                   bg = (Color){ 55, 55, 55, 255 };

        DrawRectangleRec(b->rect, bg);
        DrawRectangleLinesEx(b->rect, 1.0f, (Color){ 25, 25, 25, 255 });

        if (b->kind == UI_BUTTON_TOOL) {
            float tw = (float)MeasureText(b->label, 20);
            DrawText(b->label, (int)(b->rect.x + (b->rect.width - tw) / 2),
                     (int)(b->rect.y + (b->rect.height - 20) / 2 - 2), 20, WHITE);
        } else if (b->value == UI_ACTION_COLOR) {
            DrawRectangleRec(b->rect, tb->currentColor);
            DrawRectangleLinesEx(b->rect, hover ? 2.0f : 1.0f, WHITE);
        } else {
            Color icon = enabled ? WHITE : (Color){ 110, 110, 110, 255 };
            if (b->value == UI_ACTION_UNDO) ui_draw_undo_icon(b->rect, icon);
            else                            ui_draw_redo_icon(b->rect, icon);
        }
    }
}