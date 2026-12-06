#include "abi/interfaces/080fe2e8_driver_sequence_arrays.h"

u32 OriginalRegisteredActionQuestion_000FE2E8(TaskNode *, EventRecord *, SequenceWork *)
    ;

/* Both templates are genuine seven-word objects, with only the original
 * supplied fields initialized. The constructor synchronously invokes a child;
 * later observations therefore reload the parent's callback-visible fields. */
u32 OriginalRegisteredActionQuestion_000FE2E8(TaskNode *parent, EventRecord *event,
                                     SequenceWork *work)
{
    u16 state = event->state;
    switch (state) {
    case 0: {
        u32 parameter;
        u16 mode = event->mode;
        void *source;
        work->mode = mode;
        source = event->source;
        work->source = source;
        parameter = 4;
        if ((u8)mode != 0)
            parameter = 0;
        work->initial_child = CreateInitialSequence(source, InitialSequenceData,
                                                   parameter, 0, state, parent);
        break;
    }
    case 1:
        AdvanceCurrentSequenceState();
        break;
    case 256: {
        TaskNode *child = PollInitialSequence(work->initial_child);
        u8 unavailable;
        ActorModel *model;
        WorldPosition3 *from;
        u32 phase_work;
        WorldPosition3 *to;
        u8 has_targets;

        DriverEvent child_event;
        work->initial_child = child;
        if (child != 0)
            break;
        unavailable = ReadSourceUnavailable(work->source);
        if (unavailable != 0) {
            event->state = 2;
            break;
        }
        model = ResolveSourceModel(work->source);
        work->model = model;
        work->ready_child = CreateReadySequence(model, &work->ready, 0, 2,
            unavailable, unavailable, unavailable, parent);
        ReadModelPosition(work->model,
            ({ phase_work = (u32)&work->from;

               &(*(WorldPosition3 *)phase_work)[0]; }), &work->from[1], &work->from[2]);
        has_targets = CountSequenceTargets(work->source);
        from = (WorldPosition3 *)phase_work;
        if (has_targets != 0) {
            void *target = ReadTargetModel(work->source, 0);
            work->target = target;
            phase_work += 8;
            ReadTargetPosition(target, &(*(WorldPosition3 *)phase_work)[0], &work->to[1],
                               &work->to[2]);
            to = (WorldPosition3 *)phase_work;
        } else {
            ReadFallbackPosition(work->source,
                &(*(WorldPosition3 *)(phase_work = (u32)&work->to))[0], &work->to[1], &work->to[2]);
            to = (WorldPosition3 *)phase_work;
        }
        /* Actual initialized cursor remains R4 through both OUT arms; the
         * final destination snapshot survives the two following helpers. */

        phase_work = ReadActorSignedDirection(work->model);
        /* Capture the helper's full physical return before LOW8 normalization.
         * Native R4 first holds that result, then its truncated byte value. */

        /* Original updates its full working word through both shifts. */
        phase_work <<= 24;
        phase_work >>= 24;
        child_event.selector = ReadSourceSelector(work->source);
        /* Destination formation belongs to this halfword assignment; its
         * RHS updates the same full working word in the original order. */
        child_event.direction =
            (phase_work <<= 24, phase_work = (s32)phase_work >> 24);
        child_event.from = from;
        child_event.to = to;
        work->driver = CreateOppositePhaseTask(DriverSequenceCallback, 536,
                                               &child_event, parent);
        event->state++;
        break;
    }
    case 257: {
        TargetRecord *target;
        TilePosition3 current;
        if ((ReadTaskState(work->driver) << 16) != (259u << 16))
            break;
        target = ReadSequenceTarget(work->source, 0);
        if (target->kind == 6)
            work->special = 1;
        if (work->special != 0) {
            DriverWork *driver = ReadDriverWork(work->driver);
            u16 adjusted_parameter = driver->parameter20 + 18;
            ReadModelPhysicalPosition(work->model, &current[0], &current[1],
                                        &current[2]);
            /* The helper writes halfwords; this caller observes only the low
             * physical bytes of X and Z, exactly as the original LDRBs. */
            work->special_child = CreateSpecialTargetSequence(target, 0x3D1, 6,
                *(u8 *)&current[0], *(u8 *)&current[2], adjusted_parameter, parent);
        }
        SetActorSequenceState(work->model, 152);
        event->state++;
        break;
    }
    case 258:
        if (work->ready != 0) {
            DriverWork *driver;
            SetTaskState(work->driver, 260);
            driver = ReadDriverWork(work->driver);
            StopDriverChannel(driver->channel);
            ConfigureDriverActor(driver->actor, 1);
            ApplySourceTargetStage(work->source, work->target);
            work->secondary_child = CreateSecondarySequence(SecondarySequenceData,
                                                             1, 4, 0, parent);
            event->state++;
        }
        break;
    case 259: {
        TaskNode *child = PollSequenceTask(work->driver);
        EventRecord child_event;
        work->driver = child;
        if (child != 0)
            break;
        child_event.source = ReadSequenceTarget(work->source, 0);
        if (work->target != 0) {
            if (work->special == 0)
                work->followup = CreateOppositePhaseTask(TargetFollowupCallback,
                                                          36, &child_event, parent);
        } else {
            ApplySourceStage(work->source, 0);
        }
        event->state++;
        break;
    }
    case 260:
        if ((u8)IsActorSequenceFinished(work->model) != 0) {
            TaskNode *followup = PollSequenceTask(work->followup);
            work->followup = followup;
            if (followup == 0) {
                void *special = PollSpecialTargetSequence(work->special_child);
                work->special_child = special;
                if (special == 0)
                    event->state = 2;
            }
        }
        break;
    }
    return 0;
}
