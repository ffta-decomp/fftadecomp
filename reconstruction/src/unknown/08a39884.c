#include "ffta/types.h"

void SetSpriteContextBit3(u16 *attributes, u8 clear)
    asm("Embedded42_00A39884");

void SetSpriteContextBit3(u16 *attributes, u8 clear)
{
    register u16 updated asm ("r0");
    register u16 current asm ("r1");

    if (clear) {
        current = *attributes;
        asm ("" : "+r" (current));
        updated = 0xfff7 & current;
    } else {
        current = *attributes;
        asm ("" : "+r" (current));
        updated = 0x0008 | current;
    }

    asm ("" : "+r" (updated));
    *attributes = updated;
}
