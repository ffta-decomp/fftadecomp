#define ADDRESS_02040000 0x02040000U

typedef unsigned char u8;
typedef unsigned int u32;
extern u8 gMenuHeapStart[];
extern void *gMenuHeap;
extern void (*const ClearMenuHeapMemory)(void *,u32);
extern void *InitializeMenuHeapPool(void *,u32);
void InitializeMenuTransitionHeap(void) __asm__("CoreGlobal36_000227E8");
void InitializeMenuTransitionHeap(void)
{
    u32 base=(u32)gMenuHeapStart;
    u32 bytes;
    if(base&3) {
        base&=~3U;
        base+=4;
    }
    bytes=ADDRESS_02040000-base;
    ClearMenuHeapMemory((void *)base,bytes);
    gMenuHeap=InitializeMenuHeapPool((void *)base,bytes);
}
