/* Source reuse: shubshub/fftadecomp aac1e1343862fc1cfc96148120ca2c6e1336334b, src/080B7FC8.c.
 * No independent-authorship claim or additional license grant; original notices retained. */
/* Upstream reuse/adaptation: https://github.com/shubshub/fftadecomp
 * aac1e1343862fc1cfc96148120ca2c6e1336334b, src/080B7FC8.c
 * Git blob 5e23e63c2bdc159a56cf77ce847cf329d754c3ab.
 * Original ordered operations retained; source-local motion interface names.
 */
#include "ffta/types.h"

/* The display records of src/080B8100.c (Display080B8100): callers pass
 * &menu->display[0..6] (0x080B844A, 0x080B84AE, 0x080B8514-0x080B8550) and
 * draw resource at +0 with ldrsh x/y at +4/+6 (0x080B8472-0x080B8486).
 */
typedef struct DisplayMotionView {
    const void *resource;
    s16 x;
    s16 y;
    u8 unknown_08[4];
    s16 target_x;
    s16 target_y;
    s16 divisor_x;
    s16 divisor_y;
    s16 min_step_x;
    s16 min_step_y;
    u16 approach;
    u8 unknown_1a[6];
} DisplayMotionView;

extern s32 DivideDisplayMotionSigned(s32 numerator, s32 denominator) __asm__("func_081426B8");

/* Preserve zero-step behavior and the retreat branch's pre-update bounds
 * checks. The U16 biased tests retain the original signed-coordinate wrap. */
enum {
    DISPLAY_MOTION_POSITION_BIAS = 0x20,
    DISPLAY_MOTION_BIASED_X_MAX = 0x12F,
    DISPLAY_MOTION_BIASED_Y_MAX = 0xDF
};

/* Complete [0x080B7FC8, 0x080B8100): 312 bytes, 151 reached instructions.
 */
u8 AdvanceDisplayMotion(DisplayMotionView *display) __asm__("CoreClosure31_000B7FC8");

u8 AdvanceDisplayMotion(DisplayMotionView *display)
{
    s16 dx = display->target_x - display->x;
    s16 dy = display->target_y - display->y;
    s16 step_x;
    s16 step_y;

    if (display->divisor_x != 0)
        step_x = DivideDisplayMotionSigned(dx, display->divisor_x);
    else
        step_x = 0;
    if (display->divisor_y != 0)
        step_y = DivideDisplayMotionSigned(dy, display->divisor_y);
    else
        step_y = 0;

    if ((step_x < 0 ? -step_x : step_x) < display->min_step_x) {
        if (step_x < 0)
            step_x = -display->min_step_x;
        if (step_x > 0)
            step_x = display->min_step_x;
    }
    if ((step_y < 0 ? -step_y : step_y) < display->min_step_y) {
        if (step_y < 0)
            step_y = -display->min_step_y;
        if (step_y > 0)
            step_y = display->min_step_y;
    }

    if (display->approach != 0) {
        if (dx == 0 && dy == 0)
            return 0;
        if ((dx < 0 ? -dx : dx) < display->min_step_x)
            step_x = dx;
        if ((dy < 0 ? -dy : dy) < display->min_step_y)
            step_y = dy;
        display->x += step_x;
        display->y += step_y;
        return 1;
    } else {
        if ((u16)(display->x + DISPLAY_MOTION_POSITION_BIAS) > DISPLAY_MOTION_BIASED_X_MAX)
            return 0;
        if ((u16)(display->y + DISPLAY_MOTION_POSITION_BIAS) > DISPLAY_MOTION_BIASED_Y_MAX)
            return 0;
        display->x -= step_x;
        display->y -= step_y;
        return 1;
    }
}
