#ifndef ALGORITHMS_H
#define ALGORITHMS_H

#include "canvas.h"

void algo_line(Canvas *canvas, int x0, int y0, int x1, int y1, Color color);
void algo_rect_outline(Canvas *canvas, int x0, int y0, int x1, int y1, Color color);
void algo_ellipse_outline(Canvas *canvas, int x0, int y0, int x1, int y1, Color color);
void algo_triangle_outline(Canvas *canvas, int x0, int y0, int x1, int y1, Color color);
void algo_diamond_outline(Canvas *canvas, int x0, int y0, int x1, int y1, Color color);
void algo_star_outline(Canvas *canvas, int x0, int y0, int x1, int y1, Color color);
void algo_flood_fill(Canvas *canvas, int x, int y, Color color);

#endif