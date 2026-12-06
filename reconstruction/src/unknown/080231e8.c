extern void RunCurrentUnitTasks(void);

void AdvanceUnitTaskSceneFrame(void) __asm__("SceneRegisteredRoot_000231E8");
void AdvanceUnitTaskSceneFrame(void)
{
    RunCurrentUnitTasks();
}
