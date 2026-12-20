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

typedef struct {
    unsigned char *data;
    size_t len;
    size_t cap;
    bool failed;
} ByteBuf;

static void bb_reserve(ByteBuf *b, size_t extra)
{
    if (b->failed) return;
    if (b->len + extra <= b->cap) return;
    size_t nc = b->cap ? b->cap * 2 : 4096;
    while (nc < b->len + extra) nc *= 2;
    unsigned char *nd = (unsigned char *)realloc(b->data, nc);
    if (nd == NULL) {
        b->failed = true;
        return;
    }
    b->data = nd;
    b->cap  = nc;
}

static void bb_put(ByteBuf *b, unsigned char v)
{
    bb_reserve(b, 1);
    if (b->failed) return;
    b->data[b->len++] = v;
}

static void bb_write(ByteBuf *b, const void *p, size_t n)
{
    bb_reserve(b, n);
    if (b->failed) return;
    memcpy(b->data + b->len, p, n);
    b->len += n;
}

static void bb_u16(ByteBuf *b, unsigned v)
{
    bb_put(b, (unsigned char)(v & 255));
    bb_put(b, (unsigned char)((v >> 8) & 255));
}

typedef struct {
    ByteBuf *out;
    unsigned acc;
    int nbits;
} BitW;

static void bw_put(BitW *w, unsigned code, int width)
{
    w->acc |= code << w->nbits;
    w->nbits += width;
    while (w->nbits >= 8) {
        bb_put(w->out, (unsigned char)(w->acc & 255));
        w->acc >>= 8;
        w->nbits -= 8;
    }
}

static void bw_flush(BitW *w)
{
    if (w->nbits > 0) {
        bb_put(w->out, (unsigned char)(w->acc & 255));
        w->acc = 0;
        w->nbits = 0;
    }
}

static void gif_lzw_block(ByteBuf *out, const unsigned char *indices, size_t n)
{
    ByteBuf raw = { 0 };
    BitW w = { &raw, 0, 0 };
    const int CLEAR = 256, EOI = 257, WIDTH = 9;

    bw_put(&w, CLEAR, WIDTH);
    size_t since = 0;
    for (size_t i = 0; i < n; i++) {
        if (since >= 200) {
            bw_put(&w, CLEAR, WIDTH);
            since = 0;
        }
        bw_put(&w, indices[i], WIDTH);
        since++;
    }
    bw_put(&w, EOI, WIDTH);
    bw_flush(&w);

    for (size_t i = 0; i < raw.len; i += 255) {
        size_t chunk = raw.len - i;
        if (chunk > 255) chunk = 255;
        bb_put(out, (unsigned char)chunk);
        bb_write(out, raw.data + i, chunk);
    }
    bb_put(out, 0);
    free(raw.data);
}

static int gif_key(Color c)
{
    return ((c.r >> 3) << 10) | ((c.g >> 3) << 5) | (c.b >> 3);
}

static void gif_palette(const Animation *anim, unsigned char pal[256][3], unsigned char *lookup)
{
    size_t *counts = (size_t *)calloc(32768, sizeof(size_t));
    if (counts == NULL) return;

    for (int f = 0; f < anim->count; f++) {
        const Canvas *c = &anim->frames[f];
        for (int i = 0; i < c->width * c->height; i++) {
            if (c->pixels[i].a == 0) continue;
            counts[gif_key(c->pixels[i])]++;
        }
    }

    int chosen[255];
    int nch = 0;
    for (int n = 0; n < 255; n++) {
        int best = -1;
        size_t bestCount = 0;
        for (int k = 0; k < 32768; k++) {
            if (counts[k] > bestCount) { bestCount = counts[k]; best = k; }
        }
        if (best < 0 || bestCount == 0) break;
        chosen[nch++] = best;
        counts[best] = 0;
    }

    for (int i = 0; i < nch; i++) {
        int k = chosen[i];
        pal[i][0] = (unsigned char)(((k >> 10) & 31) * 255 / 31);
        pal[i][1] = (unsigned char)(((k >> 5) & 31) * 255 / 31);
        pal[i][2] = (unsigned char)((k & 31) * 255 / 31);
    }
    for (int i = nch; i < 256; i++) { pal[i][0] = 0; pal[i][1] = 0; pal[i][2] = 0; }

    for (int k = 0; k < 32768; k++) {
        int r = ((k >> 10) & 31) * 255 / 31;
        int g = ((k >> 5) & 31) * 255 / 31;
        int b = (k & 31) * 255 / 31;
        int bestIdx = 0;
        long bestD = 0x7fffffff;
        for (int i = 0; i < nch; i++) {
            long dr = r - pal[i][0], dg = g - pal[i][1], db = b - pal[i][2];
            long d = dr * dr + dg * dg + db * db;
            if (d < bestD) { bestD = d; bestIdx = i; }
        }
        lookup[k] = (unsigned char)bestIdx;
    }
    free(counts);
}

bool io_export_gif(const Animation *anim, const char *path, int fps)
{
    if (anim->count < 1 || anim->frames[0].pixels == NULL) return false;
    if (fps < 1) fps = 1;
    unsigned delay = (unsigned)(100 / fps);
    if (delay < 2) delay = 2;

    int w = anim->frames[0].width;
    int h = anim->frames[0].height;

    unsigned char pal[256][3];
    unsigned char *lookup = (unsigned char *)malloc(32768);
    unsigned char *indices = (unsigned char *)malloc((size_t)w * h);
    if (lookup == NULL || indices == NULL) {
        free(lookup);
        free(indices);
        return false;
    }
    memset(pal, 0, sizeof(pal));
    gif_palette(anim, pal, lookup);

    ByteBuf out = { 0 };
    bb_write(&out, "GIF89a", 6);
    bb_u16(&out, (unsigned)w);
    bb_u16(&out, (unsigned)h);
    bb_put(&out, 0xF7);
    bb_put(&out, 0);
    bb_put(&out, 0);
    for (int i = 0; i < 256; i++) {
        bb_put(&out, pal[i][0]);
        bb_put(&out, pal[i][1]);
        bb_put(&out, pal[i][2]);
    }

    bb_put(&out, 0x21);
    bb_put(&out, 0xFF);
    bb_put(&out, 0x0B);
    bb_write(&out, "NETSCAPE2.0", 11);
    bb_put(&out, 3);
    bb_put(&out, 1);
    bb_u16(&out, 0);
    bb_put(&out, 0);

    for (int f = 0; f < anim->count; f++) {
        const Canvas *c = &anim->frames[f];
        for (int i = 0; i < w * h; i++) {
            indices[i] = (c->pixels[i].a == 0) ? 255 : lookup[gif_key(c->pixels[i])];
        }

        bb_put(&out, 0x21);
        bb_put(&out, 0xF9);
        bb_put(&out, 4);
        bb_put(&out, (2 << 2) | 1);
        bb_u16(&out, delay);
        bb_put(&out, 255);
        bb_put(&out, 0);

        bb_put(&out, 0x2C);
        bb_u16(&out, 0);
        bb_u16(&out, 0);
        bb_u16(&out, (unsigned)w);
        bb_u16(&out, (unsigned)h);
        bb_put(&out, 0);
        bb_put(&out, 8);
        gif_lzw_block(&out, indices, (size_t)w * h);
    }

    bb_put(&out, 0x3B);

    FILE *file = fopen(path, "wb");
    bool ok = false;
    if (file != NULL && !out.failed) {
        ok = fwrite(out.data, 1, out.len, file) == out.len;
        fclose(file);
    }

    free(out.data);
    free(lookup);
    free(indices);
    return ok;
}