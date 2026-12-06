#include "ffta/types.h"

typedef struct {
    u16 width;
    u16 height;
} SpriteDimensions;

typedef struct {
    s32 top;
    s32 bottom;
    s32 left;
    s32 right;
} SpriteBounds;

extern const SpriteDimensions SpriteSizeTable[];

s32 DecodeSpriteBounds(const volatile u8 *stream, u32 origin_x, u32 origin_y,
                       u8 flip_x, u8 flip_y, SpriteBounds *bounds)
    asm("Embedded42_00A38FC8");

s32 DecodeSpriteBounds(const volatile u8 *stream, u32 origin_x, u32 origin_y,
                       u8 flip_x, u8 flip_y, SpriteBounds *bounds)
{
    const volatile u8 *entry = stream + 2;
    u16 remaining;

    if ((stream[0] | (stream[1] << 8)) == 0)
        return 0;

    remaining = stream[0] | (stream[1] << 8);
    if ((s16)remaining > 0) {
        u32 shifted_count;

        do {
            register const SpriteDimensions *size asm ("r4");
            register u32 table_offset asm ("r1");
            u16 x;
            u16 y;
            register u32 packed_y asm ("r2");
            register u32 y_work asm ("r1");
            register u32 x_work asm ("r1");
            register u32 x_test asm ("r0");
            register u32 packed_x asm ("r3");
            u32 x_low;
            register u32 x_high asm ("r0");

            table_offset = ((entry[1] >> 6) * 4 + (entry[3] >> 6)) * sizeof(*size);
            asm ("" : "+r" (table_offset));
            size = (const SpriteDimensions *)((const u8 *)SpriteSizeTable + table_offset);
            asm volatile ("" : : "r" (size));
            x_low = entry[2];
            x_high = entry[3];
            asm volatile ("" : : "r" (x_high));
            x_high &= 1;
            packed_x = (x_high << 8) | x_low;
            asm volatile ("" : : "r" (packed_x));
            x_work = packed_x;
            asm ("" : "+r" (x_work));
            x_test = x_work;
            asm ("" : "+r" (x_test));
            x_test &= 0x100;
            asm ("" : "+r" (x_test));
            if (x_test) {
                register u32 sign_fill asm ("r3") = 0xffffff00u;
                register u32 fill_operand asm ("r0");
                asm ("" : "+r" (sign_fill));
                fill_operand = sign_fill;
                asm ("" : "+r" (fill_operand));
                x_work |= fill_operand;
                asm ("" : "+r" (x_work));
                fill_operand = x_work << 16;
                asm ("" : "+r" (fill_operand));
                packed_x = fill_operand >> 16;
            }
            if (flip_x) {
                register s32 displacement asm ("r0") = (s16)packed_x;
                asm ("" : "+r" (displacement));
                x = origin_x - displacement - size->width;
            } else {
                register s32 displacement asm ("r0") = (s16)packed_x;
                asm ("" : "+r" (displacement));
                x = displacement + origin_x;
            }

            packed_y = entry[0];
            asm ("" : "+r" (packed_y));
            y_work = packed_y;
            asm ("" : "+r" (y_work));
            if (0x80 & y_work) {
                register s32 sign_fill asm ("r2") = -128;
                register u32 fill_operand asm ("r0");
                asm ("" : "+r" (sign_fill));
                fill_operand = sign_fill;
                asm ("" : "+r" (fill_operand));
                y_work |= fill_operand;
                asm ("" : "+r" (y_work));
                fill_operand = y_work << 16;
                asm ("" : "+r" (fill_operand));
                packed_y = fill_operand >> 16;
            }
            if (flip_y) {
                register s32 displacement asm ("r0") = (s16)packed_y;
                asm ("" : "+r" (displacement));
                y = origin_y - displacement - size->height;
            } else {
                register s32 displacement asm ("r0") = (s16)packed_y;
                asm ("" : "+r" (displacement));
                y = displacement + origin_y;
            }

            bounds->left = (s16)x;
            bounds->right = (s16)x + (s16)size->width;
            bounds->top = (s16)y;
            bounds->bottom = (s16)y + (s16)size->height;
            bounds++;
            shifted_count = (u32)remaining << 16;
            shifted_count += 0xffff0000;
            entry += 6;
            remaining = shifted_count >> 16;
        } while ((s32)shifted_count > 0);
    }

    return (s16)(stream[0] | (stream[1] << 8));
}
