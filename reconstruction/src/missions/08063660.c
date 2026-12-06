/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ece7856b4816550174d46a7e6e9b246a5a70a54c
 * Original file: src/08063660.c
 * Original SHA-256: 86df2fe6145f47836664d6a2c8fab14174c8ad9c81e44e1ae2cb8da8391e6131
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred. Local verification recorded in data/upstream-imports.json.
 */
#include "abi/interfaces/08001fec_bindings.h"

/* 0x08063660..0x0806379E: 318 bytes. */
typedef void (*SceneSelectionChangeCallback)(s32 value);

typedef struct {
    u16 current;
    u16 count;
    u16 entries[34];
    u8 unknown_48[5];
    u8 marker;
    u16 message_id;
    u8 unknown_50[4];
    u32 flags;
    s32 previous;
    s32 selection;
    u8 unknown_60[4];
    u16 field_64;
    u16 field_66;
    u8 unknown_68[0x84];
    SceneSelectionChangeCallback callback;
    u8 unknown_f0[0x798];
    u32 record;
} SceneSelectionFollowupState;

typedef struct {
    u32 first;
    s32 second;
} SceneSelectionTransferPair;

typedef struct {
    u8 unknown_00[0x1F64];
    u32 currency;
} SceneSelectionCurrencyState;

extern SceneSelectionFollowupState *gSceneSelectionFollowupState __asm__("data_0200F450");
extern SceneSelectionTransferPair gSceneSelectionTransferPair __asm__("g_state_020020D0");
extern SceneSelectionCurrencyState gSceneSelectionCurrencyState __asm__("g_state_02000000");
extern void ApplyCategorizedSelectionChange(s32 value) __asm__("func_08061E70");
extern void ClearCategorySelection(u8 marker) __asm__("func_08066120");

void QueueSceneSelectionExchangeFollowup(void) __asm__("func_08063660");
void QueueSceneSelectionExchangeFollowup(void)
{
    gSceneSelectionTransferPair.first = gSceneSelectionFollowupState->record;
    if (gSceneSelectionFollowupState->selection != -1 && gSceneSelectionFollowupState->previous != -1) {
        SceneSelectionFollowupState *state;

        gSceneSelectionTransferPair.second = gSceneSelectionFollowupState->previous;
        ApplyCategorizedSelectionChange(0);
        gSceneSelectionFollowupState->callback = ApplyCategorizedSelectionChange;
        ClearCategorySelection(gSceneSelectionFollowupState->marker);
        state = gSceneSelectionFollowupState;
        state->message_id = 0xBC;
        state->field_64 = 0x9001;
        state->field_66 = 0x1234;
        state->current = 0x1D;
        state->entries[state->count++] = state->current;
        state->current = 0x3C;
        state->entries[state->count++] = state->current;
        state->current = 0x39;
        state->entries[state->count++] = state->current;
        state->current = 0x34;
        state->entries[state->count++] = state->current;
        state->current = 0x35;
    } else {
        SceneSelectionFollowupState *state;

        if (gSceneSelectionFollowupState->flags & 0x40) {
            gSceneSelectionCurrencyState.currency += 5000;
            gSceneSelectionFollowupState->flags &= ~0x40;
        }
        if (gSceneSelectionFollowupState->selection == -1)
            gSceneSelectionFollowupState->message_id = 0xC8;
        else
            gSceneSelectionFollowupState->message_id = 0xC7;
        state = gSceneSelectionFollowupState;
        state->current = 0x1C;
        state->entries[state->count++] = state->current;
        state->current = 0x34;
        state->entries[state->count++] = state->current;
        state->current = 0x35;
    }
}
