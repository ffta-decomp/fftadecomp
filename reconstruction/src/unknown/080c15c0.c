typedef unsigned int u32;
struct BattleActionRecord;
extern struct BattleActionRecord gCurrentBattleActionRecord;
extern void (*const ClearBattleActionMemory)(void *destination, u32 bytes);

void ClearCurrentBattleActionRecord(void)
{
    ClearBattleActionMemory(&gCurrentBattleActionRecord, 24);
}
