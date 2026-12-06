#include "abi/upstream/shubshub/headers-d50b4fb21d3fa8cf-raw/ffta.h" /* Source reuse: shubshub/fftadecomp aac1e1343862fc1cfc96148120ca2c6e1336334b, src/08016A98.c; original notices retained, no additional license grant. */

extern void BiosCpuSet(const void *source, void *destination, u32 control)
    __asm__("func_0814186C");

/* 08016A98..08016AEC, 84 bytes. Clear a rectangle of tilemap entries. */
void ClearTilemapRectangle(u16 *destination, u8 width, u8 height,
                           u16 unused_value, u8 stride)
    __asm__("func_08016A98");

void ClearTilemapRectangle(u16 *destination, u8 width, u8 height,
                           u16 unused_value, u8 stride)
{
    u16 *row = destination;
    s32 remaining = height;

    while (remaining != 0) {
        s32 byte_count = width * 2;
        u16 zero;
        u16 *source = &zero;

        *source = 0;
        BiosCpuSet(source, row, 0x01000000 | ((byte_count / 2) & 0x1FFFFF));
        row += stride;
        remaining--;
    }
}
