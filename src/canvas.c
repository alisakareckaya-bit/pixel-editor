#include <string.h>
#include <stdlib.h>
#include "canvas.h"

Canvas canvas_create(int width, int height, Color background)
{
    Canvas canvas = { 0 };
    canvas.width  = width;
    canvas.height = height;
    canvas.pixels = (Color *)malloc((size_t)width * height * sizeof(Color));

    if (canvas.pixels != NULL) {
        for (int i = 0; i < width * height; i++) canvas.pixels[i] = background;
    }
    return canvas;
}

void canvas_free(Canvas *canvas)
{
    free(canvas->pixels);
    canvas->pixels = NULL;
    canvas->width  = 0;
    canvas->height = 0;
}

void canvas_clear(Canvas *canvas, Color color)
{
    for (int i = 0; i < canvas->width * canvas->height; i++) {
        canvas->pixels[i] = color;
    }
}

bool canvas_in_bounds(const Canvas *canvas, int x, int y)
{
    return x >= 0 && x < canvas->width && y >= 0 && y < canvas->height;
}

void canvas_set_pixel(Canvas *canvas, int x, int y, Color color)
{
    if (canvas_in_bounds(canvas, x, y)) {
        canvas->pixels[y * canvas->width + x] = color;
    }
}

Color canvas_get_pixel(const Canvas *canvas, int x, int y)
{
    if (canvas_in_bounds(canvas, x, y)) {
        return canvas->pixels[y * canvas->width + x];
    }
    return BLANK;
}

Color *canvas_make_snapshot(const Canvas *canvas)
{
    size_t bytes = (size_t)canvas->width * canvas->height * sizeof(Color);
    Color *copy = (Color *)malloc(bytes);
    if (copy != NULL) memcpy(copy, canvas->pixels, bytes);
    return copy;
}

void canvas_apply_snapshot(Canvas *canvas, const Color *snapshot)
{
    size_t bytes = (size_t)canvas->width * canvas->height * sizeof(Color);
    memcpy(canvas->pixels, snapshot, bytes);
}
bool color_equals(Color a, Color b)
{
    return a.r == b.r && a.g == b.g && a.b == b.b && a.a == b.a;
}