/* Source reuse: shubshub/fftadecomp aac1e1343862fc1cfc96148120ca2c6e1336334b, Parked/080A10D4/080A10D4.c.
 * No independent-authorship claim or additional license grant; original notices retained. */
/* Upstream reuse/adaptation: https://github.com/shubshub/fftadecomp
 * aac1e1343862fc1cfc96148120ca2c6e1336334b, Parked/080A10D4/080A10D4.c
 * SHA256 7ce76204642897bdaf4d93aabdf6ed6f1a62a3386639795296545f8c48f3717e
 * Original operations retained; evidence-backed local names preserve the original export.
 */
// Complete [0x080A10D4, 0x080A11DC): 264 bytes.
// 00e8090000
#include "abi/upstream/shubshub/headers-abf21d825bd8-aac1e134/ffta.h"

typedef void (*BufferInitializer)(void *destination, u32 size);

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    u16 unknown_06;
} BattleTrajectoryPosition;

typedef struct {
    u8 unknown_00[8];
    void *context_at8;
} BattleTrajectoryRegistryView;

typedef struct {
    u8 unknown_00[8];
    s16 x;
    s16 y;
    s16 z;
    u8 unknown_0E[0x80 - 0x0E];
    const BattleTrajectoryRegistryView *registry;
} BattleTrajectorySourceView;

typedef struct {
    s16 from[3];
    s16 to[3];
    void *owner;
    u8 unknown_10[0x4C - 0x10];
    u8 unknown_4C[0x1CC - 0x4C];
    BattleTrajectorySourceView *source;
    BattleTrajectoryPosition target;
    u16 unknown_1D8;
    u16 unknown_1DA;
    u8 unknown_1DC[2];
    u16 unknown_1DE;
    s16 unknown_1E0;
    u16 unknown_1E2;
    u8 unknown_1E4[0x9E8 - 0x1E4];
    u32 unknown_9E8;
    u32 unknown_9EC;
    u8 unknown_9F0[0xA38 - 0x9F0];
} BattleTrajectoryVisualState;

extern BufferInitializer gTrajectoryStateClearCallbacks[] __asm__("g_callbacks_0836D4B8");
extern void *GetBattleRegistryContextAt8(const BattleTrajectoryRegistryView *registry) __asm__("func_08099C30");
extern void CreateBattleDirectionalSprite(BattleTrajectoryVisualState *state) __asm__("func_080A0FF0");

void InitializeBattleTrajectoryVisualState(BattleTrajectoryVisualState *state, BattleTrajectorySourceView *source,
                   const BattleTrajectoryPosition *target, u16 arg3, u8 arg4,
                   s32 arg5, s32 arg6, s32 arg7, u32 arg8, u32 arg9) __asm__("BattleStateDependency_000A10D4");
void InitializeBattleTrajectoryVisualState(BattleTrajectoryVisualState *state, BattleTrajectorySourceView *source,
                   const BattleTrajectoryPosition *target, u16 arg3, u8 arg4,
                   s32 arg5, s32 arg6, s32 arg7, u32 arg8, u32 arg9)
{
    s32 from_x;
    s32 from_y;
    s32 from_z;
    s32 to_x;
    s32 to_y;
    s32 to_z;
    void *owner;

    gTrajectoryStateClearCallbacks[0](state, sizeof(*state));
    state->unknown_9EC = arg9;
    state->unknown_1DE = arg6;
    state->unknown_1DA = arg7;
    state->unknown_1E0 = (s8)arg4 << 5;
    state->unknown_1E2 = arg5;
    state->source = source;
    state->target = *target;
    state->unknown_1D8 = arg3;
    state->unknown_9E8 = arg8;

    from_x = state->source->x;
    from_y = state->source->y;
    from_z = state->source->z;
    to_x = state->target.x;
    to_y = state->target.y;
    to_z = state->target.z;
    owner = GetBattleRegistryContextAt8(state->source->registry);

    gTrajectoryStateClearCallbacks[0](state, 0x4C);
    state->from[0] = from_x;
    state->from[1] = from_y;
    state->from[2] = from_z;
    state->to[0] = to_x;
    state->to[1] = to_y;
    state->to[2] = to_z;
    state->owner = owner;
    CreateBattleDirectionalSprite(state);
}
