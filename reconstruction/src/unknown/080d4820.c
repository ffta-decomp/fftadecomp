#include "engine/tasks/task_tree.h"

struct DefinitionPaletteParameter {
    u32 unknown_00[2];
    u16 parameter;
};
extern struct DefinitionPaletteParameter *GetTaskPayload(TaskNode *);

void SetDefinitionPaletteParameter(TaskNode *task,u16 parameter)
{
    GetTaskPayload(task)->parameter = parameter;
}
