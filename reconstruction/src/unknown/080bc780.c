typedef unsigned short u16;
extern unsigned char gBattleRecordWorkspace[];
extern void InitializeRecordWorkspace(void *workspace, void *record, u16 index);

void InitializeBattleRecordWorkspace(void *record, u16 index)
{
    InitializeRecordWorkspace(gBattleRecordWorkspace, record, index);
}
