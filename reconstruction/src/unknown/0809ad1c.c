#include "engine/tasks/task_tree.h"
struct BattleOwnerObjectPair {
    u8 unknown_00[84];
    void *primary_object;
    void *secondary_object;
};
typedef void (*BattleObjectStateOperation)(void *, u32);
extern BattleObjectStateOperation gBattleObjectStateOperation;

u32 VisitBattleOwnerObjectState(u32 owner_word, void *argument)
{
    struct BattleOwnerObjectPair *owner = (struct BattleOwnerObjectPair *)owner_word;
    u8 state = (u32)argument;
    gBattleObjectStateOperation(owner->primary_object, state);
    gBattleObjectStateOperation(owner->secondary_object, state);
    return 1;
}
