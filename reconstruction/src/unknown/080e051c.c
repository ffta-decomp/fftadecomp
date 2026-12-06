#include "engine/tasks/task_tree.h"

extern u32 IsTaskStateTwo(const TaskNode *task);

TaskNode *PollAndReleaseDefinitionChild(TaskNode *task)
{
    if (task != 0) {
        if (IsTaskStateTwo(task) != 0) {
            RemoveCurrentGroupTask(task);
            return 0;
        }
    }
    return task;
}
