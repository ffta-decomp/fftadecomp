/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/08035B64.c
 * Original SHA-256: cc280db5dfedf1a2c0cc048ef81f5e96fa86495dc8f55b87decf052042c495d6
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
#include "abi/upstream/shubshub/ffta.h"

// Complete 08035B64..08035BD4: 112 bytes, 51 instructions.
// Clears an eight-halfword buffer, then writes `value` right-aligned in
// decimal as tile codes (base + 0x1E + digit) ending at dst[count - 1],
// padding the remaining digits with the tile base itself.

extern void func_0814186C(const void *source, void *destination, u32 control);
extern u32 func_08142AB0(u32, u32);
extern u32 func_08142B28(u32, u32);

void func_08035B64(u16 *dst, u16 count, u32 value, u16 base)
{
    u16 clear;
    u16 *fill = &clear;
    u16 i;

    *fill = 0;
    func_0814186C(fill, dst, 0x01000008);
    dst += count;
    dst--;
    for (i = count; i != 0;) {
        *dst-- = func_08142B28(value, 10) + (u16)(base + 0x1E);
        i--;
        value = func_08142AB0(value, 10);
        if (value == 0)
            break;
    }
    for (; i != 0; i--)
        *dst-- = base;
}
