#include "abi/upstream/shubshub/headers-bad4d0d19d61/ffta.h" /* Imported from https://github.com/shubshub/fftadecomp; commit e1149cf7e771448e8d531abeded13923916237fc; src/081342CC.c; SHA256 9998a58b4271907c52e8ca12f3dd65d878460530caa9d0b6e57546e344635e78; upstream contributors; original notices retained; no additional license grant inferred. */

/* Target: complete [0x081342CC, 0x081343C8), 252 bytes, 112 instructions,
 * including the gCopiedStatusEffectState and gCopiedStatusGlobalView literals.
 * The two eight-byte bit sets are copied and cleared as two words and tested
 * a byte at a time. */
typedef union {
    u8 bytes[8];
    u32 words[2];
} CopiedUnitStatusBits;

typedef struct {
    u8 unknown_00[0xE8];
    CopiedUnitStatusBits bits;
} CopiedStatusUnitView;

typedef struct {
    const void *source;
    const CopiedStatusUnitView *target;
    u8 unknown_08[8];
    CopiedUnitStatusBits bits;
    u16 value_18;
    u8 unknown_1A[12];
    u16 flags;
} CopiedStatusEffectState;

typedef struct {
    u8 unknown_00[0x60];
    CopiedStatusEffectState action;
} CopiedStatusGlobalView;

extern CopiedStatusEffectState gCopiedStatusEffectState __asm__("data_0200F3F0");
extern CopiedStatusGlobalView gCopiedStatusGlobalView __asm__("g_state_0200F390");
extern void InitializeGlobalBattleActionState(u16 action, u16 equipment, u8 kind) __asm__("func_0812F2A4");
extern void SelectBattleActionEffectSlot(u8 index) __asm__("func_0812F328");
extern u8 TestCurrentBattleEffectPredicate(void) __asm__("func_08130FBC");
extern void SetBattleEffectSubject(const CopiedStatusUnitView *target) __asm__("func_0812F34C");
extern void MarkBattleRowPass(s32 index) __asm__("func_0812F39C");
extern s32 EvaluateBattleEffectValue(void) __asm__("func_08131B20");
extern u8 ClassifyCurrentBattleAction(void) __asm__("func_0812F358");
extern void ApplyBattleEffectDescriptor(void) __asm__("func_0813388C");

static inline u8 TestCopiedUnitStatusBit(const u8 *bits, s32 index)
{
    s32 byte_index = index >> 3;
    s32 bit_index = index & 7;

    return (bits[byte_index] >> bit_index) & 1;
}

u8 EvaluateCopiedUnitStatus(const void *source, const CopiedStatusUnitView *target, u16 action,
                 u16 equipment, s32 bit, u8 require_set) __asm__("func_081342CC");
u8 EvaluateCopiedUnitStatus(const void *source, const CopiedStatusUnitView *target, u16 action,
                 u16 equipment, s32 bit, u8 require_set)
{
    CopiedStatusEffectState *state;
    s32 index;

    if (action == 0)
        return 1;
    if (require_set && !TestCopiedUnitStatusBit(target->bits.bytes, bit))
        return 0;

    InitializeGlobalBattleActionState(action, equipment, 0);
    gCopiedStatusEffectState.flags |= 0x10;
    gCopiedStatusEffectState.source = source;
    gCopiedStatusEffectState.target = target;

    for (index = 0; index < 3; index++) {
        SelectBattleActionEffectSlot(index);
        if (TestCurrentBattleEffectPredicate()) {
            SetBattleEffectSubject(target);
            MarkBattleRowPass(index);
            if (!EvaluateBattleEffectValue() && !ClassifyCurrentBattleAction()) {
                gCopiedStatusGlobalView.action.bits.words[0] = 0;
                gCopiedStatusGlobalView.action.bits.words[1] = 0;
                if (!require_set) {
                    state = &gCopiedStatusGlobalView.action;
                    state->value_18 = 0;
                    ApplyBattleEffectDescriptor();
                    if (TestCopiedUnitStatusBit(gCopiedStatusEffectState.bits.bytes, bit))
                        return 1;
                } else {
                    gCopiedStatusGlobalView.action.bits.words[0] = target->bits.words[0];
                    gCopiedStatusGlobalView.action.bits.words[1] = target->bits.words[1];
                    state = &gCopiedStatusGlobalView.action;
                    state->value_18 = 0;
                    ApplyBattleEffectDescriptor();
                    if (!TestCopiedUnitStatusBit(gCopiedStatusEffectState.bits.bytes, bit))
                        return 1;
                }
            }
        }
    }
    return 0;
}
