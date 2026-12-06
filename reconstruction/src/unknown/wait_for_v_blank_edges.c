/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/080033C8.c
 * Original SHA-256: 2bd71366c6d1b0281d7d364d3e5b3cc5aa1e8acbcdd6a98dbf226d09ccf58cec
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
#include "abi/upstream/shubshub/ffta.h"

/* plausible: DISPSTAT at 0x04000004 is MMIO hardware and changes during polling. */
#define DISPSTAT (*(volatile u16 *)0x04000004)

/* Complete target: [0x080033C8, 0x08003410), 72 bytes. */
void func_080033C8(u16 count)
{
    u16 i;

    for (i = 0; i < count; i++) {
        while (DISPSTAT & 1) {
        }
        while (!(DISPSTAT & 1)) {
        }
    }
}
