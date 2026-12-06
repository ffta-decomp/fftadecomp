extern void ReleaseGlobalPoolAllocation(void *allocation);


void ReleaseBattleChoiceRecord(void *allocation)
{
    ReleaseGlobalPoolAllocation(allocation);
}
