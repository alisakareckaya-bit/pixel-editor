#include "timeline.h"

#define TIMELINE_MARGIN 8
#define TIMELINE_BTN_WIDTH 34
#define TIMELINE_PLAY_WIDTH 44
#define TIMELINE_FPS_BTN 24

Timeline timeline_create(int width, int height)
{
    Timeline t = { 0 };
    t.canvasWidth  = width;
    t.canvasHeight = height;
    t.clickedFrame = -1;

    for (int i = 0; i < FRAMES_MAX; i++) {
        Image img = GenImageColor(width, height, BLANK);
        t.thumbs[i] = LoadTextureFromImage(img);
        UnloadImage(img);
        SetTextureFilter(t.thumbs[i], TEXTURE_FILTER_POINT);
    }
    return t;
}

void timeline_free(Timeline *t)
{
    for (int i = 0; i < FRAMES_MAX; i++) UnloadTexture(t->thumbs[i]);
}

void timeline_sync_frame(Timeline *t, int index, const Canvas *canvas)
{
    if (index < 0 || index >= FRAMES_MAX) return;
    UpdateTexture(t->thumbs[index], canvas->pixels);
}

void timeline_update(Timeline *t, const Animation *anim)
{
    float y = (float)GetScreenHeight() - 36 - TIMELINE_MARGIN - TIMELINE_CELL - TIMELINE_MARGIN;
    float x = TIMELINE_MARGIN;

    Vector2 mouse   = GetMousePosition();
    bool    pressed = IsMouseButtonPressed(MOUSE_LEFT_BUTTON);

    t->hovered        = false;
    t->clickedFrame   = -1;
    t->addClicked     = false;
    t->delClicked     = false;
    t->playClicked    = false;
    t->fpsDownClicked = false;
    t->fpsUpClicked   = false;

    for (int i = 0; i < anim->count; i++) {
        t->cells[i] = (Rectangle){ x, y, TIMELINE_CELL, TIMELINE_CELL };
        x += TIMELINE_CELL + TIMELINE_MARGIN;
        if (CheckCollisionPointRec(mouse, t->cells[i])) {
            t->hovered = true;
            if (pressed) t->clickedFrame = i;
        }
    }

    t->addBtn = (Rectangle){ x, y, TIMELINE_BTN_WIDTH, TIMELINE_CELL };
    x += TIMELINE_BTN_WIDTH + TIMELINE_MARGIN;
    t->delBtn = (Rectangle){ x, y, TIMELINE_BTN_WIDTH, TIMELINE_CELL };
    x += TIMELINE_BTN_WIDTH + TIMELINE_MARGIN + 4;

    t->playBtn = (Rectangle){ x, y, TIMELINE_PLAY_WIDTH, TIMELINE_CELL };
    x += TIMELINE_PLAY_WIDTH + TIMELINE_MARGIN;

    t->fpsDownBtn = (Rectangle){ x, y + 10, TIMELINE_FPS_BTN, 24 };
    x += TIMELINE_FPS_BTN + 4;
    t->fpsLabel = (Rectangle){ x, y, 56, TIMELINE_CELL };
    x += 56 + 4;
    t->fpsUpBtn = (Rectangle){ x, y + 10, TIMELINE_FPS_BTN, 24 };

    if (CheckCollisionPointRec(mouse, t->addBtn))     { t->hovered = true; if (pressed) t->addClicked = true; }
    if (CheckCollisionPointRec(mouse, t->delBtn))     { t->hovered = true; if (pressed) t->delClicked = true; }
    if (CheckCollisionPointRec(mouse, t->playBtn))    { t->hovered = true; if (pressed) t->playClicked = true; }
    if (CheckCollisionPointRec(mouse, t->fpsDownBtn)) { t->hovered = true; if (pressed) t->fpsDownClicked = true; }
    if (CheckCollisionPointRec(mouse, t->fpsUpBtn))   { t->hovered = true; if (pressed) t->fpsUpClicked = true; }
}

void timeline_draw(const Timeline *t, const Animation *anim)
{
    Rectangle src = { 0, 0, (float)t->canvasWidth, (float)t->canvasHeight };

    for (int i = 0; i < anim->count; i++) {
        Rectangle cell = t->cells[i];
        DrawRectangleRec(cell, (Color){ 70, 70, 70, 255 });

        Rectangle inner = { cell.x + 4, cell.y + 4, cell.width - 8, cell.height - 8 };
        DrawTexturePro(t->thumbs[i], src, inner, (Vector2){ 0, 0 }, 0.0f, WHITE);

        if (i == anim->current) DrawRectangleLinesEx(cell, 2.0f, YELLOW);
        else                    DrawRectangleLinesEx(cell, 1.0f, (Color){ 25, 25, 25, 255 });

        DrawText(TextFormat("%d", i + 1), (int)cell.x + 2, (int)cell.y - 12, 10, LIGHTGRAY);
    }

    DrawRectangleRec(t->addBtn, (Color){ 70, 120, 70, 255 });
    DrawText("+", (int)(t->addBtn.x + 11), (int)(t->addBtn.y + 12), 20, WHITE);

    Color delCol = (anim->count > 1) ? (Color){ 140, 70, 70, 255 } : (Color){ 60, 60, 60, 255 };
    DrawRectangleRec(t->delBtn, delCol);
    DrawText("x", (int)(t->delBtn.x + 12), (int)(t->delBtn.y + 12), 20, WHITE);

    DrawRectangleRec(t->playBtn, anim->playing ? (Color){ 150, 110, 50, 255 }
                                               : (Color){ 70, 120, 70, 255 });
    if (anim->playing) {
        DrawRectangleRec((Rectangle){ t->playBtn.x + 14, t->playBtn.y + 12, 6, 20 }, WHITE);
        DrawRectangleRec((Rectangle){ t->playBtn.x + 24, t->playBtn.y + 12, 6, 20 }, WHITE);
    } else {
        DrawTriangle((Vector2){ t->playBtn.x + 16, t->playBtn.y + 12 },
                     (Vector2){ t->playBtn.x + 16, t->playBtn.y + 32 },
                     (Vector2){ t->playBtn.x + 32, t->playBtn.y + 22 }, WHITE);
    }

    DrawRectangleRec(t->fpsDownBtn, (Color){ 70, 70, 70, 255 });
    DrawText("-", (int)t->fpsDownBtn.x + 8, (int)t->fpsDownBtn.y + 2, 20, WHITE);
    DrawText(TextFormat("%d fps", anim->fps), (int)t->fpsLabel.x, (int)t->fpsLabel.y + 14, 16, LIGHTGRAY);
    DrawRectangleRec(t->fpsUpBtn, (Color){ 70, 70, 70, 255 });
    DrawText("+", (int)t->fpsUpBtn.x + 6, (int)t->fpsUpBtn.y + 2, 20, WHITE);
}