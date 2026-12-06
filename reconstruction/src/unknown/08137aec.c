extern void *gMenuScenePool;
extern void *Allocate_08007138(void *pool, unsigned int requested_bytes);


void *CoreGlobal36_00137AEC(unsigned int requested_bytes)
{
    return Allocate_08007138(gMenuScenePool, requested_bytes);
}
