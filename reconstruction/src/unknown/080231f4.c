#define ADDRESS_0200F3AC 0x0200f3ac

struct BattleActionRegistry;
struct SceneTaskRecord;
extern void ProcessSceneTaskRecord(struct SceneTaskRecord *record);
extern struct BattleActionRegistry *GetBattleActionRegistry(void);
extern void UpdateBattleActionSlots(struct BattleActionRegistry *registry);
extern void UpdateEnabledBattleTree(void);
extern void ProcessScheduledSceneObjects(void);

/* The second registry query is a distinct live read in the original task. */
void UpdateRegisteredBattleSceneTask(void)
{
    ProcessSceneTaskRecord((struct SceneTaskRecord *)ADDRESS_0200F3AC);
    if (GetBattleActionRegistry() != 0)
        UpdateBattleActionSlots(GetBattleActionRegistry());
    UpdateEnabledBattleTree();
    ProcessScheduledSceneObjects();
}
