/* Keep the real action-record processor and every delegated effect. */
extern void ProcessBattleActionRecord(void *record);


void DispatchBattleActionRecord(void *record)
{
    ProcessBattleActionRecord(record);
}
