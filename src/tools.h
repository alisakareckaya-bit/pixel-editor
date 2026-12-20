#ifndef TOOLS_H
#define TOOLS_H

#include <stdbool.h>
#include "canvas.h"

typedef enum {
    TOOL_PENCIL,
    TOOL_ERASER,
    TOOL_LINE,
    TOOL_RECT,
    TOOL_ELLIPSE,
    TOOL_TRIANGLE,
    TOOL_DIAMOND,
    TOOL_STAR,
    TOOL_FILL
} ToolType;

typedef struct {
    bool active;
    int  lastX, lastY;
} PencilState;

typedef struct {
    bool     active;
    ToolType tool;
    int      startX, startY;
    Color   *snapshot;
} ShapeState;

void pencil_press(PencilState *s, Canvas *canvas, int x, int y, Color color, int size);
void pencil_move(PencilState *s, Canvas *canvas, int x, int y, Color color, int size);
void pencil_release(PencilState *s);

void shape_press(ShapeState *s, ToolType tool, Canvas *canvas, int x, int y);
void shape_move(ShapeState *s, Canvas *canvas, int x, int y, Color color);
void shape_release(ShapeState *s);

#endif