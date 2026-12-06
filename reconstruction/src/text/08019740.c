#include "ffta/unsigned_types.h"

typedef struct {
    u8 fields_00_0d[14];
    volatile u16 field_0e;
} TextRecordContext;

extern volatile TextRecordContext TextRecordHalfwordContext
    __asm__("g_state_020020D0");
#define TEXT_RECORD_CONTEXT (&TextRecordHalfwordContext)

extern void WriteZeroPaddedHalfwordTextVoidNarrowValueView(u8 *output, u16 value, u32 field_width)
    __asm__("WriteHalfwordTextWithMode");

/* This caller retains void/U16-value ABI; producer061 returns U16 length. */
u32 WriteContextHalfwordWithThreeDigitWidth(u8 *output)
    __asm__("WriteSelectedRecordHalfword14WithMode3");

u32 WriteContextHalfwordWithThreeDigitWidth(u8 *output)
{
    u16 value = TEXT_RECORD_CONTEXT->field_0e;

    WriteZeroPaddedHalfwordTextVoidNarrowValueView(output, value, 3);
    return 0;
}
