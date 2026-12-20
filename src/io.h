#ifndef IO_H
#define IO_H

#include <stdbool.h>
#include "canvas.h"
#include "animation.h"

bool io_save_png(const Canvas *canvas, const char *path);
bool io_load_png(Canvas *canvas, const char *path);
bool io_export_frames(const Animation *anim, const char *prefix);

#endif