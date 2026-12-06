#define ADDRESS_020159C0 0x020159c0

typedef unsigned short u16;
struct TaskNode;
struct TaskPayloadFlags { u16 unknown_at_00; u16 flags; };
extern void *GetTaskPayload(struct TaskNode *node);

void SetManagedTaskPayloadBitOne(void) __asm__("CoreClosure31_000D39D4");
void SetManagedTaskPayloadBitOne(void)
{
    struct TaskPayloadFlags *payload = GetTaskPayload(*(struct TaskNode **)ADDRESS_020159C0);
    payload->flags |= 2;
}
