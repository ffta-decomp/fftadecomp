typedef unsigned char u8;
extern unsigned char gBattleNodeWorkspace[];
extern void ApplyRecordToWorkspace(void *workspace, void *record, u8 record_state, u8 mode);

void ApplyBattleRecordToWorkspace(void *ignored_node, void *record, u8 record_state, u8 mode)
{
    ApplyRecordToWorkspace(gBattleNodeWorkspace, record, record_state, mode);
}
