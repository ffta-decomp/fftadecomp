/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/08011710.c
 * Original SHA-256: 66783658f0dafa87d965063f8322fe496170bc5a631e26038a00c52799e8186b
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
#include "abi/upstream/shubshub/ffta.h"

/* 08011710..08011744: 52 bytes. */
s16 func_08011710(void *const *entries, u16 count)
{
    s16 index;

    for (index = 0; index < count; index++) {
        if (entries[index] == 0)
            return index;
    }
    return -1;
}
