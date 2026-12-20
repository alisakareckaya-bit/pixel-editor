#ifndef IO_H
#define IO_H

#include <stdbool.h>
#include <stddef.h>
#include "canvas.h"
#include "animation.h"

bool io_save_png(const Canvas *canvas, const char *path);
bool io_load_png(Canvas *canvas, const char *path);
bool io_export_gif(const Animation *anim, const char *path, int fps);

bool io_dialog_save_png(char *out, size_t cap);
bool io_dialog_open_png(char *out, size_t cap);
bool io_dialog_save_gif(char *out, size_t cap);

#endif