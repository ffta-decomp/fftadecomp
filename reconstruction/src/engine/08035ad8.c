#include "ffta/types.h" /* Imported from https://github.com/shubshub/fftadecomp, commit ce9961e68f9b1895829cf0e982d911f5959c1cd2; src/08035AD8.c; SHA256 be525ef0c12b689711dd395433bf7fb187038ef7da84290c22212741448150af; original notices retained. */

extern void FillDecimalTileHalfwordsBiosView(const void *source, void *destination, u32 control) __asm__("func_0814186C");
extern u32 DivideDecimalTileUnsigned(u32 value, u32 divisor) __asm__("func_08142AB0");
extern u32 RemainderDecimalTileUnsigned(u32 value, u32 divisor) __asm__("func_08142B28");

enum {
    DECIMAL_TILE_RADIX = 10,
    DECIMAL_TILE_ZERO_OFFSET = 0x1E,
    BIOS_CPU_SET_SOURCE_FIXED = 0x01000000
};

/* Write the number right-aligned and pad free columns with the zero glyph. */
void WriteZeroPaddedDecimalTileRow(u16 *dst, u16 count, u32 value, u16 base) __asm__("func_08035AD8");

void WriteZeroPaddedDecimalTileRow(u16 *dst, u16 count, u32 value, u16 base)
{
    u16 clear;
    u16 *fill = &clear;
    u16 remaining;

    *fill = 0;
    FillDecimalTileHalfwordsBiosView(fill, dst, BIOS_CPU_SET_SOURCE_FIXED | count);
    dst += count;
    dst--;

    for (remaining = count; remaining != 0;) {
        *dst-- = RemainderDecimalTileUnsigned(value, DECIMAL_TILE_RADIX) + (u16)(base + DECIMAL_TILE_ZERO_OFFSET);
        remaining--;
        value = DivideDecimalTileUnsigned(value, DECIMAL_TILE_RADIX);
        if (value == 0)
            break;
    }
    if (remaining != 0) {
        *dst-- = base + DECIMAL_TILE_ZERO_OFFSET;
        remaining--;
        while (remaining != 0) {
            *dst-- = base + DECIMAL_TILE_ZERO_OFFSET;
            remaining--;
        }
    }
}
