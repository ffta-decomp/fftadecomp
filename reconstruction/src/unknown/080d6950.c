#include "ffta/types.h"

extern u8 DecodeGridByte(const u8 **stream, u16 *cursor, u32 encoded);

void DecodeClippedGrid(u8 *grid, u16 origin_x, u16 origin_y,
                       const u8 *stream, u8 width, u8 height,
                       u16 bias, u8 encoded)
    asm("CoreClosure31_000D6950");

void DecodeClippedGrid(u8 *grid, u16 origin_x, u16 origin_y,
                       const u8 *stream, u8 width, u8 height,
                       u16 bias, u8 encoded)
{
    u16 cursor;
    s16 row;
    register u32 decode_mode asm ("r10") = encoded;

    asm ("" : "+r" (decode_mode));
    cursor = 0;
    row = 0;
    if (row < height) {
        s32 signed_origin_y = (s16)origin_y;
        asm ("" : "+r" (signed_origin_y));
        do {
            u32 lifted_row = (u32)(u16)row << 16;
            s32 y = (s16)(signed_origin_y + ((s32)lifted_row >> 16));

            register u32 saved_row asm ("r9") = lifted_row;
            asm ("" : "+r" (saved_row));

            if (y < 0)
                goto next_row;
            asm ("" : "+r" (y));
            if (y <= 31) {
                u8 *destination_row = grid + y * 32;
                s16 column = 0;

                if (column < width) {
                    register u32 lifted_origin_x asm ("r0") = (u32)origin_x << 16;
                    register s32 signed_origin_x asm ("r6");

                    asm ("" : "+r" (lifted_origin_x));
                    signed_origin_x = (s32)lifted_origin_x >> 16;
                    asm ("" : "+r" (signed_origin_x));
                    do {
                        register u32 lifted_column asm ("r1") = (u32)(u16)column << 16;
                        s32 x;
                        register u32 saved_column asm ("r5");

                        asm ("" : "+r" (lifted_column));
                        x = (s16)(signed_origin_x + ((s32)lifted_column >> 16));
                        saved_column = lifted_column;

                        asm ("" : "+r" (saved_column));

                        if (x < 0)
                            goto next_column;
                        asm ("" : "+r" (x));
                        if (x <= 31) {
                            u8 *destination = destination_row + x;
                            register u32 value asm ("r0") = DecodeGridByte(&stream, &cursor, decode_mode);
                            asm ("" : "+r" (value));

                            if (bias != 0) {
                                u32 decoded = value;
                                register s32 adjusted asm ("r0") = (s16)bias;
                                asm ("" : "+r" (adjusted));
                                if (decoded == 255)
                                    adjusted = 255;
                                else
                                    adjusted = decoded + adjusted;
                                asm ("" : "+r" (adjusted));
                                value = (u8)adjusted;
                            }
                            asm ("" : "+r" (value));
                            *destination = value;
                        }
next_column:
                        {
                            register u32 next_column asm ("r0") = saved_column + 0x10000;
                            asm ("" : "+r" (next_column));
                            column = (s32)next_column >> 16;
                        }
                    } while (column < width);
                }
            }
next_row:
            row = (s32)(saved_row + 0x10000) >> 16;
        } while (row < height);
    }
}
