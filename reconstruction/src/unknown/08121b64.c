typedef unsigned int u32;
extern void *gSceneTaskPool;
extern void *Allocate_08007138(void *pool, u32 byte_count);
void *AllocateSceneTaskBytes(u32 byte_count)
{
    return Allocate_08007138(gSceneTaskPool, byte_count);
}
