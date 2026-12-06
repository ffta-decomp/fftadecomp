struct PoolAllocator;
struct CurrentTaskGroupView {
    struct PoolAllocator *allocator;
};
extern struct CurrentTaskGroupView * volatile gCurrentTaskGroup;
extern void FreePoolAllocation_08007170(struct PoolAllocator *, void *allocation);

void FreeCurrentTaskGroupAllocation(void *allocation) __asm__("CoreDependency29_00005B40");
void FreeCurrentTaskGroupAllocation(void *allocation)
{
    FreePoolAllocation_08007170(gCurrentTaskGroup->allocator, allocation);
}
