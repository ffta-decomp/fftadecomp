#include "abi/upstream/shubshub/headers-bad4d0d19d61/ffta.h" /* Imported from https://github.com/shubshub/fftadecomp; commit e1149cf7e771448e8d531abeded13923916237fc; src/080A3848.c; SHA256 a81c4974039faa6fcd5492e3728eafb15119d206c60c3b8642b1dc29f146e25f; upstream contributors; original notices retained; no additional license grant inferred. */

/* Target: complete [0x080A3848, 0x080A39F8), 432 bytes.
 * f0b557464e464546e0b482b0061c00911206120e0192081cf5f770feb0218900
 * 73181a782c215143321c203251180860187801301870002080461b7898455eda
 * 92462c2140464843311c20310918086801224244914600284ad0308a718a019a
 * 8bf0fcfc3068006824f0c6fc0006002808d00098f6f740ff0149087007e00000
 * 14f400020098f6f755ff274a1070002700240120404481462c21404648435246
 * 1518286800682af0fdf9000600280fd130682968026809681c48026041602006
 * 000e8bf00dfd8df055fb0006002805d10120a04007430134022ce2dd072f07d1
 * 2c2140464843311c2031091800200860c846b0229200b01800788045a1db0020
 * 814601218846202292199246371c4c3755465446206800280ad02c372c352c34
 * 012080441ae0000014f40002f0f300020e204146401a2c21021c4a431a480368
 * 281c391c9ef060fc18490a689721890070182c219ef056fc0122914440460d28
 * 02dc49460d29d5ddb0229200b118002008705246106800280dd02c2308780130
 * 08700006000e0d2805d808785843101800680028f2d102b038bc9846a146aa46
 * f0bc01bc00470000bcd43608b8d43608
 */

enum BattleSelectionFilterCount {
    SELECTION_ENTRY_STORAGE_COUNT = 15,
    SELECTION_COMPACT_LIMIT = 14,
    SELECTION_COMPACT_LAST_SLOT = 13,
    SELECTION_EFFECT_SLOT_COUNT = 3,
    SELECTION_ALL_SLOT_FAILURES = 7
};

typedef struct {
    void *unit;
} BattleSelectionActorView;

typedef struct {
    BattleSelectionActorView *object;
    u8 unknown_04[8];
    u16 flags;
    u8 unknown_0e[0x1e];
} BattleSelectionFilterEntry;

typedef struct {
    BattleSelectionActorView *object;
    u8 unknown_04[0x0c];
    u16 first_id;
    u16 second_id;
    u8 unknown_14[0x0c];
    BattleSelectionFilterEntry entries[SELECTION_ENTRY_STORAGE_COUNT];
    u8 unknown_2b4[0x0c];
    u8 count;
} BattleSelectionFilterState;

typedef struct {
    u8 unknown_00[0x84];
    u8 eligible_actor_count;
} BattleSelectionCountState;

typedef void (*BufferCopier)(void *, const void *, u32);
typedef void (*BufferInitializer)(void *, u32);

extern BattleSelectionCountState gBattleSelectionCountState __asm__("g_state_0200F390");
extern void *gBattleActionUnitPair[2] __asm__("data_0200F3F0");
extern BufferCopier const gSelectionEntryCopyCallbacks[] __asm__("data_0836D4BC");
extern BufferInitializer const gSelectionEntryClearCallbacks[] __asm__("g_callbacks_0836D4B8");

extern BattleSelectionActorView *FindContentEntryWithUnitFlag12(void *context) __asm__("func_08099544");
extern void InitializeGlobalBattleActionState(u16 first_id, u16 second_id, u8 mode) __asm__("func_0812F2A4");
extern u8 UnitField27HasBit15(void *object) __asm__("func_080C8240");
extern u8 CountContextEligibleActors(void *context) __asm__("func_0809A740");
extern u8 CountAlternateContextEligibleActors(void *context) __asm__("func_0809A77C");
extern u8 UnitStateEDHasBit6(const void *object) __asm__("func_080CDCEC");
extern void SelectBattleActionEffectSlot(u8 index) __asm__("func_0812F328");
extern u8 TestCurrentBattleEffectPredicate(void) __asm__("func_08130FBC");

static inline void BindBattleActionUnitPair(void *first, void *second)
{
    gBattleActionUnitPair[0] = first;
    gBattleActionUnitPair[1] = second;
}

void FilterAndCompactBattleSelectionEntries(BattleSelectionFilterState *state, void *context, u8 mode) __asm__("func_080A3848");
void FilterAndCompactBattleSelectionEntries(BattleSelectionFilterState *state, void *context, u8 mode)
{
    s32 i;
    s32 j;
    s32 retries;
    u32 mask;

    state->entries[state->count].object = FindContentEntryWithUnitFlag12(context);
    state->count++;

    for (i = 0; i < state->count; i++) {
        if (state->entries[i].object == 0)
            continue;

        InitializeGlobalBattleActionState(state->first_id, state->second_id, mode);
        if (UnitField27HasBit15(state->object->unit))
            gBattleSelectionCountState.eligible_actor_count = CountContextEligibleActors(context);
        else
            gBattleSelectionCountState.eligible_actor_count = CountAlternateContextEligibleActors(context);

        mask = 0;
        for (j = 0; j < SELECTION_EFFECT_SLOT_COUNT; j++) {
            if (!UnitStateEDHasBit6(state->entries[i].object->unit)) {
                BindBattleActionUnitPair(state->object->unit, state->entries[i].object->unit);
                SelectBattleActionEffectSlot(j);
                if (TestCurrentBattleEffectPredicate())
                    break;
            }
            mask |= 1 << j;
        }
        if (mask == SELECTION_ALL_SLOT_FAILURES)
            state->entries[i].object = 0;
    }

    retries = 0;
    i = 1;
    while (i < SELECTION_COMPACT_LIMIT && retries < SELECTION_COMPACT_LIMIT) {
        if (state->entries[i - 1].object != 0) {
            i++;
        } else {
            gSelectionEntryCopyCallbacks[0](&state->entries[i - 1], &state->entries[i],
                             (SELECTION_COMPACT_LIMIT - i) * sizeof(BattleSelectionFilterEntry));
            gSelectionEntryClearCallbacks[0](&state->entries[SELECTION_COMPACT_LAST_SLOT],
                                    sizeof(BattleSelectionFilterEntry));
            retries++;
        }
    }

    for (state->count = 0; state->count < SELECTION_COMPACT_LIMIT; state->count++) {
        if (state->entries[state->count].object == 0)
            break;
    }
}
