/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/08111A5C.c
 * Original SHA-256: 877922d4f34d444bed72bbd539aa654a0a7c46cf8f8089504fe1c470b6c90cc6
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
#include "abi/upstream/shubshub/ffta.h"

enum TimedPieceConvergenceCount { TIMED_PIECE_COUNT = 28 };

struct Descriptor {
    u16 phase;
    u16 unknown_02;
    struct Actor *actor;
};

struct Actor {
    void *object;
};

struct InterpolationState {
    s16 current;
    s16 remaining;
    s16 error;
    s16 step;
    s16 period;
    s16 distance;
};

struct Payload {
    u16 counter;
    u16 delay;
    u32 unknown_04;
    struct Actor *actor;
    void *center_object;
    void *pieces[TIMED_PIECE_COUNT];
    struct InterpolationState actor_y;
    struct InterpolationState x_motion[TIMED_PIECE_COUNT];
    struct InterpolationState y_motion[TIMED_PIECE_COUNT];
    void *stage_task;
};

struct TimedPieceDefinition {
    u8 time;
    u8 resource_index;
    s16 x;
    s16 y;
    u16 unknown_06;
};

extern const u8 gPieceConvergenceStageSequence[] __asm__("data_083A33C4");
extern const u8 gPieceConvergenceObjectResource[] __asm__("data_08504D8C");
extern const struct TimedPieceDefinition gTimedPieceDefinitions[] __asm__("data_083A33F8");
extern void InitializeDefinitionRamp(struct InterpolationState *, s16, s16, s16) __asm__("func_080E0608");
extern u8 IsDefinitionRampComplete(struct InterpolationState *) __asm__("func_080E0690");
extern void AdvanceDefinitionRamp(struct InterpolationState *) __asm__("func_080E064C");
extern void SetDefinitionResourceCoordinates(void *, s16, s16, u8) __asm__("func_080107D4");
extern void *CreateDefinitionStageTask(const void *, u8, u16, u16, void *) __asm__("func_080DFD8C");
extern void *CreateDefinitionResourceObject(const void *, u16, s16, s16, u16, u8, u8, u32) __asm__("func_080D5CC0");
extern void UnlinkDefinitionObjectListNode(void *) __asm__("func_08011428");
extern void *PollAndReleaseDefinitionObject(void *) __asm__("func_08011484");
extern u8 PollAndReleaseDefinitionWorkset(void **, u8) __asm__("func_080D5F24");

enum TimedPieceConvergencePhase {
    PIECE_CONVERGENCE_INITIALIZE = 0,
    PIECE_CONVERGENCE_IDLE = 1,
    PIECE_CONVERGENCE_WAIT_START = 0x100,
    PIECE_CONVERGENCE_UPDATE = 0x101,
    PIECE_CONVERGENCE_COMPLETE = 2
};

/* Complete target: [0x08111A5C, 0x08111C7C), 544 bytes. */
u32 StepTimedDefinitionPieceConvergence(void *task, struct Descriptor *descriptor, struct Payload *payload) __asm__("func_08111A5C");
u32 StepTimedDefinitionPieceConvergence(void *task, struct Descriptor *descriptor, struct Payload *payload)
{
    u8 index;

    switch (descriptor->phase) {
    case PIECE_CONVERGENCE_INITIALIZE:
        payload->actor = descriptor->actor;
        InitializeDefinitionRamp(&payload->actor_y, 64, 64, 20);
        payload->counter = 30;
        break;
    case PIECE_CONVERGENCE_IDLE:
        break;
    case PIECE_CONVERGENCE_WAIT_START:
        if (!IsDefinitionRampComplete(&payload->actor_y)) {
            AdvanceDefinitionRamp(&payload->actor_y);
            SetDefinitionResourceCoordinates(payload->actor->object, 120, payload->actor_y.current, 0);
        } else if (--payload->counter == 0) {
            payload->stage_task = CreateDefinitionStageTask(gPieceConvergenceStageSequence, 1, 4, 0, task);
            payload->delay = 30;
            descriptor->phase++;
        }
        break;
    case PIECE_CONVERGENCE_UPDATE:
        if (payload->delay != 0) {
            if (--payload->delay == 0)
                payload->center_object = CreateDefinitionResourceObject(gPieceConvergenceObjectResource, 2, 120, 124,
                                               0x30B, 8, 0, 0);
        }
        for (index = 0; index < TIMED_PIECE_COUNT; index++) {
            if (payload->pieces[index] != 0) {
                if (IsDefinitionRampComplete(&payload->x_motion[index])) {
                    UnlinkDefinitionObjectListNode(payload->pieces[index]);
                    payload->pieces[index] = 0;
                } else {
                    AdvanceDefinitionRamp(&payload->x_motion[index]);
                    AdvanceDefinitionRamp(&payload->y_motion[index]);
                    SetDefinitionResourceCoordinates(payload->pieces[index],
                        payload->x_motion[index].current,
                        payload->y_motion[index].current, 0);
                }
            }
        }
        for (index = 0; index < TIMED_PIECE_COUNT; index++) {
            if (payload->counter == gTimedPieceDefinitions[index].time) {
                const struct TimedPieceDefinition *definition = &gTimedPieceDefinitions[index];
                payload->pieces[index] = CreateDefinitionResourceObject(gPieceConvergenceObjectResource,
                    definition->resource_index, definition->x, definition->y,
                    0x30B, 8, 0, 0);
                InitializeDefinitionRamp(&payload->x_motion[index], definition->x, 120, 24);
                InitializeDefinitionRamp(&payload->y_motion[index], definition->y, 124, 24);
            }
        }
        payload->counter++;
        payload->center_object = PollAndReleaseDefinitionObject(payload->center_object);
        if (payload->center_object == 0 &&
            payload->counter >= gTimedPieceDefinitions[27].time + 24 &&
            PollAndReleaseDefinitionWorkset(payload->pieces, TIMED_PIECE_COUNT))
            descriptor->phase = PIECE_CONVERGENCE_COMPLETE;
        break;
    }
    return 0;
}
