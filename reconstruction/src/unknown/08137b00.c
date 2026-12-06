extern void *gMenuScenePool;
extern void Free_08007170(void *pool, void *allocation);


void CoreGlobal36_00137B00(void *allocation)
{
    Free_08007170(gMenuScenePool, allocation);
}
