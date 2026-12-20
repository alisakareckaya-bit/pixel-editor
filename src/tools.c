#include <stdlib.h>
#include "tools.h"
#include "algorithms.h"


void pencil_press(PencilState *s, Canvas *canvas, int x, int y, Color color)
{
    s->active = true;
    s->lastX  = x;
    s->lastY  = y;
    canvas_set_pixel(canvas, x, y, color);
}

void pencil_move(PencilState *s, Canvas *canvas, int x, int y, Color color)
{
    if (!s->active) return;
    if (x == s->lastX && y == s->lastY) return;

    algo_line(canvas, s->lastX, s->lastY, x, y, color);
    s->lastX = x;
    s->lastY = y;
}

void pencil_release(PencilState *s)
{
    s->active = false;
}


void line_press(LineState *s, Canvas *canvas, int x, int y)
{
    s->active   = true;
    s->startX   = x;
    s->startY   = y;
    s->snapshot = canvas_make_snapshot(canvas);
}

void line_move(LineState *s, Canvas *canvas, int x, int y, Color color)
{
    if (!s->active || s->snapshot == NULL) return;
    canvas_apply_snapshot(canvas, s->snapshot);
    algo_line(canvas, s->startX, s->startY, x, y, color);
}

void line_release(LineState *s)
{
    free(s->snapshot);
    s->snapshot = NULL;
    s->active   = false;
}
