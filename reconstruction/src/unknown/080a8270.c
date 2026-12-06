typedef unsigned int u32;

/* The real continuation retains its implicit context and delegated effects. */
extern u32 PollBattleActionContinuation(void *record);


u32 PollBattleActionRecord(void *record)
{
    return PollBattleActionContinuation(record);
}
