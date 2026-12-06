/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/080A89D8.c
 * Original SHA-256: 93bbb97d31eefe65e8788f09d424e28541505dba685d4357ddfdce6304b36bc1
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
#include "abi/upstream/shubshub/ffta.h"

typedef struct {
    u8 unknown_00[12];
} Entry080A89D8;

typedef struct {
    Entry080A89D8 entries[16];
    u8 unknown_c0;
    u8 count;
} State080A89D8;

extern State080A89D8 gBattleSelectionResults __asm__("data_0200F8C0");
extern u8 CollectionHasSaveGatedStatusPairTarget(u32 input) __asm__("func_080A6F20");
extern u8 GetGameFlag(u16 flag) __asm__("func_080C9540");
extern void SetGameFlag(u16 flag, u16 value) __asm__("func_080C9574");
extern u8 BuildBattleResultRecordFromMode(Entry080A89D8 *entry, s32 arg1, s32 arg2, s32 mode) __asm__("func_080A780C");

/* Complete [0x080A89D8, 0x080A8A54): 124 bytes, 55 instructions. */
State080A89D8 *TryAppendResultWithToggledFlag66(State080A89D8 *context, u32 input, u8 *changed) __asm__("func_080A89D8");
State080A89D8 *TryAppendResultWithToggledFlag66(State080A89D8 *context, u32 input, u8 *changed)
{
    State080A89D8 *state = &gBattleSelectionResults;

    if (context)
        state = context;
    if (CollectionHasSaveGatedStatusPairTarget(input)) {
        s32 saved_flag = GetGameFlag(0x42);

        SetGameFlag(0x42, saved_flag ^ 1);
        *changed = 1;
        if (BuildBattleResultRecordFromMode(&state->entries[state->count], 0, 0, 3))
            state->count++;
        SetGameFlag(0x42, saved_flag);
    }
    if (!state->count)
        return 0;
    return state;
}
