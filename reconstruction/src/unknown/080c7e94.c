/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/080C7E94.c
 * Original SHA-256: d9e2a8d34b3390c73b384912ed244857791a32377d6c9d3ecc7425f21d2e6b5d
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
#include "abi/upstream/shubshub/ffta.h"

typedef struct {
    u8 unknown_00[0x14];
    u32 flags;
} Object080C7E94;

/* Target [0x080C7E94, 0x080C7EA2): 4169022252421140416101207047. */
int func_080C7E94(Object080C7E94 *object)
{
    object->flags &= ~1u;
    return 1;
}
