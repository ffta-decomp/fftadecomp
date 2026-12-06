typedef unsigned int u32;
struct SelectedBattleActor;
struct BattlePhasePrefix { u32 unaccessed_word; struct SelectedBattleActor *actor; };
extern struct BattlePhasePrefix *gBattlePhase;
/* Both dereferences are unconditional, as in the original caller contract. */
struct SelectedBattleActor *GetContentContextPointerAt4(void)
{
    return gBattlePhase->actor;
}
