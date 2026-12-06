/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/0801121C.c
 * Original SHA-256: 2fc49305ba7c370ac1967b4af45863b3d429cb1143df9187cf9e1eba625b51cf
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
/* func_0801121C - 0x0801121C, 44 bytes (0x0801121C .. 0x08011248)
 *
 *   push {r4, lr}
 *   lsls r1, r1, #16      (s16) parameter
 *   adds r2, r0, #0       item
 *   lsrs r3, r1, #16      the parameter, as it goes into the halfword field
 *   cmp r1, #0
 *   bne  0x08011234       flag != 0 -> set bit 11
 *   ldrh r1, [r2, #0x14]
 *   ldr  r0, [pc, #4]     0x0000F7FF
 *   ands r0, r1
 *   b    0x0801123E
 *   .word 0x0000F7FF      literal pool
 *   ldrh r1, [r2, #0x14]  0x08011234
 *   movs r4, #0x80
 *   lsls r4, r4, #4       0x0800
 *   adds r0, r4, #0
 *   orrs r0, r1
 *   strh r0, [r2, #0x14]  0x0801123E
 *   strh r3, [r2, #0x16]
 *   pop {r4}
 *   pop {r0}
 *   bx  r0
 *
 * Bit 11 of the halfword at +0x14 follows the flag: clear when it is zero,
 * set otherwise; the flag itself lands in the halfword at +0x16.
 */

#include "graphics/animation.h"

typedef struct {
    u8 unknown_00[0x14];
    u16 flags;
    u16 repeat_count;
} ObjectAnimationRepeatView;

void SetObjectAnimationRepeatCount(ObjectAnimationRepeatView *arg, s16 count)
    __asm__("func_0801121C");

void SetObjectAnimationRepeatCount(ObjectAnimationRepeatView *arg, s16 count)
{
    ObjectAnimationRepeatView *item = arg;

    if (count == 0)
        item->flags &= 0xF7FF;
    else
        item->flags |= ANIMATION_REPEAT_COUNTDOWN;

    item->repeat_count = count;
}
