#include <stdlib.h>
#include <string.h>
#include "history.h"

History history_create(int width, int height)
{
    History h = { 0 };
    h.width  = width;
    h.height = height;
    return h;
}

static void history_free_command(HistoryCommand *cmd)
{
    free(cmd->before); cmd->before = NULL;
    free(cmd->after);  cmd->after  = NULL;
}

void history_free(History *h)
{
    for (int i = 0; i < h->count; i++) history_free_command(&h->cmds[i]);
    free(h->pending);
    h->pending = NULL;
    h->count   = 0;
    h->cursor  = 0;
}

void history_begin_stroke(History *h, const Canvas *canvas)
{
    free(h->pending);
    h->pending = canvas_make_snapshot(canvas);
}

void history_end_stroke(History *h, const Canvas *canvas)
{
    if (h->pending == NULL) return;

    Color *after = canvas_make_snapshot(canvas);
    size_t bytes = (size_t)h->width * h->height * sizeof(Color);


    if (after == NULL || memcmp(h->pending, after, bytes) == 0) {
        free(h->pending);
        free(after);
        h->pending = NULL;
        return;
    }

    for (int i = h->cursor; i < h->count; i++) history_free_command(&h->cmds[i]);
    h->count = h->cursor;

    if (h->count == HISTORY_MAX) {
        history_free_command(&h->cmds[0]);
        memmove(&h->cmds[0], &h->cmds[1], sizeof(HistoryCommand) * (HISTORY_MAX - 1));
        h->count--;
    }

    h->cmds[h->count].before = h->pending;
    h->cmds[h->count].after  = after;
    h->count++;
    h->cursor = h->count;
    h->pending = NULL;
}

bool history_can_undo(const History *h) { return h->cursor > 0; }
bool history_can_redo(const History *h) { return h->cursor < h->count; }

void history_undo(History *h, Canvas *canvas)
{
    if (!history_can_undo(h)) return;
    h->cursor--;
    canvas_apply_snapshot(canvas, h->cmds[h->cursor].before);
}

void history_redo(History *h, Canvas *canvas)
{
    if (!history_can_redo(h)) return;
    canvas_apply_snapshot(canvas, h->cmds[h->cursor].after);
    h->cursor++;
}
void history_reset(History *h)
{
    for (int i = 0; i < h->count; i++) history_free_command(&h->cmds[i]);
    free(h->pending);
    h->pending = NULL;
    h->count   = 0;
    h->cursor  = 0;
}