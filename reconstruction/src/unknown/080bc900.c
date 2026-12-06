typedef unsigned char u8;
typedef unsigned int u32;
extern unsigned char gBattleNodeWorkspace[];
extern u32 AdvanceNodeWorkspace(void *workspace);

u8 PollBattleNodeWorkspace(void)
{
    return (u8)AdvanceNodeWorkspace(gBattleNodeWorkspace);
}
