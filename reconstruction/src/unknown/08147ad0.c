/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/08147AD0.c
 * Original SHA-256: 530dc335cab01473001818c3b4c7859c93d3d164918b15aa1baaf7a3ab5b359b
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
#include "abi/upstream/shubshub/ffta.h"

typedef struct {
    u16 color;
    u8 unknown_02[10];
} PaletteEntry08147AD0;

typedef struct PaletteTransition PaletteTransition;

extern PaletteEntry08147AD0 data_03003E68[];
extern PaletteTransition *func_08146E54(u16 start, u16 end, u16 duration, u16 mode);

/* Target: complete [0x08147AD0, 0x08147B28), 88 bytes.
 * 70b50004040c0904090c1204160c611801390904090c0d48814200d9011c231c
 * 8c420bd80a4d0b4a5800c018800040190280581c0004030c8b42f5d9201c321c
 * 0023fff79ff970bc02bc0847ff010000683e0003ff7f0000
 */
PaletteTransition *func_08147AD0(u16 start, u16 count, u16 duration)
{
    u16 end = start + count - 1;
    u16 index;

    if (end > 511)
        end = 511;

    for (index = start; index <= end; index++)
        data_03003E68[index].color = 0x7FFF;

    return func_08146E54(start, end, duration, 0);
}
