#include "ffta/unsigned_types.h"
typedef signed char s8;
typedef signed int s32;
struct UnitPositionView { u8 unknown00[246]; s8 x; s8 y; s8 component_f8; };
extern u32 CollectBattleUnitEquipmentItems(const struct UnitPositionView *,u16 *) __asm__("RetailCall_0812f0d8");
extern u32 ComputePositionedAvoidanceComplement(const struct UnitPositionView *,const struct UnitPositionView *,u32,s32,s32,s32,s32,s32,u32,u32) __asm__("RetailCall_0812c7f4");
extern u32 UnitStateEAHasBit1(const struct UnitPositionView *) __asm__("RetailCall_080cda64");


u32 EvaluatePrimaryEquipmentBattleValue(const struct UnitPositionView *source,const struct UnitPositionView *target,u8 choice) __asm__("CoreContinuation_0012C8DC");
u32 EvaluatePrimaryEquipmentBattleValue(const struct UnitPositionView *source,const struct UnitPositionView *target,u8 choice)
{
    u16 item_ids[2];
    u32 value;
    u32 selected_item;
    register u32 choice_flag __asm__("r2");
    u32 enabled;
    CollectBattleUnitEquipmentItems(source,item_ids);
    selected_item=item_ids[0];
    /* Consume the initialized equipment snapshot before forming the choice flag. */
    asm("" : "+r"(selected_item));
    choice_flag=0;
    if (choice==1) choice_flag=1;
    /* The initialized choice flag is consumed as outgoing stack argument eight. */
    asm("" : "+r"(choice_flag));
    enabled=1;
    value=ComputePositionedAvoidanceComplement(source,target,selected_item,source->x,source->y,target->x,target->y,target->component_f8,choice_flag,enabled);
    if (value != 0 && (u8)UnitStateEAHasBit1(target))
        value=100;
    return value;
}
