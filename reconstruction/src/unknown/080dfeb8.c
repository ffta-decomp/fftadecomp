/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/080DFEB8.c
 * Original SHA-256: 0e0e4a28e1d3d9c62a440d7e2713ac4a89a31c115dfc3945bd127e44bc10de3c
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
#include "abi/upstream/shubshub/ffta.h"

extern u32 func_08005BB0(const void *object);

/* Complete [0x080DFEB8, 0x080DFECC): 20 bytes. */
u32 func_080DFEB8(const void *object)
{
    if (func_08005BB0(object) != 0)
        return 1;
    return 0;
}
