#include "ffta/unsigned_types.h"
typedef signed int s32;
extern void *RetailCall_08022840(u32 size);
extern void RetailCall_08022854(void *allocation);
extern u32 CollectSourceAbilityRecords(void *buffer, void *source_unit);
extern u32 FindIncompleteUnitAbility(void *unit, void *buffer, s32 count, s32 *ordinal);




u8 HasIncompleteAbilityFromSourceUnit(void *unit, void *source_unit)
{
    void *records;
    u16 count;
    u16 incomplete;
    s32 ordinal;

    records = RetailCall_08022840(1024);
    count = CollectSourceAbilityRecords(records, source_unit);
    incomplete = FindIncompleteUnitAbility(unit, records, count, &ordinal);
    RetailCall_08022854(records);
    if (incomplete != 0)
        return 1;
    return 0;
}
