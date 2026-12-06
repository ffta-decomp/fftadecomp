#include "engine/tasks/task_tree.h"



/* Keep the existing callbacks, unlinking and frees in the real subtree remover. */
void RemoveCurrentGroupTask(TaskNode *node)
    __asm__("CoreDependency29_00005B58");
void RemoveCurrentGroupTask(TaskNode *node)
{
    RemoveTaskSubtree_080058A4(CURRENT_GROUP, node);
}
