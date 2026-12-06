#define ADDRESS_080D5129 0x080d5129
#define ADDRESS_080D5595 0x080d5595
#define ADDRESS_080D5A61 0x080d5a61

typedef unsigned int u32; typedef unsigned short u16; typedef short s16;
struct Task; typedef void (*Callback)(void);
extern Callback GetCallback(struct Task *) __asm__("RetailCall_08005c00");
extern void *GetPayload(struct Task *) __asm__("RetailCall_08005bfc");
extern u32 GetPhase(struct Task *) __asm__("RetailCall_08005bac");
u32 IsDefinitionTransitionReady(struct Task *task) __asm__("RemainingBand43_000D63C8");
u32 IsDefinitionTransitionReady(struct Task *task)
{
    Callback callback=GetCallback(task);
    if(callback==(Callback)ADDRESS_080D5129 || callback==(Callback)ADDRESS_080D5595) {
        if(*(s16*)GetPayload(task)==1) return 1;
    } else if(callback==(Callback)ADDRESS_080D5A61) {
        if((u16)GetPhase(task)==258) return 1;
    }
    return 0;
}
