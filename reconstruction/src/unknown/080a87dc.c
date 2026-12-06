#define ADDRESS_0836D4B8 0x0836d4b8

typedef unsigned int u32;
typedef void (*ClearTargetListBytes)(void *, u32);
extern void ReleaseTargetListBytes(void *list);


void ReleaseBattleTargetList(void *list)
    __asm__("CoreRegion30_000A87DC");

/* The continuation clears its list slot only after this clear/free pair. */
void ReleaseBattleTargetList(void *list)
{
    (*(ClearTargetListBytes *)ADDRESS_0836D4B8)(list, 708);
    ReleaseTargetListBytes(list);
}
