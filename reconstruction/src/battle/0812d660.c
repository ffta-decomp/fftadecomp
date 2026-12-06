#include "abi/upstream/shubshub/headers-bad4d0d19d61/ffta.h" /* Imported from https://github.com/shubshub/fftadecomp; commit e1149cf7e771448e8d531abeded13923916237fc; src/0812D660.c; SHA256 3f8f5f29f9ac0074f2c1fa7e7abe054deed1f16274ea0a8be7104e453a1a048a; upstream contributors; original notices retained; no additional license grant inferred. */

/* Complete 0x0812D660..0x0812D7FC: 412 bytes, 195 instructions and two
 * literal words (0x0812D7A0, 0x0812D7F8).
 * f0b557464e464546e0b486b0071c0e1c1c1c1206002a00d176e01621f630049000228256f723db199a461b781b061b16f624a419a146002020560090f720801980460078000600160190351cf8350020285602900391381c311cfff78ffd05901821049b00229a5654460023e3564c4600202056009044460020205601900020285602900391381c311cfff777fd05990c183321049b00229a56504600780006001684464b4600201856009043460020185601900020285602900391381c311c6346fff75bfd2418132104980022825653461b781b061b169a464b4600201856009043460020185601900020285602900391381c311c5346fff740fd2018002800da033080103fe0d5f64cf800040014652115f0edf800040214002308490888121a3d1cf635f720c0198046f62080198146f72080198246f8208019844607e084843a0801331448990009180888121a002af7dc488820800023e15e0022aa5644460023e3564c46002020560090544600202056019064460020205602900391381c311cfff7fafc06b038bc9846a146aa46f0bc02bc084784843a08
 */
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

extern const WeightedRuleEntry gWeightedBattleRules8484[] __asm__("data_083A8484");
extern s32 ComputeBattleRuleComplement(const BattleUnitPositionView *, const BattleUnitPositionView *, s8, s8,
                         s8, s8, s8, s32) __asm__("func_0812D1DC");
extern u32 NextRandom15(void) __asm__("func_08002804");

/* The same helper as src/0812D7FC.c. */
static inline s32 compute_rule_complement(const BattleUnitPositionView *source, const BattleUnitPositionView *target, s32 rule)
{
    return ComputeBattleRuleComplement(source, target, (s8)source->x, (s8)source->y,
                         (s8)target->x, (s8)target->y,
                         (s8)target->direction, rule);
}

s32 EvaluateWeightedBattleRule8484(const BattleUnitPositionView *source, const BattleUnitPositionView *target, u8 use_average,
                  s16 *rule) __asm__("func_0812D660");
s32 EvaluateWeightedBattleRule8484(const BattleUnitPositionView *source, const BattleUnitPositionView *target, u8 use_average,
                  s16 *rule)
{
    s32 roll;
    u32 i;

    if (use_average) {
        s32 total;

        total = compute_rule_complement(source, target, 0x16);
        total += compute_rule_complement(source, target, 0x18);
        total += compute_rule_complement(source, target, 0x33);
        total += compute_rule_complement(source, target, 0x13);
        return total / 4;
    }
    roll = (s16)NextRandom15() % 101;
    for (i = 0; ; i++) {
        roll -= gWeightedBattleRules8484[i].weight;
        if (roll <= 0) {
            *rule = gWeightedBattleRules8484[i].rule;
            break;
        }
    }
    return compute_rule_complement(source, target, *rule);
}
