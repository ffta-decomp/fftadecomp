typedef unsigned char u8;
struct BattleWorkspaceUnitView {
    u8 unknown_00[24];
    void *unit;
};
extern struct BattleWorkspaceUnitView *gBattleWorkspace;


void BindBattleWorkspaceUnit(void *unit)
{
    gBattleWorkspace->unit = unit;
}
