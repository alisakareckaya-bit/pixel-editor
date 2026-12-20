#include <math.h>
#include "colorpicker.h"

#define CP_WHEEL_SIZE 180

static Color hsv_to_rgb(float h, float s, float v)
{
    float c  = v * s;
    float hp = h * 6.0f;
    float x  = c * (1.0f - fabsf(fmodf(hp, 2.0f) - 1.0f));
    float m  = v - c;
    float r = 0, g = 0, b = 0;

    if (hp < 1.0f)      { r = c; g = x; }
    else if (hp < 2.0f) { r = x; g = c; }
    else if (hp < 3.0f) { g = c; b = x; }
    else if (hp < 4.0f) { g = x; b = c; }
    else if (hp < 5.0f) { r = x; b = c; }
    else                { r = c; b = x; }

    return (Color){ (unsigned char)lround((r + m) * 255),
                    (unsigned char)lround((g + m) * 255),
                    (unsigned char)lround((b + m) * 255), 255 };
}

static void rgb_to_hsv(Color c, float *h, float *s, float *v)
{
    float r = c.r / 255.0f, g = c.g / 255.0f, b = c.b / 255.0f;
    float max = fmaxf(r, fmaxf(g, b));
    float min = fminf(r, fminf(g, b));
    float d   = max - min;

    *v = max;
    *s = (max > 0.0f) ? d / max : 0.0f;

    if (d < 0.00001f) { *h = 0.0f; return; }

    float hh;
    if (max == r)      hh = fmodf((g - b) / d, 6.0f);
    else if (max == g) hh = (b - r) / d + 2.0f;
    else               hh = (r - g) / d + 4.0f;

    hh /= 6.0f;
    if (hh < 0.0f) hh += 1.0f;
    *h = hh;
}

static Image gen_wheel_image(int size)
{
    Image img = GenImageColor(size, size, BLANK);
    float c = size / 2.0f;

    for (int y = 0; y < size; y++) {
        for (int x = 0; x < size; x++) {
            float dx = x + 0.5f - c;
            float dy = y + 0.5f - c;
            float r  = sqrtf(dx * dx + dy * dy);
            if (r > c) continue;

            float h = atan2f(dy, dx) / (2.0f * PI);
            if (h < 0.0f) h += 1.0f;
            float s = r / c;

            ImageDrawPixel(&img, x, y, hsv_to_rgb(h, s, 1.0f));
        }
    }
    return img;
}

ColorPicker colorpicker_create(void)
{
    ColorPicker p = { 0 };

    Image img = gen_wheel_image(CP_WHEEL_SIZE);
    p.wheel = LoadTextureFromImage(img);
    UnloadImage(img);

    p.panelRect   = (Rectangle){ 48, 96, 200, 268 };
    p.wheelRect   = (Rectangle){ 58, 106, CP_WHEEL_SIZE, CP_WHEEL_SIZE };
    p.sliderRect  = (Rectangle){ 58, 296, CP_WHEEL_SIZE, 16 };
    p.previewRect = (Rectangle){ 58, 322, 24, 24 };
    return p;
}

void colorpicker_free(ColorPicker *p)
{
    UnloadTexture(p->wheel);
}

void colorpicker_open(ColorPicker *p, Color current)
{
    rgb_to_hsv(current, &p->hue, &p->sat, &p->val);
    p->open = true;
    p->drag = 0;
}

void colorpicker_update(ColorPicker *p, Vector2 mouse)
{
    p->hovered   = CheckCollisionPointRec(mouse, p->panelRect);
    p->wantClose = false;

    bool pressed  = IsMouseButtonPressed(MOUSE_LEFT_BUTTON);
    bool down     = IsMouseButtonDown(MOUSE_LEFT_BUTTON);
    bool released = IsMouseButtonReleased(MOUSE_LEFT_BUTTON);

    if (released) p->drag = 0;

    float radius = p->wheelRect.width / 2.0f;
    Vector2 wc = { p->wheelRect.x + radius, p->wheelRect.y + radius };

    if (pressed) {
        if (!p->hovered) { p->wantClose = true; return; }
        float dx = mouse.x - wc.x;
        float dy = mouse.y - wc.y;
        if (sqrtf(dx * dx + dy * dy) <= radius) p->drag = 1;
        else if (CheckCollisionPointRec(mouse, p->sliderRect)) p->drag = 2;
    }

    if (down && p->drag == 1) {
        float dx = mouse.x - wc.x;
        float dy = mouse.y - wc.y;
        float r  = sqrtf(dx * dx + dy * dy);
        p->hue = atan2f(dy, dx) / (2.0f * PI);
        if (p->hue < 0.0f) p->hue += 1.0f;
        p->sat = r / radius;
        if (p->sat > 1.0f) p->sat = 1.0f;
    } else if (down && p->drag == 2) {
        float t = (mouse.x - p->sliderRect.x) / p->sliderRect.width;
        if (t < 0.0f) t = 0.0f;
        if (t > 1.0f) t = 1.0f;
        p->val = t;
    }
}

Color colorpicker_color(const ColorPicker *p)
{
    return hsv_to_rgb(p->hue, p->sat, p->val);
}

void colorpicker_draw(const ColorPicker *p)
{
    if (!p->open) return;

    DrawRectangleRec(p->panelRect, (Color){ 50, 50, 55, 255 });
    DrawRectangleLinesEx(p->panelRect, 1.0f, (Color){ 20, 20, 20, 255 });

    DrawTexture(p->wheel, (int)p->wheelRect.x, (int)p->wheelRect.y, WHITE);

    float radius = p->wheelRect.width / 2.0f;
    Vector2 wc = { p->wheelRect.x + radius, p->wheelRect.y + radius };
    float ang = p->hue * 2.0f * PI;
    Vector2 m = { wc.x + cosf(ang) * p->sat * radius,
                  wc.y + sinf(ang) * p->sat * radius };
    DrawCircleLines((int)m.x, (int)m.y, 5.0f, WHITE);

    int segs = 60;
    for (int i = 0; i < segs; i++) {
        float t0 = (float)i / segs;
        Color c0 = hsv_to_rgb(p->hue, p->sat, t0);
        Rectangle seg = { p->sliderRect.x + p->sliderRect.width * t0,
                          p->sliderRect.y,
                          p->sliderRect.width / segs + 1,
                          p->sliderRect.height };
        DrawRectangleRec(seg, c0);
    }
    float mx = p->sliderRect.x + p->sliderRect.width * p->val;
    DrawRectangleLinesEx((Rectangle){ mx - 2, p->sliderRect.y - 2, 4, p->sliderRect.height + 4 },
                         1.0f, WHITE);

    Color cur = colorpicker_color(p);
    DrawRectangleRec(p->previewRect, cur);
    DrawRectangleLinesEx(p->previewRect, 1.0f, WHITE);
    DrawText(TextFormat("#%02X%02X%02X", cur.r, cur.g, cur.b),
             (int)p->previewRect.x + 32, (int)p->previewRect.y + 4, 20, LIGHTGRAY);
    DrawText("click outside to close", (int)p->panelRect.x + 10,
             (int)p->panelRect.y + 248, 10, GRAY);
}