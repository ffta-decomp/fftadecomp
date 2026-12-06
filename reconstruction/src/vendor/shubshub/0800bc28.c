#include "abi/upstream/shubshub/pin-f6df61ff/ffta.h" /* Imported from https://github.com/shubshub/fftadecomp, commit f6df61ff17768901c47265fab4b261ca541e802c; src/0800BC28.c; original SHA256 3c35a3ec854f27e640094d4f65fd9508b4b4bc6c63c2b6795297211d24e2d15f; original notices retained; no additional license grant. */

/* 0x0800BC28..0x0800BC4C: 36 bytes. */
typedef struct {
    u8 unknown_00[0x18];
    s16 x;
    s16 y;
    u8 unknown_1C[0x0C];
} Record0800BC28;

extern Record0800BC28 g_records_02009000[];

void func_0800BC28(u8 index, s16 *x, s16 *y)
{
    *x = g_records_02009000[index].x;
    *y = g_records_02009000[index].y;
}
