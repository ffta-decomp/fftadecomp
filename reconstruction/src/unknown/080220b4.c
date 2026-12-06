typedef unsigned int u32;
struct OwnedContainerPayload { u32 unknown_00; void *container; };
extern u32 ReadNodeWord(const void *);
extern void *DestroyTreeContainer(void *);

u32 ReleaseNodeOwnedContainer(const void *node, void *unused_context)
    __asm__("IsolatedCore57_000220B4");
u32 ReleaseNodeOwnedContainer(const void *node, void *unused_context)
{
    struct OwnedContainerPayload *payload = (struct OwnedContainerPayload *)ReadNodeWord(node);
    if (payload != (struct OwnedContainerPayload *)0)
        DestroyTreeContainer(payload->container);
    return 1;
}
