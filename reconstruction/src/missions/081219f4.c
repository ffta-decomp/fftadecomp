/* Method-local interface declarations from the frozen build. */
#ifndef SCENE171_FLOW_INTERFACES_H
#define SCENE171_FLOW_INTERFACES_H
#include "ffta/unsigned_types.h"
typedef struct SceneRootView { u32 fields0[2]; void *task; } SceneRootView;
typedef struct TaskPayloadView { u32 fields0[2]; u32 field8; } TaskPayloadView;
typedef struct FlowSupervisorView { u8 fields0[148]; u16 flags; } FlowSupervisorView;
extern SceneRootView *gScene171Root;
extern FlowSupervisorView gScene171Supervisor;
extern u8 GetContentFlag21F(void);
extern void CopySaveHalfword2194To2192AndSetFlag21F(void);
extern void *CreateSceneScriptTask_0812237C(u32 script_id);
extern TaskPayloadView *GetSceneTaskPayload(void *task);
extern void InitializeContentSelection(u16 content_id);
#endif


void ResumeScene171FromContentFlag(void)
{
    if (GetContentFlag21F()) {
        if (gScene171Root != 0 && gScene171Root->task != 0)
            GetSceneTaskPayload(gScene171Root->task)->field8 = 0;
        CreateSceneScriptTask_0812237C(171);
    } else {
        InitializeContentSelection(171);
        CopySaveHalfword2194To2192AndSetFlag21F();
    }
    gScene171Supervisor.flags |= 1024;
}
