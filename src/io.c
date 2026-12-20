#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include "lodepng.h"
#include "io.h"

bool io_save_png(const Canvas *canvas, const char *path)
{
    unsigned err = lodepng_encode32_file(path, (const unsigned char *)canvas->pixels,
                                         (unsigned)canvas->width, (unsigned)canvas->height);
    return err == 0;
}

bool io_load_png(Canvas *canvas, const char *path)
{
    unsigned char *buf = NULL;
    unsigned w = 0, h = 0;
    unsigned err = lodepng_decode32_file(&buf, &w, &h, path);
    if (err != 0) {
        free(buf);
        return false;
    }
    if ((int)w != canvas->width || (int)h != canvas->height) {
        free(buf);
        return false;
    }
    memcpy(canvas->pixels, buf, (size_t)w * h * 4);
    free(buf);
    return true;
}

bool io_export_frames(const Animation *anim, const char *prefix)
{
    for (int i = 0; i < anim->count; i++) {
        char path[128];
        snprintf(path, sizeof(path), "%s_%02d.png", prefix, i + 1);
        if (!io_save_png(&anim->frames[i], path)) return false;
    }
    return true;
}