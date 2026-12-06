struct AllocationHandle { void *storage; };
extern void FreeAllocation(void *storage, void *allocation);

void ReleaseHandleAllocation(struct AllocationHandle *handle, void *allocation)
{
    FreeAllocation(handle->storage, allocation);
}
