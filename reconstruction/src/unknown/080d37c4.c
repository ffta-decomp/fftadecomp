#define ADDRESS_0200F430 0x0200f430
#define ADDRESS_020159C0 0x020159c0

typedef unsigned int u32;
struct TaskNode;
struct TaskGroup;
extern u32 IsTaskStateTwo(const struct TaskNode *node);
extern void RemoveTaskSubtree(struct TaskGroup *group, struct TaskNode *node);


u32 PollAndReleaseManagedTask(void)
    __asm__("SceneActionDependency_000D37C4");
u32 PollAndReleaseManagedTask(void)
{
    struct TaskNode **slot = (struct TaskNode **)ADDRESS_020159C0;
    if (*slot != 0) {
        if (IsTaskStateTwo(*slot) != 0) {
            /* Reload the slot after the query; removal keeps real callbacks. */
            RemoveTaskSubtree(*(struct TaskGroup **)ADDRESS_0200F430, *slot);
            *slot = 0;
        }
        /* Completion is reported only on a subsequent empty-slot entry. */
        return 0;
    }
    return 1;
}
