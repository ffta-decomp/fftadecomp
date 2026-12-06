#include "ffta/types.h"

typedef struct {
    u8 reserved[340];
    u32 previous_word;
    u32 next_word;
} SpriteContext;

u32 StoreSpriteContextWord(SpriteContext *context, u32 word)
    asm("Embedded42_00A39720");

u32 StoreSpriteContextWord(SpriteContext *context, u32 word)
{
    context->next_word = word;
    return context->previous_word;
}
