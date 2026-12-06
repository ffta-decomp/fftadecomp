/* Method-local interface declarations from the frozen build. */
#include "jobs/unit_property_access.h"
typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;
extern u32 GetUnitProperty(const void *,u32);
extern u32 DivideUnsignedValues(u32,u32);
extern u32 UnitStateEAHasBit0(const void *);



s32 GetClampedUnitEffectRate(const void *unit)
{
    s32 amount=DivideUnsignedValues(ReadUnitJobBaseEvasion(unit),10);
    if((u8)UnitStateEAHasBit0(unit)) amount+=30;
    if(amount<0) amount=0;
    if(amount>100) amount=100;
    return amount;
}
