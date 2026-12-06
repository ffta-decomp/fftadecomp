#include "engine/tasks/task_tree.h"
extern void RemoveCurrentGroupTask(TaskNode *node);
void ReleaseOwnedEffectTask(TaskNode *node) __asm__("CoreDependency29_000D3EFC");
void ReleaseOwnedEffectTask(TaskNode *node)
{
    RemoveCurrentGroupTask(node);
}
