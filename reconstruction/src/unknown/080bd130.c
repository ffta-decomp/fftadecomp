typedef unsigned char u8;
typedef unsigned int u32;
extern void *gBattleQueryContext;
extern u32 QueryContextSelector(void *context, u32 selector);
u8 QueryBattleContextByte(u8 selector)
{
    return (u8)QueryContextSelector(gBattleQueryContext, selector);
}
