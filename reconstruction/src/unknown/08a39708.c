#include "ffta/types.h"

typedef struct {
    u8 reserved[23];
    u8 field_23;
    u8 field_24;
    u8 field_25;
    u8 field_26;
    u8 reserved_27;
    u16 field_28;
} SpriteContextFields;

void StoreSpriteContextFields(SpriteContextFields *context, u32 field_23,
                              u32 field_24, u32 field_25,
                              u32 field_28, u32 field_26)
    asm("Embedded42_00A39708");

void StoreSpriteContextFields(SpriteContextFields *context, u32 field_23,
                              u32 field_24, u32 field_25,
                              u32 field_28, u32 field_26)
{
    context->field_23 = field_23;
    context->field_24 = field_24;
    context->field_25 = field_25;
    context->field_28 = field_28;
    context->field_26 = field_26;
}
