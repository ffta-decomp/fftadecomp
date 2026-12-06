#define ADDRESS_0836D4B8 0x0836d4b8

typedef unsigned int u32;
typedef void (*ClearTargetListBytes)(void *, u32);
extern void *AllocateTargetListBytes(u32 bytes);


void *CreateBattleTargetList(void) __asm__("CoreRegion30_000A87B4");

/* Preserve the shared allocation/clear extent; no guessed row capacity. */
void *CreateBattleTargetList(void)
{
    void *list = AllocateTargetListBytes(708);
    (*(ClearTargetListBytes *)ADDRESS_0836D4B8)(list, 708);
    return list;
}
