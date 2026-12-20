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