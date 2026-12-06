#include "abi/upstream/shubshub/headers-abf21d825bd8-a36df498/ffta.h" /* Imported from https://github.com/shubshub/fftadecomp, commit a36df49823c136dff16ff4dca748caa6d83a113d; src/080C2314.c; SHA256 8b3840efdc8bae889f09f4d5676b52d3ac6c5e350420c07ea627f209f91ac1d1; original notices retained. */

typedef struct {
    u8 unknown_00;
    u8 kind;
} ActionRecord;

typedef struct {
    void *source;
    void *target;
    u8 unknown_08[0x1E];
    u16 flags;
    u8 unknown_28[8];
    const ActionRecord *record;
} ActionState;

extern ActionState gBattleEffectSummaryState __asm__("data_0200F3F0");
extern s32 CalculateTargetRuleValue(const void *source, const void *target, u16 item,
                         u8 mode, u32 flags) __asm__("func_0812E0BC");
extern s32 EvaluateBattleActionEffectValue(void *source, void *target, u16 action,
                         u16 equipment, u16 attribute, u16 mode) __asm__("func_08130200");
extern u8 UnitField19IsZero(const void *object) __asm__("func_080C8280");
extern s32 ReadUnitField(const void *object, u32 selector) __asm__("func_080C7EA4");
extern u32 GetAbilityProperty(u16 index, u8 selector) __asm__("func_080CCD50");
extern void InitializeGlobalBattleActionState(u16 first, u16 second, u8 kind) __asm__("func_0812F2A4");
extern void SelectBattleActionEffectSlot(u8 index) __asm__("func_0812F328");
extern void SetBattleEffectSubject(u32 value) __asm__("func_0812F34C");
extern u8 ClassifyCurrentBattleAction(void) __asm__("func_0812F358");
extern void MarkBattleRowPass(s32 index) __asm__("func_0812F39C");
extern u8 TestCurrentBattleEffectPredicate(void) __asm__("func_08130FBC");
extern u8 EvaluateBattleEffectResolutionRate(void) __asm__("func_08131378");
extern s32 EvaluateBattleEffectValue(void) __asm__("func_08131B20");
extern s32 ReadCurrentEffectClassification(void) __asm__("func_08133988");

/* Complete [0x080C2314, 0x080C2616): 770 bytes, 385 instructions,
 * including the six-entry jump table at 0x080C24F8.
 *
 * chance holds a hit chance: first the one CalculateTargetRuleValue returns for the
 * whole action, then, inside the loop, the one EvaluateBattleEffectResolutionRate returns for
 * each of the action's three effects (both return 100 for the same target
 * test).  The ROM keeps the two in one register, r6.
 */
enum BattleEffectSummaryUnitField {
    SUMMARY_UNIT_CURRENT_HP = 19,
    SUMMARY_UNIT_MAX_HP = 20
};

u8 SummarizeBattleActionEffects(void *source, void *target, u16 action, u16 equipment,
                                u16 *kinds, s16 *total, s16 *raw, u8 *flags,
                                u16 mode) __asm__("func_080C2314");
u8 SummarizeBattleActionEffects(void *source, void *target, u16 action, u16 equipment,
                                u16 *kinds, s16 *total, s16 *raw, u8 *flags, u16 mode)
{
    ActionState *state;
    s32 count;
    s16 base_chance;
    s16 chance;
    s16 value;
    s32 remaining;
    s32 index;
    u8 kind_mode;
    s16 amount;

    *total = 0;
    *raw = 0;
    chance = CalculateTargetRuleValue(source, target, action, 1, mode);
    value = EvaluateBattleActionEffectValue(source, target, action, equipment, 0, 2);
    base_chance = chance;
    if (chance == 0)
        chance = 1;
    state = &gBattleEffectSummaryState;

    if (action == 0) {
        if (target == source || UnitField19IsZero(target))
            return 0;
        *raw = value;
        remaining = ReadUnitField(target, SUMMARY_UNIT_CURRENT_HP);
        remaining -= value;
        /* BUG: value is damage when positive and healing when negative
         * (the element-absorb arm of func_0812FE38 negates it, 0x0813004A).
         * An attack the target absorbs for more than its missing HP
         * (selector 0x14 max HP minus selector 0x13 HP) is clamped to
         * +(max - hp) at 0x080C23AE-0x080C23C4, the size of the heal with
         * the sign of damage, so it is reported as damage: kind 0x15 and a
         * positive total.  docs/bugs/080C2314/ has the case. */
        if ((u32)remaining > (u32)ReadUnitField(target, SUMMARY_UNIT_MAX_HP))
#ifdef BUGFIX
            value = ReadUnitField(target, SUMMARY_UNIT_CURRENT_HP) - ReadUnitField(target, SUMMARY_UNIT_MAX_HP);
#else
            value = ReadUnitField(target, SUMMARY_UNIT_MAX_HP) - ReadUnitField(target, SUMMARY_UNIT_CURRENT_HP);
#endif
        if (remaining < 0)
            value = ReadUnitField(target, SUMMARY_UNIT_CURRENT_HP);
        if (value == 0)
            return 0;
        if (value > 0) {
            *kinds = 0x15;
            value += chance;
            *raw += chance;
        } else {
            *kinds = 0x26;
            value -= chance;
            *raw -= chance;
        }
        *total = value;
        return 1;
    }

    if ((GetAbilityProperty(action, 11) == 0 && source == target)
        || (action == 0x109 && source != target))
        return 0;

    InitializeGlobalBattleActionState(action, equipment, 0);
    state->source = source;
    state->target = target;
    kind_mode = 0;
    state->flags |= 0x10;
    count = 0;
    for (index = 0; index < 3; index++) {
        SelectBattleActionEffectSlot(index);
        SetBattleEffectSubject(0);
        if (!TestCurrentBattleEffectPredicate())
            continue;
        chance = EvaluateBattleEffectResolutionRate();
        value = EvaluateBattleEffectValue();
        if (chance <= 3)
            chance = 1;
        *raw += value;
        MarkBattleRowPass(index);
        SetBattleEffectSubject((u32)target);
        kinds[count] = state->record->kind;
        amount = chance;
        if (ReadCurrentEffectClassification() < 0)
            amount = -chance;
        /* Cases 3 to 6 have separate, identical bodies: the ROM dispatches
         * them through the jump table (0x080C24F8, entries 3 to 6 all
         * 0x080C2554), where one label for all four compiles to a range
         * test instead; cross-jumping leaves one copy at 0x080C2554. */
        switch (ClassifyCurrentBattleAction()) {
        case 1:
            if (value < 0) {
                amount = -chance;
                kinds[count] = 0x26;
            }
            if (value > 0) {
                kinds[count] = 0x15;
                amount = chance;
            }
            break;
        case 2:
            if (value < 0) {
                kinds[count] = 9;
                amount = -chance;
            }
            if (value > 0) {
                kinds[count] = 8;
                amount = chance;
            }
            break;
        case 3:
            if (value < 0)
                amount = -chance;
            if (value > 0)
                amount = chance;
            break;
        case 4:
            if (value < 0)
                amount = -chance;
            if (value > 0)
                amount = chance;
            break;
        case 5:
            if (value < 0)
                amount = -chance;
            if (value > 0)
                amount = chance;
            break;
        case 6:
            if (value < 0)
                amount = -chance;
            if (value > 0)
                amount = chance;
            break;
        default:
            value = 0;
            if (ReadCurrentEffectClassification() > 0)
                kind_mode = ReadCurrentEffectClassification();
            break;
        }
        *total += value + amount;
        *raw += amount;
        if (chance != 0)
            count++;
    }

    if (kind_mode && *total < 0)
        *flags |= 1;
    if (base_chance == 0 && *total <= 0)
        count = 0;
    if (action == 0x146) {
        *total = 100;
        *raw = 100;
        if (count == 0) {
            *kinds = 0x51;
            count = 1;
        }
    }
    return count;
}
