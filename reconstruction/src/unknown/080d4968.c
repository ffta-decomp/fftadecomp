/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/080D4968.c
 * Original SHA-256: 150b55cca1ec4a327c8a8762329959a8bb21546a4597d4133721dc0610846579
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
#include "abi/upstream/shubshub/ffta.h"

/* 0x080D4968..0x080D499C: 52 bytes. */
s16 func_080D4968(const u32 *handles, u16 count)
{
    s16 i;

    for (i = 0; i < count; i++) {
        if (handles[i] == 0)
            return i;
    }
    return -1;
}
