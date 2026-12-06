#define ADDRESS_020101F0 0x020101f0

extern void ReleaseGlobalPoolAllocation(void *);

void ReleasePublishedBattleIndicator(void) __asm__("CoreDependency29_000BD054");
void ReleasePublishedBattleIndicator(void)
{
    void **context_cell = (void **)ADDRESS_020101F0;
    ReleaseGlobalPoolAllocation(*context_cell);
    *context_cell = (void *)0;
}
