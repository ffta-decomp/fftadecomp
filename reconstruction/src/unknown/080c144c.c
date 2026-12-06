struct BattleSelection;
struct Actor;
extern struct BattleSelection gCurrentBattleSelection;
extern void InitializeBattleSelection(struct BattleSelection *selection, struct Actor *actor);

void InitializeCurrentBattleSelection(struct Actor *actor)
{
    InitializeBattleSelection(&gCurrentBattleSelection, actor);
}
