#define ADDRESS_02015738 0x02015738
#define ADDRESS_0836D4B8 0x0836d4b8

typedef unsigned int u32;
typedef void (*ClearStateBytes)(void *, u32);
extern void InitializeBattleWorkSubregion(void);


/* The nested initializer's overlapping clear and default writes remain real. */
void InitializeBattleWorkRegion(void) __asm__("CoreConsumer_000C7240");
void InitializeBattleWorkRegion(void)
{
    void *region = (void *)ADDRESS_02015738;
    /* Form the native destination literal before the callback address load.
     * This defined read/write operand emits no instruction or memory effect. */
    __asm__("" : "+r"(region));
    (*(ClearStateBytes *)ADDRESS_0836D4B8)(region, 248);
    InitializeBattleWorkSubregion();
}
