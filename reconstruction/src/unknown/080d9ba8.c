#include "engine/tasks/task_tree.h"

typedef signed short s16;

extern void *GetTaskPayload(TaskNode *);
extern void SetDefinitionObjectFlagFour(void *,u8);
void SetDefinitionTaskFlagFour(TaskNode *task,u8 enabled)
{
    void *payload = GetTaskPayload(task);
    SetDefinitionObjectFlagFour(((void **)payload)[1],enabled);
}
