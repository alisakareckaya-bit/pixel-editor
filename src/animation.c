#include <stddef.h>
#include "animation.h"

Animation animation_create(int width, int height, Color background)
{
    Animation a = { 0 };
    a.frames[0] = canvas_create(width, height, background);
    a.count   = 1;
    a.current = 0;
    a.fps     = 8;
    return a;
}

void animation_free(Animation *anim)
{
    for (int i = 0; i < anim->count; i++) canvas_free(&anim->frames[i]);
    anim->count   = 0;
    anim->current = 0;
}

Canvas *animation_current(Animation *anim)
{
    return &anim->frames[anim->current];
}

Canvas *animation_frame(Animation *anim, int index)
{
    return &anim->frames[index];
}

bool animation_add_frame(Animation *anim)
{
    if (anim->count >= FRAMES_MAX) return false;

    const Canvas *src = animation_current(anim);
    Canvas copy = canvas_create(src->width, src->height, BLANK);
    if (copy.pixels == NULL) return false;

    for (int i = 0; i < src->width * src->height; i++) {
        copy.pixels[i] = src->pixels[i];
    }

    anim->frames[anim->count] = copy;
    anim->current = anim->count;
    anim->count++;
    return true;
}

bool animation_remove_frame(Animation *anim, int index)
{
    if (anim->count <= 1 || index < 0 || index >= anim->count) return false;

    canvas_free(&anim->frames[index]);
    for (int i = index; i < anim->count - 1; i++) {
        anim->frames[i] = anim->frames[i + 1];
    }
    anim->count--;
    if (anim->current >= anim->count) anim->current = anim->count - 1;
    return true;
}

void animation_select(Animation *anim, int index)
{
    if (index >= 0 && index < anim->count) anim->current = index;
}