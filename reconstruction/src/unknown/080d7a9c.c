#include "engine/tasks/task_tree.h"

extern u32 IsTaskStateTwo(const TaskNode *node);


/* Preserve the full helper result comparison before Boolean normalization. */
u32 IsManagedTaskChildComplete(TaskNode *node)
    __asm__("CoreClosure31_000D7A9C");
u32 IsManagedTaskChildComplete(TaskNode *node)
{
    if (IsTaskStateTwo(node) != 0)
        return 1;
    return 0;
}
