#include "abi/upstream/shubshub/pin-f6df61ff/ffta.h" /* Imported from https://github.com/shubshub/fftadecomp, commit f6df61ff17768901c47265fab4b261ca541e802c; src/081428E4.c; original SHA256 aad25f96bfc3543ee6d155700ebfcbe7c0926c86bf6b41f51d99a2b178dcc0d2; original notices retained; no additional license grant. */

/* __floatdidf from agbcc's libgcc2.c, [0x081428E4, 0x08142950).
 * Copyright (C) 1989, 1992-1998 Free Software Foundation, Inc.
 * SPDX-License-Identifier: GPL-2.0-or-later WITH GCC-exception-2.0
 */
#define WORD_SIZE (sizeof(s32) * 8)
#define HIGH_HALFWORD_COEFF (1ULL << (WORD_SIZE / 2))
#define HIGH_WORD_COEFF (1ULL << WORD_SIZE)

double func_081428E4(long long value)
{
    double result;

    result = (s32)(value >> WORD_SIZE);
    result *= HIGH_HALFWORD_COEFF;
    result *= HIGH_HALFWORD_COEFF;
    result += (u32)(value & (HIGH_WORD_COEFF - 1));
    return result;
}
