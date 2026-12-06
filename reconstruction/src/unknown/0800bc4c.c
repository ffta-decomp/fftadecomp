/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: b787571731c1d91846a29da77a5dae50e217db45
 * Original file: src/0800BC4C.c
 * Original SHA-256: e8cfd0659965ee61961018cd125c0720b8095cbd9385ddf4f8af0cf77682ad6b
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred.
 */
#include "abi/interfaces/08001fec_bindings.h"

typedef struct {
    u8 unknown_00[0x10];
    u16 flags;
    u8 unknown_12[0x16];
} Record0800BC4C;

extern Record0800BC4C g_records_02009000[];

void func_0800BC4C(u8 index, u8 enabled)
{
    if (enabled)
        g_records_02009000[index].flags |= 1;
    else
        g_records_02009000[index].flags &= 0xFFFE;
}
