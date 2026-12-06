#define ADDRESS_0200F434 0x0200f434

extern void ReleasePoolAllocation(void *storage, void *allocation);


void ReleaseGlobalPoolAllocation(void *allocation)
    __asm__("BattleDependency_00022854");
void ReleaseGlobalPoolAllocation(void *allocation)
{
    ReleasePoolAllocation(*(void **)ADDRESS_0200F434, allocation);
}
