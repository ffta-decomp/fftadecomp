typedef unsigned char u8;
struct TurnSelectionWorkspace {
    u8 unknown_0000[24];
    void *selected_unit;
};
extern struct TurnSelectionWorkspace *gTurnSelectionWorkspace;

void *GetSelectedBattleUnit(void)
{
    return gTurnSelectionWorkspace->selected_unit;
}
