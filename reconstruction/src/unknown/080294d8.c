#include "ffta/unsigned_types.h"
struct BattleWorkspaceSelectionIndexView {
    u8 unknown_00[16];
    u16 selection_index;
};
extern struct BattleWorkspaceSelectionIndexView *gBattleWorkspaceSelection;


u32 ReadBattleWorkspaceSelection(void)
{
    return gBattleWorkspaceSelection->selection_index;
}
