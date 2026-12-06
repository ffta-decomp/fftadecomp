#include "abi/upstream/shubshub/headers-bad4d0d19d61/ffta.h" /* Imported from https://github.com/shubshub/fftadecomp; commit e1149cf7e771448e8d531abeded13923916237fc; src/0800BC08.c; SHA256 9eccf32a5ace2090dedae4a4638b7748e4395bc3a9f371623224a57277f76602; upstream contributors; original notices retained; no additional license grant inferred. */

/* 0x0800BC08 .. 0x0800BC28: 32 bytes. */
typedef struct {
    u8 unknown_00[0x18];
    s16 x;
    s16 y;
    u8 unknown_1C[0x0C];
} Record0800BC08;

extern Record0800BC08 g_records_02009000[];

void func_0800BC08(u8 index, s16 x, s16 y)
{
    g_records_02009000[index].x = x;
    g_records_02009000[index].y = y;
}
