/* Method-local interface declarations from the frozen build. */
#include "items/property_access.h"
#include "ffta/unsigned_types.h"
extern u32 GetItemProperty(u16 item_id, u8 property);
extern u32 GetEligibleUnitReactionRule(const u8 *unit) __asm__("BattleDependency_0012E6A4");



u32 UnitItemClassPassesRule(const u8 *unit, u16 item_id, u8 allow_class7)
{
    u32 reaction_rule = (u16)GetEligibleUnitReactionRule(unit);
    if (reaction_rule == 7 && !allow_class7)
        reaction_rule = 0;
    if (reaction_rule != 7 && reaction_rule != 5) {
        if (reaction_rule != 6 || ReadItemEquipmentCategory(item_id) - 13u > 1u)
            return 0;
    }
    return 1;
}
