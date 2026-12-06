#include "engine/tasks/task_tree.h"

extern void RemoveCurrentGroupTask(TaskNode *node);


/* The controller clears its child slot after this real removal returns. */
void RemoveManagedTaskChild(TaskNode *node)
    __asm__("CoreClosure31_000D7AB0");
void RemoveManagedTaskChild(TaskNode *node)
{
    RemoveCurrentGroupTask(node);
}
