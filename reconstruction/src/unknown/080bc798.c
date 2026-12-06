typedef unsigned char u8;
typedef unsigned int u32;
extern unsigned char gBattleRecordWorkspace[];
extern u32 AdvanceRecordWorkspace(void *workspace);

u8 PollBattleRecordWorkspace(void)
{
    return (u8)AdvanceRecordWorkspace(gBattleRecordWorkspace);
}
