#ifndef TOOLS_H
#define TOOLS_H

#include <stdbool.h>
#include "canvas.h"

typedef enum {
    TOOL_PENCIL,
    TOOL_LINE
} ToolType;

typedef struct {
    bool active;
    int  lastX, lastY;
} PencilState;

typedef struct {
    bool   active;
    int    startX, startY;
    Color *snapshot;
} LineState;

void pencil_press(PencilState *s, Canvas *canvas, int x, int y, Color color);
void pencil_move(PencilState *s, Canvas *canvas, int x, int y, Color color);
void pencil_release(PencilState *s);

void line_press(LineState *s, Canvas *canvas, int x, int y);
void line_move(LineState *s, Canvas *canvas, int x, int y, Color color);
void line_release(LineState *s);

#endif