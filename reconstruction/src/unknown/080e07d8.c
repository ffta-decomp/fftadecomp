/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/080E07D8.c
 * Original SHA-256: d50f524e6871716aa9352321fcf8cbf2295126083d4d20ab6a4a4f4f65d8851f
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
#include "abi/upstream/shubshub/ffta.h"

/* 080E07D8: 00b525f7e9f9002801d1002000e0012002bc0847 */
extern u32 func_08005BB0(const void *object);

u32 func_080E07D8(const void *object)
{
    if (func_08005BB0(object) != 0)
        return 1;
    else
        return 0;
}
