#ifndef ANIMATION_H
#define ANIMATION_H

#include <stdbool.h>
#include "canvas.h"

#define FRAMES_MAX 24

typedef struct {
    Canvas frames[FRAMES_MAX];
    int count;
    int current;
    int fps;
    bool playing;
} Animation;

Animation animation_create(int width, int height, Color background);
void    animation_free(Animation *anim);
Canvas *animation_current(Animation *anim);
Canvas *animation_frame(Animation *anim, int index);
bool    animation_add_frame(Animation *anim);
bool    animation_remove_frame(Animation *anim, int index);
void    animation_select(Animation *anim, int index);

#endif