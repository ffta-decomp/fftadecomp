extern void ClearBattleSceneWorkspace(void);
extern void ReleaseGlobalPoolAllocation(void *record);


void DestroyBattleSceneRecord(void *record)
{
    ClearBattleSceneWorkspace();
    ReleaseGlobalPoolAllocation(record);
}
