#ifndef UI_H
#define UI_H

#include <stdbool.h>
#include "raylib.h"
#include "tools.h"

#define UI_TOOLBAR_MAX_BUTTONS 16
#define UI_BUTTON_HEIGHT 32

#define UI_ACTION_NONE -1
#define UI_ACTION_UNDO  0
#define UI_ACTION_REDO  1
#define UI_ACTION_COLOR 2
#define UI_ACTION_CLEAR 3
#define UI_ACTION_SAVE  4
#define UI_ACTION_LOAD  5
#define UI_ACTION_EXPORT 6

typedef enum { UI_BUTTON_TOOL, UI_BUTTON_ACTION } UiButtonKind;

typedef struct {
    Rectangle    rect;
    UiButtonKind kind;
    int          value;
    const char  *label;
} UiButton;

typedef struct {
    UiButton buttons[UI_TOOLBAR_MAX_BUTTONS];
    int      count;
    ToolType selected;
    bool     hovered;
    int      pressedAction;
    bool     undoEnabled;
    bool     redoEnabled;
    Color    currentColor;
    int      brushSize;
    Rectangle sizeDownBtn;
    Rectangle sizeUpBtn;
    Rectangle sizeLabel;
    Rectangle saveBtn;
    Rectangle loadBtn;
    Rectangle exportBtn;
    bool     sizeDownClicked;
    bool     sizeUpClicked;
} UiToolbar;

UiToolbar ui_toolbar_create(void);
void      ui_toolbar_add_tool(UiToolbar *tb, ToolType tool, const char *label);
void      ui_toolbar_add_action(UiToolbar *tb, int action);
void      ui_toolbar_update(UiToolbar *tb);
void      ui_toolbar_draw(const UiToolbar *tb);

#endif