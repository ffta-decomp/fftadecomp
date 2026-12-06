extern void *gSceneTaskPool;
extern void FreePoolAllocation(void *pool, void *payload);
void ReleaseSceneTaskAllocation(void *payload)
{
    FreePoolAllocation(gSceneTaskPool, payload);
}
