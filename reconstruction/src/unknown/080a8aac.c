struct OwnerCommandSequence;
extern void ReleaseBattleRecordMemory(void *pointer);

void DestroyOwnerCommandSequence(struct OwnerCommandSequence *sequence)
{
    ReleaseBattleRecordMemory(sequence);
}
