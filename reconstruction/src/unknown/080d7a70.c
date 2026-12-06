#define ADDRESS_0200F430 0x0200f430

#include "engine/tasks/task_tree.h"
extern void ManagedChildTask(TaskNode *, u16 *, void *);

TaskNode *CreateManagedTaskChild(void *owner, u8 mode, TaskNode *parent)
    __asm__("CoreClosure31_000D7A70");
TaskNode *CreateManagedTaskChild(void *owner, u8 mode, TaskNode *parent)
{
    u32 event[7];
    ((u16 *)event)[10] = mode;
    event[1] = (u32)owner;
    return CreateTaskNode_08005954(*(TaskGroup **)ADDRESS_0200F430, ManagedChildTask,
                                  40, event, parent);
}
