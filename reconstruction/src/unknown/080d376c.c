#define ADDRESS_0200F430 0x0200f430
#define ADDRESS_020159C0 0x020159c0
#define ADDRESS_0836D4B8 0x0836d4b8

typedef unsigned short u16;
typedef unsigned int u32;
struct TaskNode;
struct TaskGroup;
typedef void (*TaskCallback)(struct TaskNode *, u16 *, void *);
typedef void (*ClearTaskEventBytes)(void *, u32);
extern struct TaskNode *CreateTaskNode(struct TaskGroup *, TaskCallback, u32,
                                     const u32 *, struct TaskNode *);
extern void ManagedTaskCallback(struct TaskNode *, u16 *, void *);


void CreateManagedTask(void) __asm__("SceneActionDependency_000D376C");
void CreateManagedTask(void)
{
    u32 event[7];
    (*(ClearTaskEventBytes *)ADDRESS_0836D4B8)(event, 28);
    /* The constructor retains its real linking, callback and state effects. */
    *(struct TaskNode **)ADDRESS_020159C0 =
        CreateTaskNode(*(struct TaskGroup **)ADDRESS_0200F430,
                       ManagedTaskCallback, 0xb28, event, 0);
}
