extern void ReleaseGlobalPoolAllocation(void *allocation);


void ReleaseBattlePhaseAllocation(void *allocation)
{
    ReleaseGlobalPoolAllocation(allocation);
}
