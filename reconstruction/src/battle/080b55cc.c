/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/080B55CC.c
 * Original SHA-256: b2440d59ce5fb38f21a60d0f1cb2ac47216bb4179c1d4f592bf16d14c381f9d7
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
#include "abi/upstream/shubshub/ffta.h"

// Complete target: [0x080B55CC, 0x080B587E), 690 bytes, 322 instructions.
typedef struct {
    u8 unknown_00[0xF6];
    u8 x;
    u8 y;
    u8 direction;
} BattleUnit;

typedef struct {
    BattleUnit *unit;
    u8 unknown_04[4];
    u16 x;
    u8 unknown_0a[2];
    u16 y;
    u8 unknown_0e[0x11];
    u8 direction;
} BattleActor;

typedef struct {
    u16 x;
    s16 direction;
    u16 y;
} SavedPosition;

extern void *GetUnitTaskHandle(u8 first) __asm__("func_0802D72C");
extern void WriteBattleActionEstimate(void *task, u8 mode, s16 value) __asm__("func_0802B8CC");
extern s32 ChooseBattleDisplacementDirection(s8 dx, s8 dy) __asm__("func_0809D6BC");
extern void func_0809920C(BattleActor *actor, u8 selection);
extern void func_0809915C(BattleActor *actor, u8 selection);
extern u16 GetEligibleUnitReactionRule(const BattleUnit *unit) __asm__("func_0812E6A4");
extern u8 UnitField27HasBit15(const BattleUnit *unit) __asm__("func_080C8240");
extern s32 CalculateBattleActionValue(BattleUnit *source, BattleUnit *target, u16 action,
                         u16 equipment, u16 target_rule_id, u16 mode) __asm__("func_08130200");
extern u8 func_0812F0E4(const BattleUnit *unit, s8 column, s8 row);
extern u32 GetAbilityProperty(u16 identifier, u8 field) __asm__("func_080CCD50");
extern s32 CollectBattleUnitEquipmentItems(const void *object, u16 *entries) __asm__("func_0812F0D8");
extern s32 EvaluateBattleTargetGeometry(const BattleUnit *unit, u8 x, u8 y, u8 other_x,
                         u8 other_y, u16 entry, u8 mode) __asm__("func_0812E1A8");
extern s32 CalculateTargetComponentRule(BattleUnit *source, BattleUnit *target, u16 entry,
                         u8 mode, u8 option) __asm__("func_0812EF94");
extern s32 CalculateTargetRuleValue(BattleUnit *source, BattleUnit *target, u16 item,
                         u8 mode, u8 flags) __asm__("func_0812E0BC");

enum { BATTLE_ESTIMATE_NO_SELECTION = 0xFF };

void UpdateBattleActionEstimate(BattleActor *source, BattleActor *target, u16 action,
                                u16 equipment, u8 flags, u8 selection) __asm__("func_080B55CC");

/* The estimate uses temporary unit positions and restores both units afterward.
 * The task payload receives the capped rule byte and the action-value halfword. */
void UpdateBattleActionEstimate(BattleActor *source, BattleActor *target, u16 action,
                                u16 equipment, u8 flags, u8 selection)
{
    SavedPosition saved_source;
    SavedPosition saved_target;
    u16 entry;
    u16 count;
    u16 target_rule_id;
    s32 action_value;
    s32 result;

    if (target == 0 || source == 0) {
        WriteBattleActionEstimate(GetUnitTaskHandle(1), 0, 0);
        return;
    }

    saved_source.x = source->unit->x;
    saved_source.y = source->unit->y;
    saved_source.direction = source->unit->direction;
    saved_target.x = target->unit->x;
    saved_target.y = target->unit->y;
    saved_target.direction = target->unit->direction;

    source->unit->x = source->x >> 5;
    source->unit->y = source->y >> 5;
    source->unit->direction = source->direction;
    target->unit->x = target->x >> 5;
    target->unit->y = target->y >> 5;
    target->unit->direction = target->direction;
    source->unit->direction =
        ChooseBattleDisplacementDirection((s8)(target->unit->x - source->unit->x),
                      (s8)(target->unit->y - source->unit->y));

    if (selection != BATTLE_ESTIMATE_NO_SELECTION) {
        func_0809920C(source, selection);
        func_0809915C(source, selection);
    }

    target_rule_id = GetEligibleUnitReactionRule(target->unit);
    if (target_rule_id == 10)
        target_rule_id = 0;
    if (UnitField27HasBit15(source->unit) == UnitField27HasBit15(target->unit)
        && target_rule_id == 4)
        target_rule_id = 0;

    action_value = CalculateBattleActionValue(source->unit, target->unit, action, equipment,
                           target_rule_id, 2);

    switch (target_rule_id) {
    case 4:
        if (func_0812F0E4(target->unit, target->unit->x, target->unit->y)
            && action != 0 && GetAbilityProperty(action, 0x1B)) {
            result = 0;
            action_value = 0;
        } else {
            result = CalculateTargetRuleValue(source->unit, target->unit, action, 1,
                                   flags);
        }
        break;
    case 7:
        count = CollectBattleUnitEquipmentItems(target->unit, &entry);
        if (count == 0)
            entry = 0;
        if (action == 0
            && (!EvaluateBattleTargetGeometry(target->unit, target->unit->x, target->unit->y,
                               source->unit->x, source->unit->y, entry, 1)
                || !func_0812F0E4(target->unit, target->unit->x,
                                  target->unit->y))) {
            result = CalculateTargetComponentRule(source->unit, target->unit, entry, 1,
                                   action);
            break;
        }
        /* fallthrough */
    default:
        result = CalculateTargetRuleValue(source->unit, target->unit, action, 1, flags);
        break;
    }

    if (result > 100)
        result = 100;
    WriteBattleActionEstimate(GetUnitTaskHandle(1), result, action_value);

    if (selection != BATTLE_ESTIMATE_NO_SELECTION)
        func_0809915C(source, selection);

    source->unit->x = saved_source.x;
    source->unit->y = saved_source.y;
    source->unit->direction = saved_source.direction;
    target->unit->x = saved_target.x;
    target->unit->y = saved_target.y;
    target->unit->direction = saved_target.direction;
}
