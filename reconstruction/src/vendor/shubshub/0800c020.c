#include "abi/upstream/shubshub/pin-f6df61ff/ffta.h" /* Imported from https://github.com/shubshub/fftadecomp, commit f6df61ff17768901c47265fab4b261ca541e802c; src/0800C020.c; original SHA256 af181bf8af75f2ac2556afaf09de2ca9f7fc0a87d59ba97c1ff24543e10c16ab; original notices retained; no additional license grant. */

typedef struct {
    u8 *buffer;
    u32 source;
    u16 format;
    u16 size;
    u8 width;
    u8 height;
    u16 byte_count;
    u16 field_10;
    u16 unknown_12;
    u32 field_14;
    s16 x;
    s16 y;
    u8 field_1C;
    u8 unknown_1D;
    u16 field_1E;
    u16 field_20;
    u8 unknown_22[6];
} Record02009000;

extern Record02009000 g_records_02009000[];

/* 0x0800C020..0x0800C038, 24 bytes. func_0800AFAC installs this layer size. */
u16 func_0800C020(u8 index)
{
    return g_records_02009000[index].size;
}
