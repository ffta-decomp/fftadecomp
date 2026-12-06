typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;
extern u32 ResolveSceneKey(void *context,u16 key);
extern void ApplySceneResolvedIndex(void *context,u16 index);

void ApplySceneKeyIfResolved(void *context,u16 key)
{
    u32 result=ResolveSceneKey(context,key);
    if ((s16)result >= 0)
        ApplySceneResolvedIndex(context,(u16)result);
}
