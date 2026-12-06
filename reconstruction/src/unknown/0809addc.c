#include "engine/tasks/task_tree.h"
struct BattleUnitContextPrefix { u8 *unit; };
extern void ApplyEquippedItemStateBits(u8 *unit);
u32 VisitBattleContextEquipmentState(u32 owner_word, void *unused_argument)
{
    struct BattleUnitContextPrefix *context = (struct BattleUnitContextPrefix *)owner_word;
    ApplyEquippedItemStateBits(context->unit);
    return 1;
}
