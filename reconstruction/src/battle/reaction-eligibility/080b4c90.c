#include "abi/upstream/shubshub/headers-bad4d0d19d61/ffta.h" /* Imported from https://github.com/shubshub/fftadecomp; commit e1149cf7e771448e8d531abeded13923916237fc; src/080B4C90.c; SHA256 1dc25e6e278efc0ba1160269561198e50df3516ee879fd851dceb4e533ea785b; upstream contributors; original notices retained; no additional license grant inferred. */

typedef struct {
    u8 predicate_id;
    u8 unknown_01[3];
} BattleEffectPredicateView;

typedef struct {
    void *context;
    void *object;
    u8 unknown_08[0x1E];
    u16 flags;
} BattleActionSelectionContext;

typedef struct {
    u8 unknown_00[0x60];
    BattleActionSelectionContext selection;
} BattleActionSelectionGlobals;

extern const BattleEffectPredicateView gBattleEffectPredicateRecords[] __asm__("data_08553E70");
extern BattleActionSelectionGlobals gBattleActionSelectionGlobals __asm__("g_state_0200F390");
extern u32 GetAbilityProperty(u16 index, u8 selector) __asm__("func_080CCD50");
extern u8 UnitField27HasBit12(const void *object) __asm__("func_080C8298");
extern u8 BattleUnitPassesTurnStateGate(const void *unit) __asm__("func_0812E470");
extern void InitializeGlobalBattleActionState(u16 first, u16 second, u8 kind) __asm__("func_0812F2A4");
extern u8 UnitField27HasBit15(void *data) __asm__("func_080C8240");
extern void SetBattleEffectSubject(u32 value) __asm__("func_0812F34C");
extern void SelectBattleActionEffectSlot(u8 index) __asm__("func_0812F328");
extern u8 TestCurrentBattleEffectPredicate(void) __asm__("func_08130FBC");

/* Complete target: [0x080B4C90, 0x080B4D6E), 222 bytes, 98 instructions,
 * including the two literal pools. */
u8 TestBattleActionTargetEligibility(void *context, void *object, u16 identifier, u16 value) __asm__("func_080B4C90");
u8 TestBattleActionTargetEligibility(void *context, void *object, u16 identifier, u16 value)
{
    if (identifier != 0) {
        u8 required = 1;
        const u8 *entry = (const u8 *)GetAbilityProperty(identifier, 9);
        s32 i;

        for (i = 0; i < 3; i++) {
            if (gBattleEffectPredicateRecords[entry[i]].predicate_id == 0x1C) {
                required = 0;
            }
        }
        if (required && UnitField27HasBit12(object)) {
            return 0;
        }
    } else if (UnitField27HasBit12(object)) {
        return 0;
    }
    if (identifier == 0) {
        if (!BattleUnitPassesTurnStateGate(object)) {
            return 0;
        }
    } else {
        u32 found;
        s8 i;

        InitializeGlobalBattleActionState(identifier, value, 0);
        gBattleActionSelectionGlobals.selection.flags = UnitField27HasBit15(object) ? 0x80 : 0;
        found = 0;
        for (i = 0; i < 3; i++) {
            BattleActionSelectionContext *state = &gBattleActionSelectionGlobals.selection;

            state->context = context;
            state->object = object;
            SetBattleEffectSubject(0);
            SelectBattleActionEffectSlot((u8)i);
            if (TestCurrentBattleEffectPredicate()) {
                found = 1;
            }
        }
        if (!found) {
            return 0;
        }
    }
    return 1;
}
