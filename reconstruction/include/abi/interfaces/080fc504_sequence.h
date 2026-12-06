#ifndef WORKER6_FC504_SEQUENCE_H
#define WORKER6_FC504_SEQUENCE_H
#include "ffta/types.h"
typedef struct TaskNode TaskNode;
typedef struct EventRecord {
    u16 state;
    u16 unknown_02;
    void *source;
    u8 unknown_08[12];
    u16 ordinal;
    u16 mode;
    u32 unknown_18;
} EventRecord;
typedef void (*TaskCallback)(TaskNode *, EventRecord *, void *);
typedef struct Motion {
    s16 value;
    u8 unknown[10];
} Motion;
typedef struct SpawnWork {
    s16 x, y;
    u8 mode, ready, variant, direction;
    u8 target_count, unknown_09, delay, unknown_0b;
    u16 ordinal, unknown_0e;
    void *actor;
    void *resource;
    TaskNode *children[2];
    void *model;
    void *source;
    TaskNode *initial_child;
    TaskNode *position_child;
    TaskNode *sequence_child;
    Motion horizontal;
    Motion vertical;
} SpawnWork;
typedef char EventRecordIs28[sizeof(EventRecord) == 28 ? 1 : -1];
typedef char MotionIs12[sizeof(Motion) == 12 ? 1 : -1];
typedef char SpawnWorkIs76[sizeof(SpawnWork) == 76 ? 1 : -1];

extern void PrepareSource(void *);
extern u32 ReadSequenceDirection(void);
extern TaskNode *CreateInitialSequence(void *, const void *, u32, u32, u32, TaskNode *);
extern void AdvanceCurrentSequenceState(void);
extern TaskNode *PollInitialSequence(TaskNode *);
extern u32 CountSequenceTargets(void *);
extern TaskNode *CreatePositionSequence(void *, void **, u32, u32, u8 *, const void *, u32, u32, TaskNode *);
extern void *CopySequenceBytes(void *, const void *, u32);
extern void ReadSequencePosition(void *, s16 *, s16 *);
extern void SetSequenceObjectState(u32, u32, u32, s32, s32);
extern void *CreateSequenceActor(u32, const void *, u32, u32);
extern void SetSequenceActorMode(void *, u32);
extern void SetSequenceActorMirror(void *, u32);
extern u32 SequenceMask(u32);
extern void *CreateSequenceResource(const void *, TaskNode *);
extern TaskNode *CreateSecondarySequence(const void *, u32, u32, u32, TaskNode *);
extern u32 QueueSequenceTargets(void *, u32, u32, TaskNode *);
extern void InitializeSequenceMotion(Motion *, s32, s32, u32);
extern u32 IsSequenceMotionFinished(Motion *);
extern void AdvanceSequenceMotion(Motion *);
extern void SetSequenceActorPosition(u32, s32, s32);
extern u32 PollSequenceChildren(TaskNode **, u32);
extern void *ReadSequenceTarget(void *, u32);
extern TaskNode *CreateOppositePhaseTask(TaskCallback, u16, const EventRecord *, TaskNode *);
extern void SpawnTargetChild(TaskNode *, EventRecord *, void *);
extern void *PollSequenceResource(void *);
extern void ReleaseSequenceActor(void *, u32);

extern const void *const InitialResources[2];
extern const u8 InitialParameters[2];
extern const void *const ActorResources[2];
extern const u16 ActorParameters[2];
extern const u8 PositionSequenceData[];
extern const u8 SecondarySequenceData[];
extern const u8 SequenceResourceData[];
extern const s8 HorizontalOffsets[4];
extern const s8 VerticalOffsets[4];
extern volatile u16 SequenceDisplayShadow;
#endif
