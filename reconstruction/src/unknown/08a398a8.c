#include "ffta/types.h"

typedef struct {
    u8 reserved[20];
    u8 field_20;
    u8 field_21;
} SpriteContext;

void StoreSpriteContextBytes20And21(SpriteContext *context, u32 first, u32 second)
    asm("Embedded42_00A398A8");

void StoreSpriteContextBytes20And21(SpriteContext *context, u32 first, u32 second)
{
    context->field_20 = first;
    context->field_21 = second;
}
