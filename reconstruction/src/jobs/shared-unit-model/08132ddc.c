/* Method-local interface declarations from the frozen build. */
#include "ffta/unsigned_types.h"
/* The eight-byte list entry stores name/description IDs, then a halfword
 * ability ID, one-byte type and one-byte AP requirement. Keep word accesses. */
struct AbilityEntry { u32 name_and_description_ids; u32 ability_id_type_and_ap; };
struct UnitAbilityView {
    u8 before_list[6];
    u8 ability_list_id;
    u8 before_count[45];
    u8 ability_count;
};
enum { ABILITY_ID_AND_TYPE_MASK = 0xffffff };
extern const struct AbilityEntry *GetAbilityListEntry(u8 list, u8 index);

u32 FindUnitAbilityIndexByIdAndType(const struct UnitAbilityView *unit,
                                  const struct AbilityEntry *wanted)
    __asm__("FindAbilityEntryFieldMatch");

u32 FindUnitAbilityIndexByIdAndType(const struct UnitAbilityView *unit, const struct AbilityEntry *wanted)
{
    u32 count = unit->ability_count;
    u16 index;
    for (index = 1; index < count; index++) {
        const struct AbilityEntry *entry = GetAbilityListEntry(unit->ability_list_id, index);
        if ((entry->ability_id_type_and_ap & ABILITY_ID_AND_TYPE_MASK) ==
            (wanted->ability_id_type_and_ap & ABILITY_ID_AND_TYPE_MASK))
            return index;
    }
    return 0;
}
