#include "abi/interfaces/080fc504_sequence.h"

u32 AdvanceTargetSpawnMotionSequence(TaskNode *, EventRecord *, SpawnWork *)
    __asm__("OriginalRegisteredActionQuestion_000FC504");

/* The input event and each constructed child event have seven words. The 36
 * passed to the task constructor is the child's work allocation, not a copy
 * extent. Leave the original unwritten child-event fields unwritten. */
u32 AdvanceTargetSpawnMotionSequence(TaskNode *parent, EventRecord *event,
                                   SpawnWork *work)
{
    u16 state = event->state;
    switch (state) {
    case 0: {
        u32 direction;
        u32 parameter;
        work->mode = event->mode;
        work->source = event->source;
        PrepareSource(work->source);
        direction = ReadSequenceDirection();
        work->direction = direction;
        if ((u8)direction == 0 || (u8)direction == 3)
            work->variant = state;
        else
            work->variant = 1;
        parameter = InitialParameters[work->variant];
        if (work->mode != 0)
            parameter = 0;
        work->initial_child = CreateInitialSequence(work->source,
            InitialResources[work->variant], parameter, 1, 0, parent);
        break;
    }
    case 1:
        AdvanceCurrentSequenceState();
        break;
    case 256: {
        TaskNode *child = PollInitialSequence(work->initial_child);
        u32 mode;
        work->initial_child = child;
        if (child != 0)
            break;
        mode = work->mode;
        if (mode != 0) {
            work->target_count = CountSequenceTargets(work->source);
            work->delay = 1;
            event->state = 258;
        } else {
            work->position_child = CreatePositionSequence(work->source,
                &work->model, 0x8007, 1, &work->ready, PositionSequenceData,
                5, mode, parent);
            work->ordinal = 10;
            event->state++;
        }
        break;
    }
    case 257: {
        s8 horizontal_offsets[4];
        s8 vertical_offsets[4];
        u32 remaining;
        void *actor;
        u32 mask;
        u32 target_count;
        CopySequenceBytes(horizontal_offsets, HorizontalOffsets, 4);
        CopySequenceBytes(vertical_offsets, VerticalOffsets, 4);
        if (work->ready == 0)
            break;
        remaining = work->ordinal;
        if (remaining != 0) {
            remaining--;
            work->ordinal = remaining;
            if ((u16)remaining != 0)
                break;
        }
        ReadSequencePosition(work->model, &work->x, &work->y);
        SetSequenceObjectState(0, 2, 0, work->x, work->y);
        actor = CreateSequenceActor(0, ActorResources[work->variant],
                                    ActorParameters[work->variant], 6);
        work->actor = actor;
        SetSequenceActorMode(actor, 1);
        if (work->direction > 1)
            SetSequenceActorMirror(work->actor, 1);
        mask = SequenceMask(2);
        {
            /* Original FC686..68A accumulates in the loaded shadow value.
             * The mask result in R0 is an input, not the overwritten result. */
            register u32 merged_shadow __asm__("r1") =
                SequenceDisplayShadow | mask;
            __asm__("" : "+r"(merged_shadow));
            SequenceDisplayShadow = merged_shadow;
        }
        work->resource = CreateSequenceResource(SequenceResourceData, parent);
        work->sequence_child = CreateSecondarySequence(SecondarySequenceData,
                                                       1, 4, 0, parent);
        target_count = QueueSequenceTargets(work->source, 0, 20, parent);
        work->target_count = target_count;
        if ((u8)target_count == 0) {
            event->state = 259;
        } else {
            InitializeSequenceMotion(&work->horizontal, work->x,
                (s16)((u16)work->x + horizontal_offsets[work->direction]), 20);
            InitializeSequenceMotion(&work->vertical, work->y,
                (s16)((u16)work->y + vertical_offsets[work->direction]), 20);
            work->delay = 20;
            event->state++;
        }
        break;
    }
    case 258: {
        Motion *horizontal = &work->horizontal;
        TaskNode **children;
        u32 delay;
        EventRecord child_event;
        u32 ordinal;
        u32 child_slot_address;
        TaskNode *child;
        register EventRecord *child_payload __asm__("r4");
        if ((u8)IsSequenceMotionFinished(horizontal) == 0) {
            AdvanceSequenceMotion(horizontal);
            AdvanceSequenceMotion(&work->vertical);
            SetSequenceActorPosition(0, work->horizontal.value,
                                       work->vertical.value);
        }
        children = work->children;
        PollSequenceChildren(children, 2);
        delay = work->delay - 1;
        work->delay = delay;
        if ((u8)delay != 0)
            break;
        /* Native FC770 defines the retained payload address before the
         * ordinal load. It survives the target-query call and feeds creation. */
        child_payload = &child_event;
        __asm__("" : "+r"(child_payload));
        ordinal = work->ordinal;
        child_payload->ordinal = ordinal;
        child_payload->source = ReadSequenceTarget(work->source, (u8)ordinal);
        /* The ordinal's extent is supplied by the original target count. The
         * two polled slots alone do not establish a maximum write index. */
        /* The constructor invokes the child immediately. Reload the ordinal
         * and form the destination only after that callback has returned. */
        child = CreateOppositePhaseTask(SpawnTargetChild, 36, child_payload, parent);
        child_slot_address = (u32)children + 4u * work->ordinal;
        *(TaskNode **)child_slot_address = child;
        work->delay = 30;
        {
            /* This full-word increment is stored before LOW16 comparison.
             * It is a new value, distinct from the pre-callback query ordinal. */
            register u32 next_ordinal __asm__("r0") = work->ordinal + 1;
            __asm__("" : "+r"(next_ordinal));
            work->ordinal = next_ordinal;
            if ((u16)next_ordinal == work->target_count)
                event->state++;
        }
        break;
    }
    case 259:
        if ((u8)PollSequenceChildren(work->children, 2) != 0) {
            void *remaining = PollSequenceResource(work->resource);
            work->resource = remaining;
            if (remaining == 0) {
                u32 mask = SequenceMask(2);
                SequenceDisplayShadow &= ~mask;
                ReleaseSequenceActor(work->actor, 0);
                work->actor = remaining;
                event->state = 2;
            }
        }
        break;
    }
    return 0;
}
