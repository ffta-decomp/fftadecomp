struct BattleActionRecord;
extern struct BattleActionRecord gCurrentBattleActionRecord;
extern void InitializeBattleActionSubmission(void *record);

void SubmitCurrentBattleActionRecord(void)
{
    InitializeBattleActionSubmission(&gCurrentBattleActionRecord);
}
