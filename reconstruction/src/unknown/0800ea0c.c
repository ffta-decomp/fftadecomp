#include "abi/upstream/shubshub/headers-bad4d0d19d61/ffta.h" /* Imported from https://github.com/shubshub/fftadecomp; commit e1149cf7e771448e8d531abeded13923916237fc; src/0800EA0C.c; SHA256 29dfd3118bc2966e8678fea47dbf6da6a1f96d499d6c364e0a1ab6cda0b0fa78; upstream contributors; original notices retained; no additional license grant inferred. */

/* Target: [0x0800EA0C, 0x0800ED58), 844 bytes, 404 instructions. */
/* Fills the scanline spans of an ellipse; equal radii go to the circle filler. */

typedef struct {
    u16 left;
    u16 right;
} CircleSpan;

extern u8 data_02009160;
extern s32 func_08141870(s32 numerator, s32 denominator);
extern void func_0800E718(s16 center_x, s16 center_y, u16 radius,
                          CircleSpan *spans, u8 clip);

static inline void fill_wide_ellipse(s16 center_x, s16 center_y,
                                     u16 radius_x, u16 radius_y,
                                     CircleSpan *spans, u8 clip)
{
    s16 y = 0;
    s32 scaled_x = 0;
    s16 previous_x = -1;
    s16 x = radius_x;
    s16 error = radius_x;

    while (x >= y) {
        s32 scaled_y;
        u16 left, right;
        s16 row;

        if (x != previous_x) {
            scaled_x = func_08141870(x * radius_y, radius_x);
            previous_x = x;
        }
        scaled_y = func_08141870(y * radius_y, radius_x);

        left = center_x - x;
        right = center_x + x + data_02009160;
        row = center_y + scaled_y;
        if (row >= 0 && (clip == 0 || row < 160)) {
            spans[row].left = left;
            spans[row].right = right;
        }
        row = center_y - scaled_y;
        if (row >= 0 && (clip == 0 || row < 160)) {
            spans[row].left = left;
            spans[row].right = right;
        }

        left = center_x - y;
        right = center_x + y + data_02009160;
        row = center_y + scaled_x;
        if (row >= 0 && (clip == 0 || row < 160)) {
            spans[row].left = left;
            spans[row].right = right;
        }
        row = center_y - scaled_x;
        if (row >= 0 && (clip == 0 || row < 160)) {
            spans[row].left = left;
            spans[row].right = right;
        }

        if ((error += 1 - 2 * y++) < 0)
            error += 2 * (x-- - 1);
    }
}

static inline void fill_tall_ellipse(s16 center_x, s16 center_y,
                                     u16 radius_x, u16 radius_y,
                                     CircleSpan *spans, u8 clip)
{
    s16 x = 0;
    s32 scaled_y = 0;
    s16 previous_y = -1;
    s16 y = radius_y;
    s16 error = radius_y;

    while (y >= x) {
        s32 scaled_x;
        u16 left, right;
        s16 row;

        if (y != previous_y) {
            scaled_y = func_08141870(y * radius_x, radius_y);
            previous_y = y;
        }
        scaled_x = func_08141870(x * radius_x, radius_y);

        left = center_x - scaled_y;
        right = center_x + scaled_y + data_02009160;
        row = center_y + x;
        if (row >= 0 && (clip == 0 || row < 160)) {
            spans[row].left = left;
            spans[row].right = right;
        }
        row = center_y - x;
        if (row >= 0 && (clip == 0 || row < 160)) {
            spans[row].left = left;
            spans[row].right = right;
        }

        left = center_x - scaled_x;
        right = center_x + scaled_x + data_02009160;
        row = center_y + y;
        if (row >= 0 && (clip == 0 || row < 160)) {
            spans[row].left = left;
            spans[row].right = right;
        }
        row = center_y - y;
        if (row >= 0 && (clip == 0 || row < 160)) {
            spans[row].left = left;
            spans[row].right = right;
        }

        if ((error += 1 - 2 * x++) < 0)
            error += 2 * (y-- - 1);
    }
}

void func_0800EA0C(s16 center_x, s16 center_y, u16 radius_x, u16 radius_y,
                   CircleSpan *spans, u8 clip)
{
    if (radius_x == 0 || radius_y == 0)
        return;
    if (clip == 0)
        center_y = radius_y;
    if (radius_x == radius_y)
        func_0800E718(center_x, center_y, radius_x, spans, clip);
    else if (radius_x > radius_y)
        fill_wide_ellipse(center_x, center_y, radius_x, radius_y,
                          spans, clip);
    else
        fill_tall_ellipse(center_x, center_y, radius_x, radius_y,
                          spans, clip);
}
