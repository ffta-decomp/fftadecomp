extern void FreeBattleAllocation(void *allocation);

void ReleaseBattleOwnedPayload(void *allocation)
{
    FreeBattleAllocation(allocation);
}
