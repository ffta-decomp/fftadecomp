#include "ffta/types.h"

/* Other byte selectors retain both halves, as in the original. */
enum {
    WINDOW_CIRCLE_OMIT_LOWER_HALF = 1,
    WINDOW_CIRCLE_OMIT_UPPER_HALF = 2,
};

#define WINDOW_WIDTH 240
#define WINDOW_HEIGHT 160

/* Preserve wrapping to low16 before each signed endpoint clamp. */
#define FIND_WINDOW_LIMITS(center, extent)                              \
    do {                                                                \
        s32 leftDelta = (center) - (extent);                            \
        u32 leftWord, rightWord;                                        \
        __asm__("" : "+l"(leftDelta));                                  \
        leftWord = (u32)leftDelta << 16;                                \
        left = leftWord >> 16;                                          \
        if ((s32)leftWord < 0)                                          \
            left = 0;                                                   \
        __asm__("" : "+l"(left));                                       \
        rightWord = (u32)((center) + (extent) + 1) << 16;               \
        right = rightWord >> 16;                                        \
        if (((s32)rightWord >> 16) > WINDOW_WIDTH)                      \
            right = WINDOW_WIDTH;                                       \
    } while (0)

/* The scanline buffer is byte-observed then byte-written in each lane. */
#define WRITE_WINDOW_ROW(row)                                          \
    do {                                                                \
        u32 shifted = (u32)(row) << 16;                                 \
        if ((shifted >> 16) < WINDOW_HEIGHT) {                         \
            volatile u8 *pair = scanlines + ((s32)shifted >> 15);     \
            (void)pair[1];                                              \
            pair[1] = left;                                             \
            (void)pair[0];                                              \
            pair[0] = right;                                            \
        }                                                               \
    } while (0)

void DrawClippedWindowCircle(u32 rawCenterX, u32 rawCenterY, u32 rawRadius,
                             volatile u8 *scanlines, u32 raw_half_selector)
    __asm__("RemainingBand43_000D9F60");
void DrawClippedWindowCircle(u32 rawCenterX, u32 rawCenterY, u32 rawRadius,
                             volatile u8 *scanlines, u32 raw_half_selector)
{
    u32 xWord = (u16)rawCenterX;
    u32 yWord = (u16)rawCenterY;
    u32 radius = (u16)rawRadius;
    u32 half_selector = (u8)raw_half_selector;
    u32 shiftedCenterX;
    s32 centerX, centerY;
    s32 horizontal;
    register s32 vertical __asm__("r6");
    register s32 error __asm__("r5");
    register u32 left __asm__("r3");
    u32 right;

    __asm__("" : "+l"(xWord), "+l"(yWord), "+l"(radius), "+h"(half_selector));
    if (radius == 0)
        return;
    horizontal = radius;
    vertical = 0;
    __asm__("" : "+l"(vertical));
    error = -2 * horizontal;
    __asm__("" : "+l"(error));
    error += 3;
    if (horizontal < 0)
        return;
    shiftedCenterX = xWord << 16;
    centerX = (s32)shiftedCenterX >> 16;
    centerY = (s32)(yWord << 16) >> 16;

    do {
        register s32 biasedError __asm__("r1");
        register s32 verticalTerm __asm__("r0");

        FIND_WINDOW_LIMITS(centerX, horizontal);
        if (half_selector != WINDOW_CIRCLE_OMIT_LOWER_HALF)
            WRITE_WINDOW_ROW(centerY + vertical);
        if (half_selector != WINDOW_CIRCLE_OMIT_UPPER_HALF)
            WRITE_WINDOW_ROW(centerY - vertical);

        FIND_WINDOW_LIMITS((s32)shiftedCenterX >> 16, vertical);
        if (half_selector != WINDOW_CIRCLE_OMIT_LOWER_HALF)
            WRITE_WINDOW_ROW(centerY + horizontal);
        if (half_selector != WINDOW_CIRCLE_OMIT_UPPER_HALF)
            WRITE_WINDOW_ROW(centerY - horizontal);

        if (error >= 0) {
            horizontal--;
            error -= 4 * horizontal;
        }
        vertical++;
        biasedError = error + 2;
        __asm__("" : "+l"(biasedError));
        verticalTerm = 4 * vertical;
        __asm__("" : "+l"(verticalTerm));
        error = biasedError + verticalTerm;
    } while (horizontal >= vertical);
}
