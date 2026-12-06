#include "ffta/unsigned_types.h"
extern u32 GatherAbilityEquipmentItems(const u8 *unit, u16 *items);

/* Keep the full producer count, even when a caller uses only its first item. */
u32 CollectBattleAbilityEquipmentItems(const u8 *unit, u16 *items)
{
    return GatherAbilityEquipmentItems(unit, items);
}
