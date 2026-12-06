extern void *gCurrentResourceContext;
extern void ReleaseResourceInContext(void *context, void *resource);

void ReleaseCurrentSceneResource(void *resource)
{
    ReleaseResourceInContext(gCurrentResourceContext, resource);
}
