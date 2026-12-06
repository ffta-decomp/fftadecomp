#include "abi/battle/modified_battle_amount.h"

s16 CalculateModifiedBattleAmount(void *actor, void *target, s32 modifier)
{
    u16 items[2];
    s32 amount;
    u32 factor;
    u32 modifier_factor;
    u16 item;
    u8 scale_mode;
    if ((u8)CheckBattleAmountSuppression(actor, target) != 0)
        return 0;
    amount = 0;
    /* R4 carries the initial zero arguments, then the returned amount. */
    /* The original provides four output bytes; no larger natural domain is asserted. */
    ReadUnitEquipmentItems(actor, items);
    /* The amount working value is replaced only by this calculation. */
    item = items[0];
    scale_mode = 2;
    /* Original materializes the real mode before the first stack-argument store. */
    amount = CalculateBattleActionAmount(actor, target, 0, item, amount, scale_mode, amount);
    if (modifier != 0)
        factor = (ReadUnitField(actor, 38) << 2) + 10;
    else
        factor = 10;
    modifier_factor = (u32)modifier + 100;
    factor *= (u32)amount;
    amount = factor * modifier_factor;
    amount = DivideSignedValues(amount, 1000);
    if (amount > 999)
        amount = 999;
    if (amount < -999)
        amount = -999;
    return (s16)amount;
}
