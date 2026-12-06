/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/0800BE34.c
 * Original SHA-256: b7812dd07371e13b454a22df8c9d06bd4b64b94c9361c0baab8e8b5eec063740
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
#include "abi/upstream/shubshub/ffta.h"

/* 0x0800BE34..0x0800BE58: 36 bytes, including the clear mask. */
typedef struct {
    u8 unknown_00[2];
    u16 flags;
} Object0800BE34;

void func_0800BE34(Object0800BE34 *object, u32 enabled)
{
    if (enabled != 0)
        object->flags |= 0x0800;
    else
        object->flags &= 0xf7ff;
}
