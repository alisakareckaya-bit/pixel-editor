#ifndef TIMELINE_H
#define TIMELINE_H

#include <stdbool.h>
#include "raylib.h"
#include "animation.h"

#define TIMELINE_CELL 44

typedef struct {
    Texture2D thumbs[FRAMES_MAX];
    Rectangle cells[FRAMES_MAX];
    Rectangle addBtn;
    Rectangle delBtn;
    Rectangle playBtn;
    Rectangle fpsDownBtn;
    Rectangle fpsUpBtn;
    Rectangle fpsLabel;
    int  canvasWidth;
    int  canvasHeight;
    bool hovered;
    int  clickedFrame;
    bool addClicked;
    bool delClicked;
    bool playClicked;
    bool fpsDownClicked;
    bool fpsUpClicked;
} Timeline;

Timeline timeline_create(int width, int height);
void     timeline_free(Timeline *t);
void     timeline_sync_frame(Timeline *t, int index, const Canvas *canvas);
void     timeline_update(Timeline *t, const Animation *anim);
void     timeline_draw(const Timeline *t, const Animation *anim);

#endif // TIMELINE_H