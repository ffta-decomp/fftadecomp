typedef unsigned char u8;
typedef unsigned int u32;
extern u8 BattleContinuationStart[], BattleContinuationEnd[];
extern u32 QueryBattleContinuation(const void *start, const void *end);

/* Selector52 consumes the low byte, not a normalized full-word predicate. */
u32 QueryBattleContinuationReady(void)
{
    return (u8)QueryBattleContinuation(BattleContinuationStart, BattleContinuationEnd);
}
