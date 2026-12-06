#include "engine/tasks/task_group.h"
#include "ffta/unsigned_types.h"
typedef signed int s32;

struct Content167PairedFlow {
    u8 unknown_prefix[0xcd4];
    u8 continuation;
    u8 unknown_cd5[3];
    struct TaskGroup child_group;
    TaskCallback child_callbacks[2];
    u8 child_states[2];
    u8 unknown_cf2[0x1414 - 0xcf2];
    u8 transition[0x3404 - 0x1414];
};
typedef char Content167PairedSize[(sizeof(struct Content167PairedFlow) == 0x3404) ? 1 : -1];
typedef char Content167PairedGroup[((u32)&((struct Content167PairedFlow*)0)->child_group == 0xcd8) ? 1 : -1];
typedef char Content167PairedCallbacks[((u32)&((struct Content167PairedFlow*)0)->child_callbacks == 0xce8) ? 1 : -1];
typedef char Content167PairedStates[((u32)&((struct Content167PairedFlow*)0)->child_states == 0xcf0) ? 1 : -1];
typedef char Content167PairedTransition[((u32)&((struct Content167PairedFlow*)0)->transition == 0x1414) ? 1 : -1];
extern struct Content167PairedFlow *gContent167PairedFlow;
extern u8 gContent167Supervisor;
extern void (*const gContent167Clear)(u8*,s32);
extern struct Content167PairedFlow *AllocateContent167Flow(u32);
extern void FreeContent167Flow(void*);
extern void ConfigureContent167Tasks(struct TaskGroup*,TaskCallback*,u8*,u32);
extern void AttachContent167Task(struct TaskGroup*,u8,TaskCallback);
extern void RunContent167Tasks(struct TaskGroup*,u8);
extern void StepContent167ChildOne(u8,u8*);
extern void StepContent167ChildZero(u8,u8*);
extern void SetContent167Transition(u8*,u8);
extern void TickContent167Transition(u8*);
extern void ActivateContent167(u16);
extern void CommitContent167(void);
