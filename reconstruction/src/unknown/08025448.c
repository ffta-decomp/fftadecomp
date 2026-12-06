typedef unsigned char u8;
typedef unsigned int u32;
struct TurnSelectionWorkspace {
    u8 unknown_0000[3];
    u8 active;
};
extern struct TurnSelectionWorkspace *gTurnSelectionWorkspace;
extern void BeginSelectionMode(u8 mode,u32 argument);

void ActivateBattleSelectionMode(u8 mode)
{
    gTurnSelectionWorkspace->active = 1;
    BeginSelectionMode(mode,0);
}
