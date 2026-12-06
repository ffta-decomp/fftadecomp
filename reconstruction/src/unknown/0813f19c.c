/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/0813F19C.c
 * Original SHA-256: 2c713ade9bdabf44fb8df34e0395db27058221563ba91649a3417660c8300134
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
#include "abi/upstream/shubshub/ffta.h"

extern s32 func_081426B8(s32 numerator, s32 denominator);

s32 func_0813F19C(s16 first, s16 second, u16 duration, u16 elapsed)
{
    if (elapsed >= duration)
        return second;

    first += func_081426B8((second - first) * elapsed, duration);
    return first;
}
