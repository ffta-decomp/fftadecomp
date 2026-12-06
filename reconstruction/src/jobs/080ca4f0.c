/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/080CA4F0.c
 * Original SHA-256: 0e794c1cfc889aaa4e0b86ce0a1cdecb9edf71432a75b293e5158cb7d12ee31f
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
#include "abi/upstream/shubshub/ffta.h"

typedef struct {
    u8 unknown_00[0x2A];
    u16 entries[5];
} EntryObject;

s32 func_080CA7A4(u16 entry, u8 selector);

s32 func_080CA4F0(const void *object, u8 selector)
{
    s32 sum = 0;
    s32 index;

    for (index = 0; index < 5; index++) {
        if (((const EntryObject *)object)->entries[index] != 0)
            sum += func_080CA7A4(((const EntryObject *)object)->entries[index], selector);
    }
    return sum;
}
