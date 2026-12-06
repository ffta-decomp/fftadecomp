#include "ffta/types.h"

typedef struct {
    u8 reserved[22];
    u8 field_22;
} SpriteContext;

void StoreSpriteContextByte22(SpriteContext *context, u32 value)
    asm("Embedded42_00A39770");

void StoreSpriteContextByte22(SpriteContext *context, u32 value)
{
    context->field_22 = value;
}
