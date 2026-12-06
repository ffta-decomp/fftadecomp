#define ADDRESS_020159C0 0x020159c0

typedef unsigned char u8;
struct TaskNode;
extern void *GetTaskPayload(struct TaskNode *node);


/* Only payload byte zero is cleared; its wider interpretation is unresolved. */
void ClearManagedTaskPayloadByte(void)
    __asm__("SceneActionDependency_000D37AC");
void ClearManagedTaskPayloadByte(void)
{
    u8 *payload = GetTaskPayload(*(struct TaskNode **)ADDRESS_020159C0);
    payload[0] = 0;
}
