#define ADDRESS_0836D4B8 0x0836d4b8

typedef unsigned int u32;
typedef void (*ClearBattleContinuationBytes)(void *, u32);
extern void ReleaseBattleContinuationBytes(void *continuation);


void ReleaseBattleOutcomeContinuation(void *continuation)
    __asm__("CoreFrontier_000BC994");

/* The phase controller captures the outcome before clearing this record. */
void ReleaseBattleOutcomeContinuation(void *continuation)
{
    (*(ClearBattleContinuationBytes *)ADDRESS_0836D4B8)(continuation, 456);
    ReleaseBattleContinuationBytes(continuation);
}
