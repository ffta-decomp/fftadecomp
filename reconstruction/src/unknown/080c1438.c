typedef unsigned char u8;
typedef unsigned int u32;
struct BattleSelection;
extern struct BattleSelection gCurrentBattleSelection;
extern u32 AdvanceBattleSelection(struct BattleSelection *selection);

u32 PollCurrentBattleSelection(void)
{
    return (u8)AdvanceBattleSelection(&gCurrentBattleSelection);
}
