#include "text/decimal_cells.h"
/* Continuation of the retained authored source, with the original ABI/constraints. */
typedef signed int s32;
extern u32 NativeUnsignedQuotient(u32,u32) asm("RetailCall_08142ab0");
extern u32 NativeUnsignedRemainder(u32,u32) asm("RetailCall_08142b28");
extern u32 ProcessEncodedTextStream(void *,u32,const u8 *,u32,u32) asm("RetailCall_08015110");
extern void BiosCpuSetHalfwordView(const void *,void *,u32) asm("RetailCall_0814186c");
/* Each displayed cell advances 64 bytes. Preserve all original register
 * constraints and signed leading-cell arithmetic, including narrow widths. */
enum {
    DECIMAL_TOKEN_BUFFER_BYTES = 21,
    DECIMAL_TOKEN_TERMINATOR_OFFSET = 20,
    DECIMAL_LAST_PAIR_INDEX = 9,
    DECIMAL_ZERO_GLYPH_CODE = 0x8118,
    ENCODED_GLYPH_BYTES = 2,
    DECIMAL_CELL_BYTE_SHIFT = 6,
    DECIMAL_CELL_HALFWORD_SHIFT = 5,
    BIOS_CPU_SET_COUNT_MASK = 0x001FFFFF,
    BIOS_CPU_SET_SOURCE_FIXED = 0x01000000
};

void RenderFixedWidthDecimalCells(void *context,u8 *output,u32 number,
                               u32 width_input,u32 style_input)
{
    u8 tokens[DECIMAL_TOKEN_BUFFER_BYTES];
    u16 zero;
    u32 width=(u8)width_input;
    u32 style=(u8)style_input;
    register u32 index asm("r6");
    register u32 code asm("r8");
    register u32 last_pair asm("r9");
    s32 leading_cells;
    tokens[DECIMAL_TOKEN_TERMINATOR_OFFSET]=0;
    code=DECIMAL_ZERO_GLYPH_CODE;
    asm("" : "+r"(code));
    index=0;
    last_pair=DECIMAL_LAST_PAIR_INDEX;
    asm("" : "+r"(last_pair));
next_digit:
    {
        register u32 byte_offset asm("r1")=ENCODED_GLYPH_BYTES*(last_pair-index);
        register u8 *low_byte asm("r4");
        /* The byte offset remains a value through the prefix store, then
         * defines the distinct low-byte destination carried across modulo. */
        asm("" : "+r"(byte_offset));
        tokens[byte_offset]=code>>8;
        byte_offset++;
        low_byte=tokens+byte_offset;
        asm("" : "+r"(low_byte));
        *low_byte=(number % 10u)+code;
        number=(number / 10u);
        if (number==0) goto digits_done;
        {
            register u32 nextIndex asm("r0") = index + 1;
            asm("" : "+r"(nextIndex));
            index = (u8)nextIndex;
        }
        if (index<=DECIMAL_LAST_PAIR_INDEX) goto next_digit;
        if (index<width) goto next_digit;
    }
digits_done:
    leading_cells=(s32)width-(s32)index-1;
    asm("" : "+r"(last_pair));
    ProcessEncodedTextStream(context,(u32)output+((u32)leading_cells<<DECIMAL_CELL_BYTE_SHIFT),
                             tokens+ENCODED_GLYPH_BYTES*(last_pair-index),style,1);
    if ((s32)index < (s32)width-1) {
        zero=0;
        BiosCpuSetHalfwordView(&zero,output,
             (((u32)leading_cells<<DECIMAL_CELL_HALFWORD_SHIFT)&BIOS_CPU_SET_COUNT_MASK)|BIOS_CPU_SET_SOURCE_FIXED);
    }
}
