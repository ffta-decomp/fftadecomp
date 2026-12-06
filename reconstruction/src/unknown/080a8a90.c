typedef unsigned int u32;
struct OwnerRecord;
struct OwnerCommandSequence;
extern void *AllocateBattleRecordMemory(u32 bytes);
extern void InitializeOwnerCommandSequence(struct OwnerCommandSequence *sequence,
                                         struct OwnerRecord *owner);

/* Retail passes allocation failure through to the initializer without a guard. */
struct OwnerCommandSequence *CreateOwnerCommandSequence(struct OwnerRecord *owner)
{
    struct OwnerCommandSequence *sequence = AllocateBattleRecordMemory(80);
    InitializeOwnerCommandSequence(sequence, owner);
    return sequence;
}
