#include "ffta/unsigned_types.h"
typedef int s32;
typedef void (*ClearBytes)(void *, u32);
extern u32 GetAbilityProperty(u16 ability, u8 selector) __asm__("AbilityProperty");
struct EffectRow { u8 unknown_00; u8 selector; u8 unknown_02[2]; };
extern ClearBytes const gClearMemory;
extern const struct EffectRow data_08553E70[];
typedef char EffectRowSize[(sizeof(struct EffectRow)==4)?1:-1];


/* Rank the original numeric effect categories; names are not inferred. */
u8 RankAiAbilityCategories(const u16 *abilities, u16 count, u8 *order)
    __asm__("CoreRegion30_000C1C38");

u8 RankAiAbilityCategories(const u16 *abilities, u16 count, u8 *order)
{
    u8 histogram[8];
    u16 index, other;
    u16 ability;
    const u8 *effects;
    s32 effect_index;
    s32 category;
    u8 temporary;

    gClearMemory(histogram, 8);
    for (index = 0; index < count; index++) {
        ability = abilities[index];
        if (ability == 0)
            goto category_one;
        if (GetAbilityProperty(ability, 16) == 0)
            goto category_zero;
        effects = (const u8 *)GetAbilityProperty(ability, 9);
        for (effect_index = 0; effect_index <= 2; effect_index++) {
            u32 effect_offset = effects[effect_index] * sizeof(struct EffectRow);
            const struct EffectRow *effect = (const struct EffectRow *)(
                effect_offset + (u32)data_08553E70);

            switch (effect->selector) {
            case 1:
                category = 6;
                goto category_ready;
            case 5:
                category = 4;
                goto category_ready;
            case 12:
            case 18:
            case 19:
            case 20:
            case 22:
            case 24:
            case 29:
            case 30:
            case 35:
            case 37:
            case 41:
            case 42:
            case 43:
            case 44:
            case 45:
            case 46:
            case 48:
            case 49:
            case 50:
            case 51:
            case 65:
            case 67:
            case 69:
            case 71:
            case 72:
            case 80:
                category = 7;
                goto category_ready;
            case 8:
            case 27:
            case 56:
            case 76:
            case 77:
                category = 3;
                goto category_ready;
            case 53:
            case 54:
                category = 5;
                goto category_ready;
            }
        }
        if (GetAbilityProperty(ability, 29) != 0) {
category_one:
            category = 1;
        } else {
            category = 2;
        }
        goto category_ready;
category_zero:
        category = 0;
category_ready:
        /* Preserve the initialized numeric result before the shared zero test. */
        asm("" : "+r"(category));
        if (category != 0)
            histogram[category]++;
    }
    for (index = 0; index <= 7; index++)
        order[index] = index;
    for (index = 0; index <= 6; index++) {
        for (other = index + 1; other <= 7; other++) {
            if (histogram[index] < histogram[other]) {
                temporary = histogram[index];
                histogram[index] = histogram[other];
                histogram[other] = temporary;
                temporary = order[other];
                order[other] = order[index];
                order[index] = temporary;
            }
        }
    }
    for (other = 0; other <= 7; other++)
        if (histogram[other] == 0)
            return (u8)other;
    return 8;
}
