/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/080B5278.c
 * Original SHA-256: b770de0bd55678ebb4a9c4fb6d6e0588430e6cb369c5e97825dedb6cbff3f0a3
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
#include "abi/upstream/shubshub/ffta.h"

// InitializeBattleActionSelectionState: complete target [0x080B5278, 0x080B5518), 672 bytes,
// 308 instructions.

typedef struct {
    void *unit;
    u8 unknown_04[4];
    s16 x;
    s16 height;
    s16 y;
    u8 unknown_0E[0x11];
    u8 unknown_1F;
    u8 unknown_20[0x60];
    void *unknown_80;
} BattleSelectionActorView;

typedef struct {
    s16 x;
    s16 height;
    s16 y;
    s16 unknown_06;
} BattleSelectionPosition;

typedef struct {
    u16 current;
    u16 depth;
    u16 stack[34];
} BattleSelectionPhaseStack;

typedef struct {
    BattleSelectionActorView *context;
    u8 unknown_004[0x45];
    u8 unknown_049;
    u8 unknown_04A[0xA2];
    u16 action;
    u16 parameter;
    u8 unknown_0F0[2];
    u16 count;
    u8 argument6;
    u8 unknown_0F5[2];
    u8 index;
    u8 slots[4];
    u16 shapes[4];
    u8 unknown_104;
    u8 unknown_105;
    u8 unknown_106;
    u8 unknown_107;
    u8 eligible_actor_count;
    u8 x;
    u8 y;
    u8 unknown_10B[0x1007];
    u16 flags;
    u8 unknown_1114[4];
    BattleSelectionPhaseStack phases;
} BattleActionSelectionState;

typedef struct {
    u8 unknown_00[0x26];
    u8 unknown_26;
    u8 unknown_27;
    BattleSelectionPosition target;
    BattleSelectionPosition cursor;
} BattleTargetPositionState;

extern void (*const gActionSelectionClearCallbacks[])(void *, u32) __asm__("g_callbacks_0836D4B8");
extern BattleTargetPositionState gBattleTargetPositionState __asm__("g_state_0200F390");
extern s32 CollectBattleUnitEquipmentItems(const void *object, u16 *entries) __asm__("func_0812F0D8");
extern u32 GetAbilityProperty(u16 index, u8 selector) __asm__("func_080CCD50");
extern u8 UnitField27HasBit15(const void *object) __asm__("func_080C8240");
extern u8 CountContextEligibleActors(void *context) __asm__("func_0809A740");
extern u8 CountAlternateContextEligibleActors(void *context) __asm__("func_0809A77C");
extern u32 ReadUnitPropertyBySelector(void *unit, u32 selector) __asm__("func_080C92F0");
extern u16 ChooseActionFlags(u16 first, u16 second, u8 mode) __asm__("func_080B7C2C");

static inline u16 range_shape(void *unit, u16 first, u16 second, u8 mode)
{
    if (unit && (ReadUnitPropertyBySelector(unit, 0x28) & 4)) {
        if (mode == 0)
            return 0x1c0;
        else
            return 0x1c2;
    }
    return ChooseActionFlags(first, second, mode);
}

static inline void push_phase(BattleSelectionPhaseStack *phases)
{
    phases->stack[phases->depth++] = phases->current;
}

void InitializeBattleActionSelectionState(BattleActionSelectionState *state, BattleSelectionActorView *context,
                   u16 action, u16 parameter, u8 argument4, u8 argument5,
                   u8 argument6) __asm__("func_080B5278");
void InitializeBattleActionSelectionState(BattleActionSelectionState *state, BattleSelectionActorView *context,
                   u16 action, u16 parameter, u8 argument4, u8 argument5,
                   u8 argument6)
{
    BattleSelectionPosition position;
    u32 i;
    u16 flags;

    gActionSelectionClearCallbacks[0](state, sizeof(*state));
    state->argument6 = argument6;
    state->context = context;
    state->action = action;
    flags = argument4 != 0;
    if (argument5)
        flags |= 2;
    state->flags = flags;
    state->count = CollectBattleUnitEquipmentItems(state->context->unit, &state->parameter);
    if (state->count == 0) {
        state->parameter = 0;
        state->count = 1;
    }
    if ((action && GetAbilityProperty(action, 0x1B)) || action == 0x109)
        state->parameter = parameter;

    state->phases.current = 0x1F;
    push_phase(&state->phases);
    state->phases.current = 0x13;
    push_phase(&state->phases);
    state->phases.current = 0xD;

    for (i = 0; i < 4; i++) {
        state->slots[i] = 1;
        state->shapes[i] = 4;
    }

    if (UnitField27HasBit15(context->unit))
        state->eligible_actor_count = CountContextEligibleActors(context->unknown_80);
    else
        state->eligible_actor_count = CountAlternateContextEligibleActors(context->unknown_80);

    for (state->index = 0; state->index < 2; state->index++) {
        state->shapes[state->index] = range_shape(state->context->unit,
            state->action, state->parameter, state->index);
        if ((state->shapes[state->index] & 0xF) == 4 && state->index != 0)
            state->slots[state->index - 1] = state->index;
        else
            state->slots[state->index] = state->index;
    }
    state->index++;

    state->x = state->context->x >> 5;
    state->y = state->context->y >> 5;
    state->unknown_106 = 8;
    state->unknown_104 = 4;
    push_phase(&state->phases);
    state->phases.current = 6;

    position.x = state->context->x >> 5;
    position.y = state->context->y >> 5;
    position.height = state->context->height >> 4;
    gBattleTargetPositionState.cursor = position;
    gBattleTargetPositionState.target = position;
    gBattleTargetPositionState.unknown_26 = 1;
    state->unknown_049 = context->unknown_1F;
}
