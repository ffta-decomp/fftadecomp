/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/0809A0D4.c
 * Original SHA-256: 25d30a931d4e472f592051d63f4f2795e98f46cf431a4691329a7dc48323b3a4
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
#include "abi/upstream/shubshub/ffta.h"

typedef struct {
    u8 unknown00[0x24];
    u32 flags;
} FlagObject;

/* 0x0809A0D4, 30 bytes. */
void func_0809A0D4(FlagObject *object, s32 enabled)
{
    if (enabled)
        object->flags &= ~2;
    else
        object->flags |= 2;
}
