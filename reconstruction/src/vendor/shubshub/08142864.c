#include "abi/upstream/shubshub/pin-f6df61ff/ffta.h" /* Imported from https://github.com/shubshub/fftadecomp, commit f6df61ff17768901c47265fab4b261ca541e802c; src/08142864.c; original SHA256 39683db4c1bb3adae2199bdfff9776d281b7398673e0bf9c481bc5cffb9ca943; original notices retained; no additional license grant. */

/* __fixunsdfsi from agbcc's libgcc2.c, built with 32-bit long.
 * Copyright (C) 1989, 1992-1998 Free Software Foundation, Inc.
 * SPDX-License-Identifier: GPL-2.0-or-later WITH GCC-exception-2.0
 */
u32 func_08142864(double value)
{
    if (value >= 2147483648.0)
        return (u32)(s32)(value + -2147483648.0) + 0x80000000u;
    return (s32)value;
}
