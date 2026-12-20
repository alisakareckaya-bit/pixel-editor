#include "palette.h"

#define PALETTE_SWATCH 28
#define PALETTE_GAP 6
#define PALETTE_MARGIN 8

Palette palette_create(void)
{
    Palette p = { 0 };
    Color defaults[PALETTE_SIZE] = {
        BLACK, WHITE, GRAY, RED,
        ORANGE, YELLOW, GREEN, LIME,
        SKYBLUE, BLUE, PURPLE, VIOLET,
        PINK, MAGENTA, BROWN, GOLD
    };
    for (int i = 0; i < PALETTE_SIZE; i++) p.colors[i] = defaults[i];
    p.selected = 3;
    return p;
}

static void palette_layout(Palette *p)
{
    float y = (float)GetScreenHeight() - PALETTE_SWATCH - PALETTE_MARGIN;
    float x = PALETTE_MARGIN;
    for (int i = 0; i < PALETTE_SIZE; i++) {
        p->rects[i] = (Rectangle){ x, y, PALETTE_SWATCH, PALETTE_SWATCH };
        x += PALETTE_SWATCH + PALETTE_GAP;
    }
}

void palette_update(Palette *p)
{
    palette_layout(p);
    Vector2 mouse = GetMousePosition();
    p->hovered = false;
    for (int i = 0; i < PALETTE_SIZE; i++) {
        if (CheckCollisionPointRec(mouse, p->rects[i])) {
            p->hovered = true;
            if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) p->selected = i;
        }
    }
}

void palette_draw(const Palette *p)
{
    for (int i = 0; i < PALETTE_SIZE; i++) {
        DrawRectangleRec(p->rects[i], p->colors[i]);
        if (i == p->selected) DrawRectangleLinesEx(p->rects[i], 2.0f, WHITE);
        else                  DrawRectangleLinesEx(p->rects[i], 1.0f, (Color){ 25, 25, 25, 255 });
    }
}

Color palette_current(const Palette *p)
{
    return p->colors[p->selected];
}