#include "abi/project/headers-7e3b65c166b768eb-raw/interfaces.h"

/* Three effect slots are tested in order. A rule callback result terminates
 * the search even when it returns zero; only absent/inapplicable slots skip. */
s32 ComputeAbilityTargetRuleValue(BattleUnit *actor, BattleUnit *target,
                                 u16 ability_id, u32 mode)
{
    u16 actor_equipment[2];
    u16 target_equipment[2];
    u8 equipment_class;
    s32 slot;
    EffectDescriptor *descriptor;
    s32 value;
    u32 effect;
    u8 *target_x_address, *target_y_address;
    s32 target_x_snapshot;

    if (RetailCall_0812f0d8(actor, actor_equipment) == 0)
        actor_equipment[0] = 0;
    RetailCall_0812f2a4(ability_id, actor_equipment[0], 0);
    gRuleWorkspace.mode = mode;
    gRuleWorkspace.actor = actor;
    gRuleWorkspace.target = target;
    equipment_class = RetailCall_0812ee98(actor, actor_equipment[0]);
    if ((RetailCall_080ccd50(ability_id, 3) == 1 &&
         (u8)(equipment_class - 13) <= 1) ||
        RetailCall_080ccd50(ability_id, 3) == 3) {
        if ((u8)RetailCall_0812f0e4(target, (s8)target->x, (s8)target->y) &&
            (u16)RetailCall_0812e6a4(target) == 6 &&
            RetailCall_080ccd50(ability_id, 17) == 0)
            return 0;
    }
    for (slot = 0; slot < 3; ++slot) {
        RetailCall_0812f34c(0);
        RetailCall_0812f328((u8)slot);
        if (!(u8)RetailCall_08130fbc())
            continue;
        descriptor = gRuleWorkspace.descriptor;
        if (!(u8)RetailCall_0812f2cc(gRuleWorkspace.actor,
                                   gRuleWorkspace.target, descriptor->effect))
            continue;
        if (!(u8)RetailCall_08133a58(target, descriptor->effect))
            return 0;
        switch (descriptor->effect) {
        case 92:
            if (!gRuleSaveStorage.effect92_enabled)
                return 0;
            break;
        case 7:
            if (!target->field_d6)
                return 0;
            break;
        case 74:
            if (!RetailCall_0812f124(target))
                return 0;
            break;
        case 12: case 19: case 22: case 24: case 27: case 28:
        case 29: case 30: case 35: case 41: case 42: case 43:
        case 45: case 46: case 50: case 51: case 56: case 61:
        case 63: case 71: case 80: case 89:
            if ((u8)RetailCall_080cd8fc(target))
                return 0;
            break;
        }
        switch ((u8)RetailCall_08131474()) {
        case 1: return 100;
        case 3: return RetailCall_0812dab8(actor, target);
        case 8: return RetailCall_0812d398(actor, target, mode);
        case 9: return RetailCall_0812daec(actor, target, descriptor->effect);
        case 31:
            if ((u8)RetailCall_0812c960(target))
                return 0;
            if ((u8)RetailCall_08130868(actor, target))
                return 0;
            /* The two gates join the ordinary value rule. */
        case 10:
            return RetailCall_0812c8dc(actor, target, 2, 0);
        case 11:
            value = (s32)((u32)RetailCall_0812c8dc(actor, target, 2, 0) << 1);
            if (value > 100)
                value = 100;
            return value;
        case 18:
            if (!RetailCall_0812f0cc(target, target_equipment))
                return 0;
        case 12:
            value = RetailCall_0812c8dc(actor, target, 2, 0);
halve_below_hundred:
            /* ASR, including negative odd results; not truncating division. */
            if (value <= 99)
                value >>= 1;
            return value;
        case 13: return RetailCall_0812d388(actor, target);
        case 14: case 15:
            return RetailCall_0812d5f4(actor, target, descriptor->parameter_03,
                                      descriptor->parameter_02);
        case 16: return RetailCall_0812da0c(actor, target, descriptor->effect);
        case 19: return RetailCall_0812d99c(target, (u16)mode);
        case 21:
            effect = descriptor->effect;
            return RetailCall_0812d1dc(actor, target, (s8)actor->x,
                (s8)actor->y, (s8)target->x, (s8)target->y,
                (s8)target->height, effect);
        case 30:
            target_x_address = &target->x;
            target_x_snapshot = (s8)*target_x_address;
            target_y_address = &target->y;
            if (!(RetailCall_0812f0e4(target, target_x_snapshot,
                                     (s8)*target_y_address) << 24)) {
                s32 case_zero = 0;
                /* Original failure return has its own 2-byte clear before the shared return. */
                __asm__("mov %0, #0" : "+l"(case_zero) : : "cc");
                return case_zero;
            }
            effect = descriptor->effect;
            return RetailCall_0812d1dc(actor, target, (s8)actor->x,
                (s8)actor->y, (s8)*target_x_address, (s8)*target_y_address,
                (s8)target->height, effect);
        case 22: return RetailCall_0812d358(actor, target, descriptor->effect);
        case 23: return RetailCall_0812d2f0(actor, target, descriptor->effect);
        case 26:
            effect = descriptor->effect;
            value = RetailCall_0812d1dc(actor, target, (s8)actor->x,
                (s8)actor->y, (s8)target->x, (s8)target->y,
                (s8)target->height, effect);
            goto halve_below_hundred;
        case 27: return RetailCall_0812d7fc(actor, target, 1, 0);
        case 28: return RetailCall_0812d660(actor, target, 1, 0);
        case 29: return RetailCall_0812db5c(actor, target, descriptor->effect);
        }
    }
    return 0;
}
