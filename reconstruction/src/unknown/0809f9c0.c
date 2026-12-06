typedef unsigned char u8;
typedef unsigned int u32;

/* The real continuation retains all unit-state and callback effects. */
extern u32 AdvanceUnitContinuation(void *continuation);


u8 PollBattleUnitContinuationByte(void *continuation)
{
    return (u8)AdvanceUnitContinuation(continuation);
}
