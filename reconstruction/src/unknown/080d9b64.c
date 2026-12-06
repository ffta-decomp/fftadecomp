#include "engine/tasks/task_tree.h"

typedef signed short s16;

extern u32 IsTaskStateTwo(const TaskNode *);
extern void RemoveCurrentGroupTask(TaskNode *);
extern void *GetTaskPayload(TaskNode *);
TaskNode *PollAndReleaseDefinitionObjectTask(TaskNode *task)
{
    if (task != 0) {
        register u32 state asm("r0") = IsTaskStateTwo(task);
        if (state != 0)
            state = 1;
        /* Preserve the actual initialized numeric result before its LOW8 test. */
        asm("" : "+r" (state));
        if ((u8)state != 0) {
            RemoveCurrentGroupTask(task);
            return 0;
        }
        ((u8 *)GetTaskPayload(task))[0] = 1;
    }
    return task;
}
