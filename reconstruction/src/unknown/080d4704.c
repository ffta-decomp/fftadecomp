#include "engine/tasks/task_tree.h"

typedef signed char s8;
typedef signed short s16;

extern TaskNode *CreateTaskInCurrentGroup(TaskCallback,u16,const u32 *,TaskNode *);
extern void DefinitionPaletteCallback(TaskNode *,u16 *,void *);
TaskNode *CreateDefinitionPaletteTask(const void *sequence, TaskNode *parent)
{
    u32 event[7];
    ((u16 *)event)[10] = 0;
    event[1] = (u32)sequence;
    return CreateTaskInCurrentGroup(DefinitionPaletteCallback,24,event,parent);
}
