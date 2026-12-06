/* Method-local interface declarations from the frozen build. */
#include "ffta/unsigned_types.h"
enum { UNIT_CURRENT_HP_SELECTOR = 19, UNIT_MAX_HP_SELECTOR = 20 };
extern u32 ReadUnitField(const u8 *,u32) __asm__("RetailCall_080c7ea4");
extern u32 CompilerUnsignedDivide(u32,u32) __asm__("RetailCall_08142ab0");
extern u32 RetailCall_08133f70(u32,const u8 *,u32);


u32 CollectHealthGatedAbilityGroups(u32 output_address,const u8 *unit)
{
    u16 count=0;
    u32 current=ReadUnitField(unit,UNIT_CURRENT_HP_SELECTOR);
    u32 maximum=ReadUnitField(unit,UNIT_MAX_HP_SELECTOR);
    if (CompilerUnsignedDivide(100*current,maximum)<=25)
        count=RetailCall_08133f70(output_address,unit,3);
    count+=RetailCall_08133f70(count*2+output_address,unit,2);
    count+=RetailCall_08133f70(count*2+output_address,unit,1);
    return count;
}
