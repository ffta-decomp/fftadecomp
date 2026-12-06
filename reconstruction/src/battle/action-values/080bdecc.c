/* Source reuse: shubshub/fftadecomp aac1e1343862fc1cfc96148120ca2c6e1336334b, src/080BDECC.c.
 * No independent-authorship claim or additional license grant; original notices retained. */
/* Upstream reuse/adaptation: https://github.com/shubshub/fftadecomp
 * aac1e1343862fc1cfc96148120ca2c6e1336334b, src/080BDECC.c
 * Git blob 332aa9fa730f778f84f6755800180a5e037c3026.
 * Body unchanged; original export-name-only adaptation.
 */
#include "abi/upstream/shubshub/headers-abf21d825bd8-aac1e134/ffta.h"

struct BattleUnit {
    void *actor;
};

extern u8 CheckActionTargetEligibility(void *source, void *target, u16 action) __asm__("func_080C48A4");
extern s32 CalculateTargetRuleValue(const void *source, const void *target, u16 action, u8 mode, u32 parameter) __asm__("func_0812E0BC");
extern s32 CollectBattleUnitEquipmentItems(const void *unit, u16 *entries) __asm__("func_0812F0D8");
extern s32 CalculateBattleActionValue(void *source, void *target, u16 action, u16 equipment, u16 attribute, u16 mode) __asm__("func_08130200");

/* Complete [0x080BDECC, 0x080BDF9A), 206 bytes. */
s16 CalculateEquipmentActionScore(struct BattleUnit *source, struct BattleUnit *target,
                  u16 action, u16 parameter) __asm__("CoreRegion30_000BDECC");

/* Position evaluators use the sign of this equipment total plus rule adjustment.
 * Keep the s16 accumulation and the sign-dependent adjustment unchanged. */
s16 CalculateEquipmentActionScore(struct BattleUnit *source, struct BattleUnit *target,
                  u16 action, u16 parameter)
{
    s16 total = 0;
    s16 adjustment;
    u16 equipment[2];
    s16 count, i;

    if (!CheckActionTargetEligibility(source->actor, target->actor, action))
        return 0;

    adjustment = CalculateTargetRuleValue(source->actor, target->actor, action, 1, parameter);
    count = CollectBattleUnitEquipmentItems(source->actor, equipment);
    if (count == 0) {
        equipment[0] = 0;
        count = 1;
    }
    if (action == 0)
        count = 1;

    for (i = 0; i < count; i++)
        total += CalculateBattleActionValue(source->actor, target->actor, action, equipment[i], 0, 2);

    if (total < 0)
        adjustment = -adjustment;
    return total + adjustment;
}
