#ifndef PALETTE_H
#define PALETTE_H

#include <stdbool.h>
#include "raylib.h"

#define PALETTE_SIZE 16

typedef struct {
    Color     colors[PALETTE_SIZE];
    Rectangle rects[PALETTE_SIZE];
    int       selected;
    bool      hovered;
} Palette;

Palette palette_create(void);
void    palette_update(Palette *palette);
void    palette_draw(const Palette *palette);
Color   palette_current(const Palette *palette);

#endif