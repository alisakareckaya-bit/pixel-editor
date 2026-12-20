#ifndef HISTORY_H
#define HISTORY_H

#include <stdbool.h>
#include "canvas.h"

#define HISTORY_MAX 64

typedef struct {
    Color *before;
    Color *after;
} HistoryCommand;

typedef struct {
    HistoryCommand cmds[HISTORY_MAX];
    int   count;
    int   cursor;
    int   width, height;
    Color *pending;
} History;

History history_create(int width, int height);
void    history_free(History *h);
void    history_begin_stroke(History *h, const Canvas *canvas);
void    history_end_stroke(History *h, const Canvas *canvas);
bool    history_can_undo(const History *h);
bool    history_can_redo(const History *h);
void    history_undo(History *h, Canvas *canvas);
void    history_redo(History *h, Canvas *canvas);

void    history_reset(History *h);

#endif