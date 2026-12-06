#include "abi/upstream/shubshub/pin-f6df61ff/ffta.h" /* Imported shubshub/fftadecomp f6df61ff17768901c47265fab4b261ca541e802c src/08018C94.c; original notices retained; no additional license grant. */

/* 08018C94..08018CB6: 34 bytes. */
u16 func_08018C94(u8 *destination, u8 value)
{
    destination[0] = 0x40;
    destination[1] = 0x6C;
    if (value == 3)
        destination[2] = 3;
    else
        destination[2] = 0;
    return 3;
}
