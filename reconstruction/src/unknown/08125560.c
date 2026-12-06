#define ADDRESS_0200F3AC 0x0200f3ac

extern void ReleaseNullableManagedWorkBuffer(void **buffer_cell);
extern void ReleasePublishedBattleRuntime(void);
extern void FinishBattleSceneTasks(void);

void ReleaseBattleSceneAndFinishTasks(void) __asm__("CoreRegion_00125560");
void ReleaseBattleSceneAndFinishTasks(void)
{
    ReleaseNullableManagedWorkBuffer((void **)ADDRESS_0200F3AC);
    ReleasePublishedBattleRuntime();
    FinishBattleSceneTasks();
}
