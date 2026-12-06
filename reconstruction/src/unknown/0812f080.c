/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/0812F080.c
 * Original SHA-256: 6293c99a25c819c8a7c0f017e71e126497e99e01ded4bdb2f59d59ac5b164962
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
#include "abi/upstream/shubshub/ffta.h"

typedef struct Object Object;
extern s32 func_0812C8DC(const Object *source, const Object *target,
                         u32 mode, u32 option);

/* Complete [0x0812F080, 0x0812F090): 16 bytes, 7 instructions. */
s32 func_0812F080(const Object *source, const Object *target, u8 mode)
{
    return func_0812C8DC(source, target, mode, 0);
}
