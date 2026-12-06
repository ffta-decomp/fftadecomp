/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/0800DBE8.c
 * Original SHA-256: 515d1ce8506996da58218f8a54ce99f114a289da2f24ebbac658d92e319f3d7e
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
#include "abi/upstream/shubshub/ffta.h"

typedef struct {
    u8 unknown_00[0x178];
    u16 scanlines[160];
} RenderState0800DBE8;

RenderState0800DBE8 *func_0800C614(void *object);
void func_0800C64C(void *object);

void func_0800DBE8(void *object, s16 first, u8 count, const u16 *source)
{
    RenderState0800DBE8 *state;
    s32 row;
    s32 i;

    if (first >= 160)
        return;
    state = func_0800C614(object);
    row = first;
    for (i = 0; i < count; i++, row++) {
        if (row < 0)
            continue;
        if (row >= 160)
            break;
        state->scanlines[row] = source[i];
    }
    func_0800C64C(object);
}
