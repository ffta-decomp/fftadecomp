#include "abi/upstream/shubshub/pin-f6df61ff/ffta.h" /* Imported shubshub/fftadecomp f6df61ff17768901c47265fab4b261ca541e802c src/0801348C.c; original notices retained; no additional license grant. */

/* 0x0801348C..0x08013526: 154 bytes. */
extern s16 func_0801344C(u16 *, s16);

s16 func_0801348C(u16 *buffer, s16 index, u8 offset)
{
    s16 result = func_0801344C(buffer, index);

    if (offset != 0) {
        u16 *entry = buffer;
        u16 increment = offset & 0xF;
        int remaining;

        increment |= (increment << 4) | (increment << 8) | (increment << 12);
        for (remaining = 63; remaining >= 0; --remaining, ++entry) {
            if (*entry != 0) {
                u16 value = *entry;

                if (value & 0x000F)
                    value += increment & 0x000F;
                if (value & 0x00F0)
                    value += increment & 0x00F0;
                if (value & 0x0F00)
                    value += increment & 0x0F00;
                if (value & 0xF000)
                    value += increment & 0xF000;
                *entry = value;
            }
        }
    }
    return result;
}
