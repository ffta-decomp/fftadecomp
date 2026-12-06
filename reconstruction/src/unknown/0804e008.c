#include "engine/tasks/task_group.h"

extern struct TaskGroup gMenuTaskGroup;


TaskU8 CoreRegion_0004E008(void)
{
    return gMenuTaskGroup.slot_state[0];
}
