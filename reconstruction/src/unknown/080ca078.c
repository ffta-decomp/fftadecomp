/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/080CA078.c
 * Original SHA-256: 2b91c4d4e12b24756a449543e2edcf7351da5cf74ce9b0986a8021b3c8b65946
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
#include "abi/upstream/shubshub/ffta.h"

extern u8 g_state_02000080[];

/* Complete target [0x080CA078, 0x080CA0BC), 68 bytes. */
u8 func_080CA078(void)
{
    s32 total = 0;
    s32 count = 0;
    u32 state = (u32)g_state_02000080;
    const u8 *record = (const u8 *)(state + 4);
    s32 remaining;

    for (remaining = 0; remaining < 24; remaining++) {
        if (record[0] != 0) {
            total += record[5];
            count++;
        }
        record += 0x108;
    }
    {
        s32 result;

        if (count != 0) {
            result = total / count;
            if (result == 0)
                result = 1;
        } else {
            result = 1;
        }
        return result;
    }
}
