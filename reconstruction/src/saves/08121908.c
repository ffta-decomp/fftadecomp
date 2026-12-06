#include "ffta/unsigned_types.h"
struct SceneLifecycleState {
    void *task_group;
    u32 unknown04;
    void *script_task;
    u8 phase;
};
struct ContentSaveView {
    u8 unknown0000[0x2192];
    u16 script_id;
    u8 unknown2194[8];
    u8 pending;
};
struct SceneSystemView { u8 unknown00; u8 script_active; };
extern struct ContentSaveView gSceneContentSave;
extern struct SceneLifecycleState *gSceneLifecycle;
extern struct SceneSystemView gSceneSystem;
extern u8 GetContentFlag21F(void);
extern void CopySaveHalfword2194To2192AndSetFlag21F(void);
extern void ClearContentFlag21F(void);
extern void CreateScenePool(void);
extern void InitializeSceneState(void);
extern void *CreateSceneScriptTask(u32);
extern void RunSceneTaskGroup(void *);
extern u32 PollSceneRecordHandle(void);
extern void ReleaseSceneRecordHandle(void);
extern void ClearSceneHandles(void);
extern void ShiftSceneContentQueue(void);
extern void ApplyQueuedSceneState(void);
extern void DestroySceneState(void);
extern void DestroyScenePool(void);
/* Symbol-only bindings to the original helpers and state objects. */



/* One lifecycle step per invocation; phase updates never redispatch here.
 * The callback's first argument is unused. Helpers can replace the global state. */
void AdvanceSceneScriptLifecycle(void *unused, u8 *step)
{
    void *script_task;
    switch (*step) {
    case 0:
        if (gSceneContentSave.pending != 0)
            CopySaveHalfword2194To2192AndSetFlag21F();
        goto ready;
    case 1:
        if ((u8)GetContentFlag21F() == 0)
            break;
        CreateScenePool();
        InitializeSceneState();
        script_task = CreateSceneScriptTask(gSceneContentSave.script_id);
        gSceneLifecycle->script_task = script_task;
        gSceneSystem.script_active = 1;
        *step = 2;
        break;
    case 2:
        if (gSceneLifecycle->phase != 0)
            *step = 3;
        RunSceneTaskGroup(gSceneLifecycle->task_group);
        PollSceneRecordHandle();
        break;
    case 3:
        RunSceneTaskGroup(gSceneLifecycle->task_group);
        ReleaseSceneRecordHandle();
        ClearSceneHandles();
        *step = 4;
        break;
    case 4: {
        register struct SceneSystemView *system asm("r0") = &gSceneSystem;
        u32 inactive;
        /* Keep the original initialized system base through its actual store. */
        asm("" : "+r"(system));
        inactive = 0;
        system->script_active = inactive;
        ClearContentFlag21F();
        ShiftSceneContentQueue();
        ApplyQueuedSceneState();
        DestroySceneState();
        DestroyScenePool();
    }
    ready:
        *step = 1;
        break;
    }
}
