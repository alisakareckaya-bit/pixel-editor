#include <math.h>
#include <stdlib.h>
#include "algorithms.h"

void algo_line(Canvas *canvas, int x0, int y0, int x1, int y1, Color color)
{
    int dx = abs(x1 - x0);
    int dy = -abs(y1 - y0);
    int sx = (x0 < x1) ? 1 : -1;
    int sy = (y0 < y1) ? 1 : -1;
    int err = dx + dy;

    for (;;) {
        canvas_set_pixel(canvas, x0, y0, color);
        if (x0 == x1 && y0 == y1) break;

        int e2 = 2 * err;
        if (e2 >= dy) { err += dy; x0 += sx; }
        if (e2 <= dx) { err += dx; y0 += sy; }
    }
}

void algo_rect_outline(Canvas *canvas, int x0, int y0, int x1, int y1, Color color)
{
    int minX = (x0 < x1) ? x0 : x1;
    int maxX = (x0 > x1) ? x0 : x1;
    int minY = (y0 < y1) ? y0 : y1;
    int maxY = (y0 > y1) ? y0 : y1;

    for (int x = minX; x <= maxX; x++) {
        canvas_set_pixel(canvas, x, minY, color);
        canvas_set_pixel(canvas, x, maxY, color);
    }
    for (int y = minY; y <= maxY; y++) {
        canvas_set_pixel(canvas, minX, y, color);
        canvas_set_pixel(canvas, maxX, y, color);
    }
}

void algo_ellipse_outline(Canvas *canvas, int x0, int y0, int x1, int y1, Color color)
{
    int minX = (x0 < x1) ? x0 : x1;
    int maxX = (x0 > x1) ? x0 : x1;
    int minY = (y0 < y1) ? y0 : y1;
    int maxY = (y0 > y1) ? y0 : y1;

    int cx = (minX + maxX) / 2;
    int cy = (minY + maxY) / 2;
    int rx = (maxX - minX) / 2;
    int ry = (maxY - minY) / 2;

    if (rx == 0 && ry == 0) { canvas_set_pixel(canvas, cx, cy, color); return; }
    if (ry == 0) { algo_line(canvas, minX, cy, maxX, cy, color); return; }
    if (rx == 0) { algo_line(canvas, cx, minY, cx, maxY, color); return; }

    int steps = (rx + ry) * 4 + 32;
    int prevX = cx + (int)lround((double)rx);
    int prevY = cy;

    for (int i = 1; i <= steps; i++) {
        double angle = 2.0 * PI * (double)i / (double)steps;
        int px = cx + (int)lround((double)rx * cos(angle));
        int py = cy + (int)lround((double)ry * sin(angle));
        algo_line(canvas, prevX, prevY, px, py, color);
        prevX = px;
        prevY = py;
    }
}