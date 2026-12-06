/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/08010058.c
 * Original SHA-256: 74eb4aef376f7a31397acede3eaf86b2af986605292aa054415270644cdc621f
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
#include "abi/upstream/shubshub/ffta.h"

typedef struct {
    u16 start;
    u16 end;
} RenderRange08010058;

typedef struct {
    s16 x;
    s16 y;
    u16 unknown_04;
    u16 flags;
    RenderRange08010058 ranges[160];
} RenderState08010058;

RenderState08010058 *func_0800C614(void *object);
void func_0800C64C(void *object);

void func_08010058(void *object, u16 first, u8 count, u8 start, u8 end)
{
    RenderState08010058 *state = func_0800C614(object);
    s32 row = (s16)first;
    s32 i;

    for (i = 0; i < count; i++, row++) {
        if (row < 0)
            continue;
        if (row >= 160)
            break;
        state->ranges[row].start = start;
        state->ranges[row].end = end;
    }
    func_0800C64C(object);
}
