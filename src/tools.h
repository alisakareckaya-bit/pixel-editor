#ifndef TOOLS_H
#define TOOLS_H

#include <stdbool.h>
#include "canvas.h"

typedef struct {
    bool active;
    int  lastX, lastY;
} PencilState;

void pencil_press(PencilState *s, Canvas *canvas, int x, int y, Color color);
void pencil_move(PencilState *s, Canvas *canvas, int x, int y, Color color);
void pencil_release(PencilState *s);

#endif