#include <stdlib.h>
#include "tools.h"
#include "algorithms.h"

void pencil_press(PencilState *s, Canvas *canvas, int x, int y, Color color, int size)
{
    s->active = true;
    s->lastX  = x;
    s->lastY  = y;
    algo_brush_stamp(canvas, x, y, color, size);
}

void pencil_move(PencilState *s, Canvas *canvas, int x, int y, Color color, int size)
{
    if (!s->active) return;
    if (x == s->lastX && y == s->lastY) return;

    algo_brush_line(canvas, s->lastX, s->lastY, x, y, color, size);
    s->lastX = x;
    s->lastY = y;
}

void pencil_release(PencilState *s)
{
    s->active = false;
}

void shape_press(ShapeState *s, ToolType tool, Canvas *canvas, int x, int y)
{
    s->active   = true;
    s->tool     = tool;
    s->startX   = x;
    s->startY   = y;
    s->snapshot = canvas_make_snapshot(canvas);
}

void shape_move(ShapeState *s, Canvas *canvas, int x, int y, Color color)
{
    if (!s->active || s->snapshot == NULL) return;

    canvas_apply_snapshot(canvas, s->snapshot);

    switch (s->tool) {
        case TOOL_LINE:
            algo_line(canvas, s->startX, s->startY, x, y, color);
            break;
        case TOOL_RECT:
            algo_rect_outline(canvas, s->startX, s->startY, x, y, color);
            break;
        case TOOL_ELLIPSE:
            algo_ellipse_outline(canvas, s->startX, s->startY, x, y, color);
            break;
        case TOOL_TRIANGLE:
            algo_triangle_outline(canvas, s->startX, s->startY, x, y, color);
            break;
        case TOOL_DIAMOND:
            algo_diamond_outline(canvas, s->startX, s->startY, x, y, color);
            break;
        case TOOL_STAR:
            algo_star_outline(canvas, s->startX, s->startY, x, y, color);
            break;
        default:
            break;
    }
}

void shape_release(ShapeState *s)
{
    free(s->snapshot);
    s->snapshot = NULL;
    s->active   = false;
}