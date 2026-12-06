/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/08148084.c
 * Original SHA-256: 120e5d00f4c57ca853662db8b7d409570400525228405989e9d92fb6bc7a10b8
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
#include "abi/upstream/shubshub/ffta.h"

extern void *func_08147124(u16 first, u16 last, u16 amount, u16 setting,
                           u16 value, const void *data);

/* Target: complete [0x08148084, 0x081480C4), 64 bytes.
 * 10b582b00004000c041c0904090c1204120c1b041b0c611801390904090c0748
 * 814200d9011c009304980190201c0023fff736f802b010bc02bc0847ff010000
 */
void *func_08148084(u16 first, u16 count, u16 amount, u16 value,
                    const void *data)
{
    u16 last = first + count - 1;

    if (last > 511)
        last = 511;
    return func_08147124(first, last, amount, 0, value, data);
}
