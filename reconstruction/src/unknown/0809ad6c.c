/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/0809AD6C.c
 * Original SHA-256: d4d60d70c996d0b7ecd218e7d25c6ec992a4ac91382876deeab6022802373564
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
#include "abi/upstream/shubshub/ffta.h"

typedef struct {
    u8 unknown_00[0x5C];
    s16 counter;
} CounterObject;

/* 0809AD6C..0809AD92: 38 bytes. */
u32 func_0809AD6C(CounterObject *object, const CounterObject *excluded)
{
    if (object != excluded && object->counter >= 0) {
        if (object->counter > 97)
            object->counter = 98;
        object->counter++;
    }
    return 1;
}
