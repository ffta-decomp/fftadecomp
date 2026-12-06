/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/0813255C.c
 * Original SHA-256: 9c4a2e9560c4bdc27820fc9b22a13254a8a06ca5d7f7f3b7e92a026ed3c29a13
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
#include "abi/upstream/shubshub/ffta.h"

/* 0x0813255C..0x081325FC: 160 bytes. */
enum { CURRENCY_EFFECT_SKIP_BALANCE = 0x10, BATTLE_CURRENCY_MAXIMUM = 99999999 };

typedef struct {
    void *source;
    u8 unknown_04[4];
    void *target;
    u8 unknown_0C[0x14];
    s16 amounts[3];
    u16 flags;
    u8 index;
} RosterCurrencyEffectContext;

typedef struct {
    u8 unknown_00[0x1F64];
    u32 currency;
} BattleCurrencyState;

extern BattleCurrencyState gBattleCurrencyState __asm__("g_state_02000000");
extern u8 IsUnitRecordInRoster(void *entity) __asm__("func_08131BB8");

void ApplyBattleRosterCurrencyTransfer(RosterCurrencyEffectContext *transfer) __asm__("func_0813255C");
void ApplyBattleRosterCurrencyTransfer(RosterCurrencyEffectContext *transfer)
{
    u16 blocked = transfer->flags & CURRENCY_EFFECT_SKIP_BALANCE;

    if (!blocked) {
        s32 amount = transfer->amounts[transfer->index];

        if (amount < 0)
            amount = -amount;
        if (IsUnitRecordInRoster(transfer->target) != IsUnitRecordInRoster(transfer->source)) {
            if (IsUnitRecordInRoster(transfer->target)) {
                BattleCurrencyState *state = &gBattleCurrencyState;
                s32 remaining = state->currency - amount;

                if (remaining <= 0)
                    state->currency = 0;
                else
                    state->currency = remaining;
            }
            if (IsUnitRecordInRoster(transfer->source)) {
                BattleCurrencyState *state = &gBattleCurrencyState;

                state->currency += amount;
                if (state->currency >= BATTLE_CURRENCY_MAXIMUM)
                    state->currency = BATTLE_CURRENCY_MAXIMUM;
            }
        }
    }
}
