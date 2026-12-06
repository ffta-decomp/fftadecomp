#include "ffta/unsigned_types.h"
typedef void (*ClearRoutine)(void *,u32);
typedef void (*CopyRoutine)(void *,const void *,u32);
struct BattleStateSnapshot {
    u32 mode;
    u8 operation_state[1144];
    u16 saved_halfword;
    u8 saved_first, saved_second, saved_third, saved_fourth;
    u8 copied_state[512];
};
struct BattleStateView {
    u16 halfword;
    u8 unknown_0002[16];
    volatile u16 first_reset;
    volatile u16 second_reset;
    u8 unknown_0022[52];
    u8 first, second, third, fourth;
};
extern struct BattleStateView gBattleState;
extern u8 gCurrentCopiedState[512];
extern ClearRoutine const gClearRoutine;
extern CopyRoutine const gCopyRoutine;
extern void *AllocateSnapshot(u32 size);
extern void CallClear(void *,u32,ClearRoutine);
extern void CallCopy(void *,const void *,u32,CopyRoutine);
extern void InitializeZeroMode(void *);
extern void InitializeZeroHighMode(void *);
extern void InitializeOtherMode(void *);
extern void InitializeOtherHighMode(void *);

struct BattleStateSnapshot *CreateBattleStateSnapshot(u8 mode)
{
    struct BattleStateSnapshot *snapshot = AllocateSnapshot(1748);
    CopyRoutine const *copy_cell;
    CallClear(snapshot,1748,gClearRoutine);
    snapshot->saved_halfword = gBattleState.halfword;
    snapshot->saved_first = gBattleState.first;
    snapshot->saved_second = gBattleState.second;
    snapshot->saved_third = gBattleState.third;
    snapshot->saved_fourth = gBattleState.fourth;
    gBattleState.first_reset = 0;
    gBattleState.second_reset = 0;
    snapshot->mode = mode & ~128u;
    if (snapshot->mode == 0) {
        if (mode & 128)
            InitializeZeroHighMode(snapshot->operation_state);
        else
            InitializeZeroMode(snapshot->operation_state);
    } else {
        if (mode & 128)
            InitializeOtherHighMode(snapshot->operation_state);
        else
            InitializeOtherMode(snapshot->operation_state);
    }
    copy_cell = &gCopyRoutine;
    CallCopy(snapshot->copied_state,gCurrentCopiedState,512,*copy_cell);
    return snapshot;
}
