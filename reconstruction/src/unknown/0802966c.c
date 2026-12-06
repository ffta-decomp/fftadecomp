typedef unsigned char u8;
typedef unsigned int u32;
struct TurnSelectionWorkspace {
    u8 unknown_0000[32];
    void *handle;
    u32 unknown_0036;
    void *allocation;
};
extern struct TurnSelectionWorkspace *gTurnSelectionWorkspace;
extern void ReleaseHandleContents(void *handle, void *allocation);

void ReleaseSelectedBattleHandle(void)
{
    struct TurnSelectionWorkspace *workspace = gTurnSelectionWorkspace;
    void *allocation = workspace->allocation;
    if (allocation != 0)
        ReleaseHandleContents(workspace->handle, allocation);
}
