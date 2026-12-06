#define ADDRESS_0836D4B8 0x0836d4b8

#include "ffta/unsigned_types.h"

typedef void (*ClearAiCandidateBytes)(void *, u32);
extern void *AllocateAiCandidateBytes(u32 byte_count);
extern void PrepareAiAbilityCandidates(u8 *output, void *source_context);
extern u32 CollectAiAbilityCategories(u8 *ability_ids, u16 count, u8 *category_flags);

/* Bind existing implementations; no helper body or instruction island. */


u8 *CreateAiAbilityCandidateContext(void *source_context)
    __asm__("CoreRegion30_000C47A8");

u8 *CreateAiAbilityCandidateContext(void *source_context)
{
    u8 *output = AllocateAiCandidateBytes(0x5684);
    (*(ClearAiCandidateBytes *)ADDRESS_0836D4B8)(output, 0x5684);
    PrepareAiAbilityCandidates(output, source_context);
    /* Preparation owns the count and candidate array; reload after its call. */
    output[0x527e] = CollectAiAbilityCategories(output + 8,
                                               *(u16 *)(output + 0x58),
                                               output + 0x5276);
    return output;
}
