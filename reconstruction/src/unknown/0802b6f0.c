struct TaskGroup;
struct UnitTaskGroupView { struct TaskGroup *group; };
extern struct UnitTaskGroupView *gCurrentUnitTasks;
extern void RunUnitTaskTree(struct TaskGroup *group);

void RunCurrentUnitTasks(void) __asm__("SceneRegisteredRoot_0002B6F0");
void RunCurrentUnitTasks(void)
{
    if (gCurrentUnitTasks != 0 && gCurrentUnitTasks->group != 0)
        RunUnitTaskTree(gCurrentUnitTasks->group);
}
