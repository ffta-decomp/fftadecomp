/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: b8a0b09c44b4492f398360d67c2bb89e943b7984
 * Original file: src/0804FD24.c
 * Original SHA-256: 1e483f0f008a02dbb9a68fbdf7ec0ef6069a9d8e7322cea755ce65b64cc10ac5
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred.
 */
#include "ffta.h"

extern s32 func_081426B8(s32 numerator, s32 denominator);
extern s32 func_08142950(s32 numerator, s32 denominator);

/* Complete target [0x0804FD24, 0x0804FD60), 60 bytes. */
void func_0804FD24(u16 *output, u16 value)
{
    u8 first = (u8)func_081426B8((s16)value, 10);

    if (first != 0)
        output[0] = first + 0xD01E;
    else
        output[0] = 0;
    output[1] = (u8)func_08142950((s16)value, 10) + 0xD01E;
}
