#ifndef COLORPICKER_H
#define COLORPICKER_H

#include <stdbool.h>
#include "raylib.h"

typedef struct {
    bool  open;
    bool  hovered;
    bool  wantClose;
    int   drag;
    float hue, sat, val;
    Texture2D wheel;
    Rectangle panelRect;
    Rectangle wheelRect;
    Rectangle sliderRect;
    Rectangle previewRect;
} ColorPicker;

ColorPicker colorpicker_create(void);
void        colorpicker_free(ColorPicker *p);
void        colorpicker_open(ColorPicker *p, Color current);
void        colorpicker_update(ColorPicker *p, Vector2 mouse);
void        colorpicker_draw(const ColorPicker *p);
Color       colorpicker_color(const ColorPicker *p);

#endif