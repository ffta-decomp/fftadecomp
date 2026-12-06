/* Method-local interface declarations from the frozen build. */
#include "ffta/unsigned_types.h"
extern u32 EvaluatePrimaryEquipmentBattleValue(const u8 *,const u8 *,u8,u32) __asm__("CoreRule_0812C8DC");
extern u32 ComputeAbilityTargetRuleValue(const u8 *,const u8 *,u16,u32) __asm__("CoreRule_0812DBA8");
extern u32 UnitStateEAHasBit1(const u8 *) __asm__("UnitCheck_080CDA64");


u32 CalculateTargetRuleValue(const u8 *source, const u8 *target, u16 ability_id, u8 choice, u32 argument)
{
    u32 value;
    if (!ability_id)
        value = EvaluatePrimaryEquipmentBattleValue(source,target,choice,0);
    else
        value = ComputeAbilityTargetRuleValue(source,target,ability_id,argument);
    if (value != 0 && (u8)UnitStateEAHasBit1(target))
        value = 100;
    return value;
}
