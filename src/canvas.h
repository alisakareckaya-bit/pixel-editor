#ifndef CANVAS_H
#define CANVAS_H

#include <stdbool.h>
#include "raylib.h"

typedef struct {
    int    width;
    int    height;
    Color *pixels;
} Canvas;

Canvas canvas_create(int width, int height, Color background);
void   canvas_free(Canvas *canvas);
void   canvas_clear(Canvas *canvas, Color color);
bool   canvas_in_bounds(const Canvas *canvas, int x, int y);
void   canvas_set_pixel(Canvas *canvas, int x, int y, Color color);
Color  canvas_get_pixel(const Canvas *canvas, int x, int y);

Color *canvas_make_snapshot(const Canvas *canvas);
void   canvas_apply_snapshot(Canvas *canvas, const Color *snapshot);

bool color_equals(Color a, Color b);

#endif