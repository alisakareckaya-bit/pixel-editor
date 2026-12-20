#include <math.h>
#include <string.h>
#include "renderer.h"

Renderer renderer_create(const Canvas *canvas)
{
    Renderer r = { 0 };
    r.image   = GenImageColor(canvas->width, canvas->height, WHITE);
    r.texture = LoadTextureFromImage(r.image);
    SetTextureFilter(r.texture, TEXTURE_FILTER_POINT);
    float fitW = (GetScreenWidth()  - 160) / (float)canvas->width;
    float fitH = (GetScreenHeight() - 160) / (float)canvas->height;
    r.zoom = floorf(fitW < fitH ? fitW : fitH);
    if (r.zoom < 1.0f) r.zoom = 1.0f;

    r.offset.x = (GetScreenWidth()  - canvas->width  * r.zoom) / 2.0f;
    r.offset.y = (GetScreenHeight() - canvas->height * r.zoom) / 2.0f;
    return r;
}

void renderer_free(Renderer *renderer)
{
    UnloadTexture(renderer->texture);
    UnloadImage(renderer->image);
}

void renderer_sync_texture(Renderer *renderer, const Canvas *canvas)
{
    size_t bytes = (size_t)canvas->width * canvas->height * sizeof(Color);
    memcpy(renderer->image.data, canvas->pixels, bytes);
    UpdateTexture(renderer->texture, renderer->image.data);
}

void renderer_draw(const Renderer *renderer, const Canvas *canvas)
{
    Rectangle src  = { 0, 0, (float)canvas->width, (float)canvas->height };
    Rectangle dest = { renderer->offset.x, renderer->offset.y,
                       canvas->width * renderer->zoom,
                       canvas->height * renderer->zoom };
    DrawTexturePro(renderer->texture, src, dest, (Vector2){ 0, 0 }, 0.0f, WHITE);
}

void renderer_zoom_at(Renderer *renderer, Vector2 screenPoint, float factor)
{
    float newZoom = renderer->zoom * factor;
    if (newZoom < 1.0f)  newZoom = 1.0f;
    if (newZoom > 64.0f) newZoom = 64.0f;

    float k = newZoom / renderer->zoom;
    renderer->offset.x = screenPoint.x - (screenPoint.x - renderer->offset.x) * k;
    renderer->offset.y = screenPoint.y - (screenPoint.y - renderer->offset.y) * k;
    renderer->zoom = newZoom;
}

Vector2 renderer_screen_to_canvas(const Renderer *renderer, Vector2 screen)
{
    return (Vector2){ (screen.x - renderer->offset.x) / renderer->zoom,
                      (screen.y - renderer->offset.y) / renderer->zoom };
}