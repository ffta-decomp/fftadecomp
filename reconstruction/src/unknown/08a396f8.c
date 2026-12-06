#include "ffta/types.h"

typedef struct {
    u8 reserved[336];
    u32 word;
} SpriteContext;

u32 ExchangeSpriteContextWord(SpriteContext *context, u32 next)
    asm("Embedded42_00A396F8");

u32 ExchangeSpriteContextWord(SpriteContext *context, u32 next)
{
    u32 previous = context->word;
    context->word = next;
    return previous;
}
