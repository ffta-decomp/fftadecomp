struct BattleRouteRecord;
extern void FreeBattleRouteAllocation(void *record);
void ReleaseBattleRouteRecord(struct BattleRouteRecord *record)
{
    FreeBattleRouteAllocation(record);
}
