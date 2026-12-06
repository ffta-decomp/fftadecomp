#include "engine/tasks/task_group.h"
#include "ffta/unsigned_types.h"
extern struct TaskGroup gContentEntryTasks;
extern TaskCallback gContentEntryCallbacks[1];
extern u8 gContentEntryChildStates[1];
extern u8 gContentEntryContinuation;
extern void *gContentEntryAllocation;
extern u8 gContentEntryDisplayMode;
extern void InitializeContentEntryArena(void);
extern void DestroyContentEntryArena(void);
extern void *AllocateContentEntryBytes(u32);
extern void BindContentEntryDisplay(void *,u8);
extern void ConfigureContentEntryTasks(struct TaskGroup*,TaskCallback*,u8*,u32);
extern void AttachContentEntryTask(struct TaskGroup*,u8,TaskCallback);
extern void RunContentEntryTasks(struct TaskGroup*,u8);
extern void ResetContentEntryTasks(struct TaskGroup*);
extern void StepContentEntryChoice(u8,u8*);
extern void SetContentEntryMode(u16);
extern void ResetContentEntryDisplayControls(void);
extern void ActivateContentEntry(u16);
