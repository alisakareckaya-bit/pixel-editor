#ifndef RENDERER_H
#define RENDERER_H

#include "raylib.h"
#include "canvas.h"

typedef struct {
    Image     image;
    Texture2D texture;
    Texture2D checker;
    float     zoom;
    Vector2   offset;
} Renderer;

Renderer renderer_create(const Canvas *canvas);
void     renderer_free(Renderer *renderer);
void     renderer_sync_texture(Renderer *renderer, const Canvas *canvas);
void     renderer_draw(const Renderer *renderer, const Canvas *canvas);
void     renderer_zoom_at(Renderer *renderer, Vector2 screenPoint, float factor);
Vector2  renderer_screen_to_canvas(const Renderer *renderer, Vector2 screen);

#endif