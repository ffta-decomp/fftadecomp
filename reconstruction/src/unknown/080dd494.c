#include "engine/tasks/task_tree.h"

extern u32 ReadBattleTargetRowCount(const void *);

u32 ReadDefinitionTargetRowCount(const void *record)
{
    return (u8)ReadBattleTargetRowCount(record);
}
