#include "engine/tasks/task_group.h"
#include "ffta/unsigned_types.h"
typedef signed short s16;
typedef signed int s32;
struct Content167Flow {
    u8 unknown_prefix[0xcd4];
    u8 transition[0x1474 - 0xcd4];
    u8 continuation;
    u8 unknown_1475[3];
    struct TaskGroup child_group;
    TaskCallback child_callbacks[1];
    u8 child_states[1];
    u8 unknown_148d[0x2fa0 - 0x148d];
};
typedef char Content167FlowSize[(sizeof(struct Content167Flow) == 0x2fa0) ? 1 : -1];
typedef char Content167ContinuationOffset[((u32)&((struct Content167Flow*)0)->continuation == 0x1474) ? 1 : -1];
typedef char Content167GroupOffset[((u32)&((struct Content167Flow*)0)->child_group == 0x1478) ? 1 : -1];
typedef char Content167CallbacksOffset[((u32)&((struct Content167Flow*)0)->child_callbacks == 0x1488) ? 1 : -1];
typedef char Content167StatesOffset[((u32)&((struct Content167Flow*)0)->child_states == 0x148c) ? 1 : -1];
typedef char Content167TransitionOffset[((u32)&((struct Content167Flow*)0)->transition == 0xcd4) ? 1 : -1];
extern struct Content167Flow *gContent167Flow;
extern u8 gContent167Supervisor;
extern u8 gContent167Display[], gContent167SecondaryDisplay[];
extern void (*const gContent167Clear)(u8*,s32);
extern struct Content167Flow *AllocateContent167Flow(u32);
extern void FreeContent167Flow(void*);
extern void ConfigureContent167Tasks(struct TaskGroup*,TaskCallback*,u8*,u32);
extern void AttachContent167Task(struct TaskGroup*,u8,TaskCallback);
extern void RunContent167Tasks(struct TaskGroup*,u8);
extern void StepContent167Choice(u8,u8*);
extern void ConfigureContent167Window(void*,void*,void*,s16,s16,u8);
extern void SetContent167Transition(u8*,u8);
extern void TickContent167Transition(u8*);
extern void ActivateContent167(u16);
extern void CommitContent167(void);
