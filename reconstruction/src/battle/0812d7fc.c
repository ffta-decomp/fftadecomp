/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/0812D7FC.c
 * Original SHA-256: f2d3632a1112d2ab10184dfafece06b9839634e7b4c7b1000321cedbbe2b6bff
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
#include "abi/upstream/shubshub/ffta.h"

// 0x0812D7FC..0x0812D99C: 416 bytes, complete target span.
typedef struct {
    u8 unknown_00[0xF6];
    u8 x;
    u8 y;
    u8 direction;
} BattleUnitPositionView;

typedef struct {
    u16 weight;
    u16 rule;
} WeightedRuleEntry;

extern const WeightedRuleEntry gWeightedBattleRules8494[] __asm__("data_083A8494");
extern s32 ComputeBattleRuleComplement(const BattleUnitPositionView *, const BattleUnitPositionView *, s8, s8,
                         s8, s8, s8, s32) __asm__("func_0812D1DC");
extern s32 EvaluatePrimaryEquipmentBattleValue(const BattleUnitPositionView *, const BattleUnitPositionView *, u32, u32) __asm__("func_0812C8DC");
extern s16 NextRandom15(void) __asm__("func_08002804");

static inline s32 compute_rule_complement(const BattleUnitPositionView *source, const BattleUnitPositionView *target, s32 rule)
{
    return ComputeBattleRuleComplement(source, target, (s8)source->x, (s8)source->y,
                         (s8)target->x, (s8)target->y,
                         (s8)target->direction, rule);
}

s32 EvaluateWeightedBattleRule8494WithFallback(const BattleUnitPositionView *source, const BattleUnitPositionView *target, u8 use_average,
                  s16 *rule) __asm__("func_0812D7FC");
s32 EvaluateWeightedBattleRule8494WithFallback(const BattleUnitPositionView *source, const BattleUnitPositionView *target, u8 use_average,
                  s16 *rule)
{
    s32 roll;
    u32 i;

    if (use_average) {
        s32 total;

        total = compute_rule_complement(source, target, 0x16);
        total += compute_rule_complement(source, target, 0x18);
        total += compute_rule_complement(source, target, 0x23);
        total += compute_rule_complement(source, target, 0x1B);
        return total / 4;
    }
    roll = (s16)(NextRandom15() % 101);
    for (i = 0; ; i++) {
        if (i > 3) {
            *rule = -1;
            return EvaluatePrimaryEquipmentBattleValue(source, target, 2, 0);
        }
        roll -= gWeightedBattleRules8494[i].weight;
        if (roll <= 0)
            break;
    }
    *rule = gWeightedBattleRules8494[i].rule;
    return compute_rule_complement(source, target, *rule);
}
