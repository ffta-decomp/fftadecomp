#define ADDRESS_0200FFC8 0x0200ffc8
#define ADDRESS_0836D4B8 0x0836d4b8

typedef unsigned int u32;
typedef void (*MemoryClear)(void *, u32);

void ClearBattleAuxiliaryWorkspace(void)
{
    (*(const MemoryClear *)ADDRESS_0836D4B8)((void *)ADDRESS_0200FFC8, 132);
}
