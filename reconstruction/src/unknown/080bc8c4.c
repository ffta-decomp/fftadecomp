typedef unsigned char u8;
typedef unsigned int u32;
typedef void (*MemoryRoutine)(void *, u32);
struct BattleNodeWorkspaceView {
    u8 unknown_00[116];
    void *node;
    u8 unknown_78[72];
};
extern struct BattleNodeWorkspaceView gBattleNodeWorkspace;
extern MemoryRoutine const gClearBytesRoutine;
extern void CallMemoryRoutine(void *, u32, MemoryRoutine);


void InitializeBattleNodeWorkspace(void *node)
{
    MemoryRoutine const *routine_cell = &gClearBytesRoutine;
    struct BattleNodeWorkspaceView *workspace = &gBattleNodeWorkspace;
    CallMemoryRoutine(workspace, 192, *routine_cell);
    workspace->node = node;
}
