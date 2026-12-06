#include "engine/tasks/task_tree.h"

struct BattleUnitFieldView;
struct DefinitionUnitRecordPrefix { const struct BattleUnitFieldView *unit; };
extern u32 ReadUnitField(const struct BattleUnitFieldView *,u8);
u32 ReadDefinitionUnitFieldThree(const struct DefinitionUnitRecordPrefix *record)
{
    return (u16)ReadUnitField(record->unit,3);
}
