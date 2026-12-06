struct BattleRecordWorkset;
extern void FreeGlobalPoolBytes(void *);
void ReleaseBattleRecordWorkset(struct BattleRecordWorkset *workset)
{
    FreeGlobalPoolBytes(workset);
}
