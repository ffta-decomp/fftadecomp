/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ece7856b4816550174d46a7e6e9b246a5a70a54c
 * Original file: src/0812F690.c
 * Original SHA-256: 1aa8d346a9798fd6fbd9483efbba4c054ab62a20915ddf660811f3a66e1d9814
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred. Local verification recorded in data/upstream-imports.json.
 */
#include "abi/interfaces/08001fec_bindings.h"
#include "items/stat_properties.h"

typedef struct Unit Unit;
extern u32 GetAbilityProperty(u16 ability_id, u8 field) __asm__("func_080CCD50");
extern s32 SumUnitEquippedItemProperty(const Unit *unit, u16 initial_item_id, u32 field) __asm__("func_0812F5E0");

/* The branch establishes which item stat to use, not a broader ability kind. */
static inline u8 uses_magic_power(u16 ability_id)
{
    if (ability_id == 0 || GetAbilityProperty(ability_id, 29))
        return 0;
    return 1;
}

/* Complete [0x0812F690, 0x0812F6DE): 78 bytes, 37 instructions. */
s16 AddEquipmentAttackToAbilityValue(const Unit *unit, u16 ability_id,
                                     u16 initial_item_id, s16 value) __asm__("func_0812F690");
s16 AddEquipmentAttackToAbilityValue(const Unit *unit, u16 ability_id,
                                     u16 initial_item_id, s16 value)
{
    if (uses_magic_power(ability_id) != 0)
        value += SumUnitEquippedItemProperty(unit, initial_item_id, ITEM_STAT_MAGIC_POWER);
    else
        value += SumUnitEquippedItemProperty(unit, initial_item_id, ITEM_STAT_WEAPON_ATTACK);
    return value;
}
