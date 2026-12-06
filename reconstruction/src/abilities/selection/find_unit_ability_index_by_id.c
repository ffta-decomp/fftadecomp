/* Method-local interface declarations from the frozen build. */
#include "ffta/unsigned_types.h"
typedef signed int s32;
struct AbilityListEntryView {
    u8 prefix[4];
    u16 ability_id;
    u8 ability_type;
    u8 ap_requirement;
};
extern u32 ReadUnitField(const u8 *unit, u8 selector);
extern const struct AbilityListEntryView *GetAbilityListEntry(u8 list, u8 index);


/* The unit's current entry limit is reloaded after each helper pair. */
u16 FindUnitAbilityValueIndex(const u8 *unit, u16 ability_id)
{
    s32 index = 1;

    while (index < unit[52]) {
        u8 list = (u8)ReadUnitField(unit, 3);
        const struct AbilityListEntryView *entry = GetAbilityListEntry(list, (u8)index);
        if (entry->ability_id == ability_id)
            return index;
        ++index;
    }
    return 0xffff;
}
