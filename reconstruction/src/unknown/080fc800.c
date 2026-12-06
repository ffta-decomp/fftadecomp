#include "abi/interfaces/080fc800_approach_sequence.h"

u32 AdvanceActorTargetApproachSequence(TaskNode *, EventRecord *, ApproachWork *)
    __asm__("OriginalRegisteredActionQuestion_000FC800");

/* Preserve source and target actor identities, real countdown fallthrough,
 * three independent resource cells, and their callback-visible reloads. */
u32 AdvanceActorTargetApproachSequence(TaskNode *parent, EventRecord *event,
                                     ApproachWork *work)
{
    u16 state = event->state;
    switch (state) {
    case 0: {
        u16 mode = event->mode;
        void *source;
        u32 parameter;
        work->mode = mode;
        source = event->source;
        work->source = source;
        parameter = 4;
        if ((u8)mode != 0)
            parameter = 0;
        work->initial = CreateInitialSequence(source, InitialSequenceData,
                                               parameter, 0, state, parent);
        break;
    }
    case 1:
        AdvanceCurrentSequenceState();
        break;
    case 256: {
        TaskNode *child = PollInitialSequence(work->initial);
        u8 unavailable;
        work->initial = child;
        if (child != 0)
            break;
        unavailable = ReadSourceUnavailable(work->source);
        if (unavailable != 0) {
            event->state = 2;
            break;
        }
        work->ready_sequence = CreateActorReadySequence(work->source,
            &work->source_actor, 0x8007, 1, &work->ready, ReadySequenceData,
            5, unavailable, parent);
        event->state++;
        break;
    }
    case 257:
        if (work->ready == 0)
            break;
        ApplySourceTransition(work->source, 0);
        work->timer = 30;
        event->state++;
        /* Original FALLTHROUGH: the new timer reaches 29 on this invocation. */
    case 258: {
        u8 busy;
        void *target;
        u32 direction;
        u16 original_x, start_x, start_y;
        void *resource;
        if (work->timer != 0) {
            u32 remaining = work->timer - 1;
            work->timer = remaining;
            if ((u16)remaining != 0)
                break;
        }
        busy = QueryDefinitionReadiness();
        if (busy != 0)
            break;
        if ((u8)CheckSourceStage(work->source, 0) == 0) {
            event->state = 2;
            break;
        }
        target = ReadSequenceTarget(work->source, 0);
        work->projected_actor = ProjectActorWithDefaultTransition(target,
                                                    &work->x, &work->y, 0);
        /* This is the SOURCE actor output from the ready sequence, distinct
         * from the target projection return just published in work. */
        if ((u8)ReadActorFlag15(work->source_actor) != 0)
            work->y = work->y - 8;
        direction = ReadActorSignedDirection(work->source_actor);
        work->direction = direction;
        original_x = work->x;
        start_x = original_x + 96;
        start_y = work->y - 96;
        if ((u8)direction > 1)
            start_x = original_x - 96;
        resource = CreatePositionedResource(PrimaryResourceData, 0,
            (s16)start_x, (s16)start_y, 0x3F6, 6, busy, busy);
        work->primary_resource = resource;
        ConfigureResourceOptionA(resource, 1);
        if (work->direction > 1)
            ConfigureResourceOptionB(work->primary_resource, 1);
        InitializeDefinitionRamp(&work->x_ramp, (s16)start_x, (s16)work->x, 25);
        InitializeDefinitionRamp(&work->y_ramp, (s16)start_y, (s16)work->y, 25);
        work->target_sequence = CreateTargetSequence(target, TargetSequenceData,
                                                       12, 25, 20, parent, 25);
        work->secondary = CreateSecondarySequence(SecondarySequenceData, 1, 4, 0, parent);
        event->state++;
        break;
    }
    case 259: {
        u8 thresholds[3];
        DefinitionRamp *x_ramp, *y_ramp;
        register DefinitionRamp *prepared_x __asm__("r5");
        register DefinitionRamp *prepared_y __asm__("r4");
        void **children;
        u8 index;
        u32 zero;
        void *resource;
        CopyBytes(thresholds, ThresholdSource, 3);
        prepared_x = &work->x_ramp;
        __asm__("" : "+r"(prepared_x));
        AdvanceDefinitionRamp(prepared_x);
        prepared_y = &work->y_ramp;
        __asm__("" : "+r"(prepared_y));
        AdvanceDefinitionRamp(prepared_y);
        SetResourceCoordinates(work->primary_resource, (s16)prepared_x->value,
                               (s16)prepared_y->value, 0);
        index = 0;
        /* Actual preparation pointers survive the three calls in R5/R4;
         * their separate snapshots remain live across the following loop. */
        __asm__("" : "+r"(prepared_x), "+r"(prepared_y));
        x_ramp = prepared_x;
        y_ramp = prepared_y;
        children = work->children;
        do {
            void **cell = &children[index];
            void *child = *cell;
            if (child == 0 && (s16)y_ramp->value >= thresholds[index]) {
                u16 base_x = x_ramp->value;
                u16 x = base_x + 3;
                u16 y = y_ramp->value + 6;
                if (work->direction > 1)
                    x = base_x - 3;
                resource = CreatePositionedResource(BurstResourceData, 1,
                    (s16)x, (s16)y, 0x3D5, 7, (u32)child, (u32)child);
                *cell = resource;
                if (work->direction > 1)
                    ConfigureResourceOptionB(resource, 1);
                CommitResource(*cell);
            }
            index++;
        } while (index < 3);
        if ((u8)IsDefinitionRampComplete(x_ramp) == 0)
            break;
        RemoveDefinitionResource(work->primary_resource);
        zero = 0;
        work->primary_resource = (void *)zero;
        resource = CreatePositionedResource(FinalResourceData, 0,
            (s16)work->x, (s16)work->y, 0x368, 7, zero, zero);
        work->final_resource = resource;
        if (work->direction > 1)
            ConfigureResourceOptionB(resource, 1);
        CommitResource(work->final_resource);
        work->palette_sequence = CreateDefinitionPaletteTask(PaletteSequenceData, parent);
        event->state++;
        break;
    }
    case 260:
        if ((u8)IsActorSequenceFinished(work->source_actor) != 0) {
            TaskNode *palette;
            void *target;
            PollAndReleaseDefinitionWorkset(work->children, 3);
            work->final_resource = PollFinalResource(work->final_resource);
            palette = PollPaletteSequence(work->palette_sequence);
            work->palette_sequence = palette;
            if (palette != 0)
                break;
            target = PollTargetSequence(work->target_sequence);
            work->target_sequence = target;
            if (target != 0)
                break;
            event->state = 2;
        }
        break;
    }
    return 0;
}
