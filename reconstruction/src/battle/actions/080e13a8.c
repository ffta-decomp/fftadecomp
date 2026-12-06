#include "ffta/unsigned_types.h"
typedef struct TaskNode TaskNode;

typedef signed char s8;
typedef signed short s16;
struct DefinitionEvent {
    u16 state;
    u16 unknown_02;
    void *record;
    void *source_record;
    u32 unknown_0c[2];
    u16 type;
    u16 subtype;
    u16 unknown_18;
    u16 unknown_1a;
};
struct DirectionalDefinitionState {
    u16 delay;
    u8 type;
    u8 completion_ready;
    u32 unknown_04;
    void *record;
    union { void *resource; u32 position_output[4]; } output;
    TaskNode *position_task;
    u32 unknown_20;
    TaskNode *record_task;
    TaskNode *setup_task;
    void *source_record;
};
struct PointOffset { u16 x; u16 y; };
struct PointOffsets { struct PointOffset entries[4]; };
struct ResourceOffset { u16 x; u16 y; u16 z; u16 unknown_06; };
struct ResourceOffsets { struct ResourceOffset entries[4]; };
struct DefinitionResourceHeader;
typedef char DefinitionEventMustBe28Bytes[sizeof(struct DefinitionEvent)==28?1:-1];
typedef char DirectionalDefinitionStateMustBe48Bytes[sizeof(struct DirectionalDefinitionState)==48?1:-1];
typedef char PointOffsetsMustBe16Bytes[sizeof(struct PointOffsets)==16?1:-1];
typedef char ResourceOffsetsMustBe32Bytes[sizeof(struct ResourceOffsets)==32?1:-1];
extern void ApplyDefinitionRecordCurrentValue(void *,u16);
extern void RestoreActorMotionPresentation(void *);
extern TaskNode *CreateDefinitionRecordTask(void *,u8 *,u8,s8,u8,u8,u16,TaskNode *);
extern TaskNode *CreateDefinitionStageTask(const void *,u8,u16,u16,TaskNode *);
extern int ReadActorSignedDirection(const void *);
extern void *CopyDefinitionBytes(void *,const void *,u32);
extern void CopyDefinitionRecordCoordinates(const void *,u16 *,u16 *,u16 *);
extern void ProjectDefinitionRecordPosition(const void *,s16 *,s16 *);
/* The native entry consumes low halves; this caller passes signed coordinates. */
extern void *CreatePositionedDefinitionResource(const struct DefinitionResourceHeader *,
                                               int,s16,s16,s16,u16,u8);
extern void SetDefinitionObjectSortKey(void *,s16);
extern void SetDefinitionObjectOption(void *,u8);
extern TaskNode *CreatePositionedDefinitionTaskAtPoint(s16,s16,int,u8,u32,
                                                      void *,const void *,TaskNode *);
extern void *PollAndReleaseDefinitionObject(void *);
extern TaskNode *PollAndReleasePositionedDefinitionTask(TaskNode *);
extern void CopyOrFillHalfwords(const void *,void *,u32);
extern void CopyOrFillFastWords(const void *,void *,u32);
extern const s8 gDefinitionDirectionOrder[4];
extern const u8 gDefinitionDirectionOptions[4];
extern const struct PointOffsets gDefinitionPointOffsets;
extern const struct ResourceOffsets gDefinitionResourceOffsets;
extern const struct DefinitionResourceHeader gDefinitionResourceTypeSeven;
extern const struct DefinitionResourceHeader gDefinitionResourceTypeSeventeen;
extern const u8 gDefinitionPositionCounts[];
extern const void *const gDefinitionPositionSequences[];
extern const u8 gDefinitionEarlySetupSequence[];
extern const u8 gDefinitionTypeSetupSequences[];
extern u8 gDefinitionShadows[];
extern u8 gDefinitionTileTail[];

u32 AdvanceDirectionalDefinitionStage(TaskNode *,struct DefinitionEvent *,
                                      struct DirectionalDefinitionState *)
    __asm__("RemainingBand43_000E13A8");

u32 AdvanceDirectionalDefinitionStage(TaskNode *task,struct DefinitionEvent *event,
                                      struct DirectionalDefinitionState *payload)
{
    /* Original distinct four-byte tables occupy the first two stack homes.
     * In the later, mutually exclusive cleanup phases, their actual bytes
     * are reused as two halfword fill sources and one word fill source. */
    s8 direction_order[4];
    u8 direction_options[4];
    switch (event->state) {
    case 0:
        payload->type = event->type;
        payload->record = event->record;
        payload->source_record = event->source_record;
        break;
    case 1:
        break;
    case 256:
        switch (payload->type) {
        case 7:
            ApplyDefinitionRecordCurrentValue(payload->record,156);
            payload->delay = 20;
            break;
        case 11:
            RestoreActorMotionPresentation(payload->record);
            payload->delay = 8;
            break;
        case 17:
            ApplyDefinitionRecordCurrentValue(payload->record,84);
            payload->record_task = CreateDefinitionRecordTask(
                payload->record,&payload->completion_ready,1,2,0,32,0,task);
            payload->setup_task = CreateDefinitionStageTask(gDefinitionEarlySetupSequence,1,4,0,task);
            break;
        }
        event->state++;
        break;
    case 257: {
        u32 direction;
        if (payload->delay != 0) {
            payload->delay--;
            if (payload->delay != 0)
                break;
        }
        if (payload->record_task != 0 && payload->completion_ready == 0)
            break;
        direction = (u8)ReadActorSignedDirection(payload->record);
        switch (payload->type) {
        case 7: {
            s16 type_seven_x;
            s16 type_seven_y;
            s16 type_seven_z;
            register u32 next_state asm("r4");
            CopyDefinitionBytes(direction_order,gDefinitionDirectionOrder,4);
            CopyDefinitionBytes(direction_options,gDefinitionDirectionOptions,4);
            CopyDefinitionRecordCoordinates(payload->record,(u16 *)&type_seven_x,
                                              (u16 *)&type_seven_y,(u16 *)&type_seven_z);
            payload->output.resource = CreatePositionedDefinitionResource(
                &gDefinitionResourceTypeSeven,0,type_seven_x,type_seven_y,type_seven_z,996,6);
            SetDefinitionObjectSortKey(payload->output.resource,direction_order[(s8)direction]);
            SetDefinitionObjectOption(payload->output.resource,direction_options[(s8)direction]);
            /* The direction index is dead after the option call.  The original
             * type-seven path defines its state value in that saved R4 now,
             * independently of type seventeen's later R0 definition. */
            next_state = 258;
            asm("" : "+r" (next_state));
            event->state = next_state;
            break;
        }
        case 11: {
            struct PointOffsets point_offsets;
            u16 type_eleven_x;
            u16 type_eleven_y;
            register u32 positioned_x asm("r0");
            register u32 positioned_y asm("r1");
            register u32 projected_out_x asm("r5");
            register u32 projected_out_y asm("r6");
            point_offsets = gDefinitionPointOffsets;
            ProjectDefinitionRecordPosition(payload->record,(s16 *)&type_eleven_x,
                                              (s16 *)&type_eleven_y);
            /* Each original row value is read before its independent OUT
             * value, then captured with the signed low-halfword ABI width. */
            positioned_x = point_offsets.entries[(s8)direction].x;
            /* Original R0 first holds the actual row value and then its
             * signed low-halfword sum, consumed before Y is constructed. */
            asm("" : : "r" (positioned_x));
            /* Each OUT address has its last use here; the original replaces
             * that address carrier with its actual unsigned halfword value. */
            projected_out_x = type_eleven_x;
            asm("" : : "r" (projected_out_x));
            positioned_x = (s16)(positioned_x + projected_out_x);
            asm("" : : "r" (positioned_x));
            positioned_y = point_offsets.entries[(s8)direction].y;
            /* The original initializes its real Y accumulator in ABI R1
             * before consuming the independent OUT value in R6. */
            asm("" : : "r" (positioned_y));
            projected_out_y = type_eleven_y;
            asm("" : : "r" (projected_out_y));
            positioned_y = (s16)(positioned_y + projected_out_y);
            payload->position_task = CreatePositionedDefinitionTaskAtPoint(
                (s16)positioned_x,(s16)positioned_y,0,0,
                gDefinitionPositionCounts[payload->type],payload->output.position_output,
                gDefinitionPositionSequences[payload->type],task);
            event->state = 259;
            break;
        }
        case 17: {
            struct ResourceOffsets resource_offsets;
            u16 type_seventeen_x;
            u16 type_seventeen_y;
            u16 type_seventeen_z;
            register u32 next_state asm("r0");
            CopyDefinitionBytes(direction_order,gDefinitionDirectionOrder,4);
            CopyDefinitionBytes(direction_options,gDefinitionDirectionOptions,4);
            resource_offsets = gDefinitionResourceOffsets;
            CopyDefinitionRecordCoordinates(payload->record,&type_seventeen_x,
                                              &type_seventeen_y,&type_seventeen_z);
            payload->output.resource = CreatePositionedDefinitionResource(
                &gDefinitionResourceTypeSeventeen,0,
                (s16)(type_seventeen_x + resource_offsets.entries[(s8)direction].x),
                (s16)(type_seventeen_y + resource_offsets.entries[(s8)direction].y),
                (s16)(type_seventeen_z + resource_offsets.entries[(s8)direction].z),0x3ad,6);
            SetDefinitionObjectSortKey(payload->output.resource,direction_order[(s8)direction]);
            SetDefinitionObjectOption(payload->output.resource,direction_options[(s8)direction]);
            /* This path defines a fresh full-word state value in R0 after the
             * option call; it does not inherit type seven's R4 state carrier. */
            next_state = 258;
            asm("" : "+r" (next_state));
            event->state = next_state;
            break;
        }
        }
        payload->setup_task = CreateDefinitionStageTask(
            gDefinitionTypeSetupSequences + 8*payload->type,1,4,0,task);
        break;
    }
    case 258: {
        void *remaining;
        register u8 *shadow asm("r4");
        register u8 *destination asm("r1");
        register u16 *second_fill_source asm("r0");
        register u32 shadow_step asm("r2");
        register u32 finished_state asm("r0");
        register struct DefinitionEvent *finished_event asm("r3");
        remaining = PollAndReleaseDefinitionObject(payload->output.resource);
        payload->output.resource = remaining;
        if (remaining != 0)
            break;
        *(u16 *)(void *)direction_order = (u32)remaining;
        shadow = gDefinitionShadows;
        destination = shadow;
        asm("" : : "r" (destination));
        CopyOrFillHalfwords(direction_order,destination,0x01000040);
        /* Native materializes SP18 before this halfword store, then passes
         * that same source pointer to the next real BIOS fill call. */
        second_fill_source = (u16 *)(void *)(direction_order + 2);
        asm("" : : "r" (second_fill_source));
        *second_fill_source = (u32)remaining;
        asm("" : : "r" (shadow));
        /* Native defines the full offset only for this actual base update. */
        shadow_step = 512;
        asm("" : : "r" (shadow_step));
        shadow += shadow_step;
        asm("" : : "r" (shadow));
        destination = shadow;
        asm("" : : "r" (destination));
        CopyOrFillHalfwords(second_fill_source,destination,0x01000070);
        *(u32 *)(void *)direction_options = (u32)remaining;
        CopyOrFillFastWords(direction_options,gDefinitionTileTail,0x01000010);
        /* The original defines full state 2 before reloading its actual
         * event pointer; both values die at this halfword publication. */
        finished_state = 2;
        asm("" : : "r" (finished_state));
        finished_event = event;
        asm("" : : "r" (finished_event));
        finished_event->state = finished_state;
        break;
    }
    case 259: {
        TaskNode *remaining;
        register u8 *shadow asm("r4");
        register u8 *destination asm("r1");
        register u16 *second_fill_source asm("r0");
        register u32 shadow_step asm("r6");
        register u32 finished_state asm("r0");
        register struct DefinitionEvent *finished_event asm("r1");
        remaining = PollAndReleasePositionedDefinitionTask(payload->position_task);
        payload->position_task = remaining;
        if (remaining != 0)
            break;
        *(u16 *)(void *)direction_order = (u32)remaining;
        shadow = gDefinitionShadows;
        destination = shadow;
        asm("" : : "r" (destination));
        CopyOrFillHalfwords(direction_order,destination,0x01000040);
        /* Native materializes SP18 before this halfword store, then passes
         * that same source pointer to the next real BIOS fill call. */
        second_fill_source = (u16 *)(void *)(direction_order + 2);
        asm("" : : "r" (second_fill_source));
        *second_fill_source = (u32)remaining;
        asm("" : : "r" (shadow));
        /* Native defines the full offset only for this actual base update. */
        shadow_step = 512;
        asm("" : : "r" (shadow_step));
        shadow += shadow_step;
        asm("" : : "r" (shadow));
        destination = shadow;
        asm("" : : "r" (destination));
        CopyOrFillHalfwords(second_fill_source,destination,0x01000070);
        *(u32 *)(void *)direction_options = (u32)remaining;
        CopyOrFillFastWords(direction_options,gDefinitionTileTail,0x01000010);
        /* The original defines full state 2 before reloading its actual
         * event pointer; both values die at this halfword publication. */
        finished_state = 2;
        asm("" : : "r" (finished_state));
        finished_event = event;
        asm("" : : "r" (finished_event));
        finished_event->state = finished_state;
        break;
    }
    }
    return 0;
}
