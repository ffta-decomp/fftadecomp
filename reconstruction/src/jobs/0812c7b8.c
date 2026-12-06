#include "jobs/unit_property_access.h"
typedef unsigned char u8;
typedef unsigned int u32;
typedef int s32;
extern u32 ReadPolicyProperty(const u8 *unit, u8 selector);
extern u8 TestUnitE90(const void *unit);
extern u32 SumEquipmentProperty(const u8 *unit, u32 selector);




/* Keep full-word addition before signed clamping; no narrowing. */
u32 ClampUnitProperty32WithEquipment15(const u8 *unit) __asm__("CoreRegion_0012C7B8");
u32 ClampUnitProperty32WithEquipment15(const u8 *unit)
{
    u32 evasion = ReadPolicyProperty(unit, JOB_PROPERTY_BASE_EVASION);
    if ((u8)TestUnitE90(unit) == 0)
        evasion += SumEquipmentProperty(unit, 15);
    if ((s32)evasion < 0)
        return 0;
    if ((s32)evasion > 100)
        return 100;
    return evasion;
}
