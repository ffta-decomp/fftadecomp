/* Original BATTLE268-F9B14 source by worker3; retained worker5 evidence,
 * continued by worker7. Whole original2158B remains the acceptance scope. */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef struct TaskNode TaskNode;

typedef signed char s8;
typedef signed short s16;
typedef signed int s32;

struct AbilityEffectEvent {
    u16 state;
    u16 unknown_02;
    void *record;
    u8 *completion;
    u32 unknown_0c[2];
    u16 mode;
    u16 unknown_16[3];
};
struct AbilityEffectPayload {
    u16 duration;
    u16 delay;
    u8 mode;
    s8 saved_direction;
    u8 motion_complete;
    u8 unknown_07;
    u8 *completion;
    void *primary;
    void *copies[3];
    void *effects[2];
    u8 motion_values[40];
    u8 first_values[120];
    u8 second_values[120];
    u8 third_values[120];
    u16 first_point[3];
    u16 unknown_1ba;
    u16 second_point[3];
    u16 unknown_1c2;
    void *record;
    void *actor;
    TaskNode *actor_motion;
    TaskNode *point_motion;
    TaskNode *object_motion;
    TaskNode *stage_task;
};
/* Native stores combine X/Y in a word and update the low half of another word. */
struct PackedEffectPoint {
    u32 x : 16;
    s32 y : 16;
    u32 z : 16;
};
typedef char PayloadSize[sizeof(struct AbilityEffectPayload) == 476 ? 1 : -1];
typedef char EventSize[sizeof(struct AbilityEffectEvent) == 28 ? 1 : -1];
typedef char PointSize[sizeof(struct PackedEffectPoint) == 8 ? 1 : -1];

extern void *GetRecordNestedPointer(void *);
extern void CopyDefinitionRecordCoordinates(const u16 *,u16 *,u16 *,u16 *);
extern void ProjectRecordCoordinates(void *,u16 *,u16 *,u16 *);
extern void *CreateRecordDefinition(void *,u8,s16,s16,s16,u8);
extern void AttachRecordDefinition(void *,void *,u8);
extern void SetDefinitionLinked(void *,u8);
extern void SetDefinitionHidden(void *,u8);
extern void SetDefinitionFlag8(void *,u8);
extern s32 ReadActorSignedDirection(void *);
extern void ApplyDefinitionRecordCurrentValue(void *,u16);
extern u32 BiosSquareRoot(u32);
extern s32 BiosDivide(s32,s32);
extern TaskNode *CreateDefinitionTransition(void *,const u16 *,const u16 *,u32,
    u32,void *,void *,void *,u16,TaskNode *);
extern TaskNode *CreatePointTransition(void *,const u16 *,const u16 *,u32,
    u32,void *,void *,u16,TaskNode *);
extern u32 IsDefinitionTransitionReady(TaskNode *);
extern u32 IsDefinitionTransitionAtEnd(TaskNode *);
extern TaskNode *PollAndReleaseDefinitionTransition(TaskNode *);
extern void BindDefinitionTransitionOutput(TaskNode *,void **,u16);
extern u32 FinishDefinitionTransition(TaskNode *);
extern u32 PollDefinitionRecordHandles(void *);
extern void SetDefinitionRecordFlag(void *,u8);
extern TaskNode *CreateDefinitionStageTask(const void *,u8,u16,u16,TaskNode *);
extern void *CopyBytes(void *,const void *,u32);
extern int ChooseBattleDisplacementDirection(s8,s8);
extern void SetDefinitionActorByte31(void *,u32);
extern TaskNode *CreateActorMotion(void *,void **,u16,u8,u8 *,const void *,
                                    u16,u16,TaskNode *);
extern u32 QueryRecordPositionBoundary(void *);
extern void SetDefinitionResourceCoordinates(void *,s16,s16,s16);
extern u32 IsDefinitionEffectReady(void);
extern u32 ReadResourceCoordinates(void *,s16 *,s16 *,s16 *);
extern void *CreateDefinitionResource(const void *,u16,s16,s16,s16,u16,u8);
extern u16 ReadContinuationRecordField18(void *);
extern void CopyCountedPaletteGroupsToShadow(const u8 *,u32,u32,u32,u32);
extern u32 GetDefinitionOption(void *);
extern u32 GetDefinitionAlternateOption(void *);
extern void SetDefinitionObjectOption(void *,u8);
extern void SetDefinitionAlternateOption(void *,u8);
extern void SetDefinitionObjectSortKey(void *,s16);
extern void RemoveDefinitionResource(void *);
extern void SelectActorFlag256(void *,u8);
extern void ReleaseActorMotion(TaskNode *);
extern TaskNode *CreateActorContinuation(void *,u8,u8 *,const void *,u32,u16,
                                         TaskNode *);
extern void ReleaseDefinitionResourceArray(void **,u16);
extern void ApplyMappedActorDefaultAction(void *,s8,u8);
extern const u16 gAbilityMotionDelays[];
extern const u16 gAbilityPointDelays[];
extern const u16 gAbilityLandingDelays[];
extern const s8 gAbilityDirectionMap[];
extern const u8 gAbilityStageSequence[];
extern const u8 gAbilityInitialActorSequence[];
extern const u8 gAbilityFinalActorSequence[];
extern const u8 gAbilityDefaultEffectDefinitions[];
extern const u8 gAbilityAlternateEffectDefinitions[];
extern const u8 gAbilityAlternateEffectPalette[];

enum { DEFAULT_EFFECT_ID = 0x3f1, ALTERNATE_EFFECT_ID = 0x37d };

u32 AdvanceAbilityDefinitionEffect(TaskNode *task,
    struct AbilityEffectEvent *event,struct AbilityEffectPayload *payload)
{
    s8 direction_map[4];
    s16 initial_x,initial_y,initial_z;
    s16 current_x,current_y,current_z;
    struct PackedEffectPoint first_target;
    struct PackedEffectPoint second_target;

    switch (event->state) {
    case 0:
        payload->record = event->record;
        payload->completion = event->completion;
        payload->mode = event->mode;
        payload->actor = GetRecordNestedPointer(payload->record);
        CopyDefinitionRecordCoordinates(payload->actor,&payload->first_point[0],
            &payload->first_point[1],&payload->first_point[2]);
        payload->first_point[1] -= 16;
        ProjectRecordCoordinates(payload->record,&payload->second_point[0],
            &payload->second_point[1],&payload->second_point[2]);
        payload->second_point[1] -= 16;
        *payload->completion = 0;
        break;
    case 256: {
        u8 index;
        payload->primary = CreateRecordDefinition(payload->actor,2,
            (s16)payload->first_point[0],(s16)payload->first_point[1],
            (s16)payload->first_point[2],255);
        SetDefinitionLinked(payload->primary,1);
        SetDefinitionHidden(payload->primary,0);
        for (index = 0; index <= 2; index++) {
            payload->copies[index] = CreateRecordDefinition(payload->actor,2,
                (s16)payload->first_point[0],(s16)payload->first_point[1],
                (s16)payload->first_point[2],255);
            SetDefinitionLinked(payload->copies[index],1);
            SetDefinitionHidden(payload->copies[index],0);
            SetDefinitionFlag8(payload->copies[index],1);
        }
        payload->saved_direction = ReadActorSignedDirection(payload->actor);
        ApplyDefinitionRecordCurrentValue(payload->actor,160);
        event->state++;
        break;
    }
    case 257: {
        u16 delta_x = payload->first_point[0] - payload->second_point[0];
        u16 delta_y = payload->first_point[1] - payload->second_point[1];
        u16 delta_z = payload->first_point[2] - payload->second_point[2];
        u32 squared_distance;
        u16 horizontal_distance;
        u16 spatial_distance;
        s32 duration;
        squared_distance = (u32)((s16)delta_x * (s16)delta_x);
        squared_distance += (u32)((s16)delta_z * (s16)delta_z);
        squared_distance <<= 8;
        horizontal_distance = (u16)BiosSquareRoot(squared_distance) >> 4;
        squared_distance = horizontal_distance * horizontal_distance;
        squared_distance += (u32)((s16)delta_y * (s16)delta_y);
        squared_distance <<= 8;
        spatial_distance = (u16)BiosSquareRoot(squared_distance) >> 4;
        duration = BiosDivide(spatial_distance,5);
        payload->duration = duration;
        if ((u16)duration < gAbilityMotionDelays[2])
            payload->duration = gAbilityMotionDelays[2];
        payload->object_motion = CreateDefinitionTransition(&payload->primary,
            payload->second_point,payload->first_point,80,payload->duration,
            payload->first_values,payload->second_values,payload->third_values,
            0,task);
        first_target.x = payload->first_point[0];
        first_target.y = payload->first_point[1] + 208;
        first_target.z = payload->first_point[2];
        payload->point_motion = CreatePointTransition(&payload->primary,
            payload->first_point,(const u16 *)&first_target,20,0,
            payload->motion_values,0,1,task);
        event->state++;
        break;
    }
    case 258: {
        u8 index;
        if ((u8)IsDefinitionTransitionReady(payload->object_motion) == 0)
            break;
        if ((u8)IsDefinitionTransitionReady(payload->point_motion) == 0)
            break;
        if ((u8)PollDefinitionRecordHandles(payload->actor) == 0)
            break;
        for (index = 0; index <= 2; index++) {
            BindDefinitionTransitionOutput(payload->object_motion,
                &payload->copies[index],gAbilityMotionDelays[index]);
            BindDefinitionTransitionOutput(payload->point_motion,
                &payload->copies[index],gAbilityPointDelays[index]);
        }
        FinishDefinitionTransition(payload->point_motion);
        SetDefinitionHidden(payload->primary,1);
        SetDefinitionRecordFlag(payload->actor,0);
        payload->stage_task = CreateDefinitionStageTask(gAbilityStageSequence,
                                                        1,4,0,task);
        event->state++;
        break;
    }
    case 259: {
        TaskNode *pending;
        u32 direction;
        s32 direction_x;
        s32 direction_z;
        CopyBytes(direction_map,gAbilityDirectionMap,4);
        pending = PollAndReleaseDefinitionTransition(payload->point_motion);
        payload->point_motion = pending;
        if (pending != 0)
            break;
        direction_x = (s16)payload->second_point[0] -
                      (s16)payload->first_point[0];
        direction_z = (s16)payload->second_point[2] -
                      (s16)payload->first_point[2];
        direction = (u8)ChooseBattleDisplacementDirection(
            (s32)((u32)direction_x << 19) >> 24,
            (s32)((u32)direction_z << 19) >> 24);
        SetDefinitionActorByte31(payload->actor,direction_map[direction]);
        payload->actor_motion = CreateActorMotion(payload->record,0,164,1,
            &payload->motion_complete,gAbilityInitialActorSequence,0,0,task);
        QueryRecordPositionBoundary(payload->record);
        second_target.x = payload->second_point[0];
        second_target.y = payload->second_point[1] + 208;
        second_target.z = payload->second_point[2];
        payload->point_motion = CreatePointTransition(&payload->primary,
            (const u16 *)&second_target,payload->second_point,12,0,
            payload->motion_values,0,1,task);
        SetDefinitionResourceCoordinates(payload->primary,(s16)second_target.x,
            (s16)second_target.y,(s16)second_target.z);
        SetDefinitionHidden(payload->primary,0);
        payload->delay = 30;
        event->state++;
        break;
    }
    case 260: {
        u8 index;
        if (payload->delay != 0) {
            payload->delay--;
            if (payload->delay != 0)
                break;
        }
        if ((u8)IsDefinitionEffectReady() != 0)
            break;
        if ((u8)IsDefinitionTransitionReady(payload->point_motion) == 0)
            break;
        if (payload->motion_complete == 0)
            break;
        AttachRecordDefinition(payload->actor,payload->primary,255);
        for (index = 0; index <= 2; index++) {
            AttachRecordDefinition(payload->actor,payload->copies[index],255);
            BindDefinitionTransitionOutput(payload->point_motion,
                &payload->copies[index],gAbilityLandingDelays[index]);
        }
        FinishDefinitionTransition(payload->point_motion);
        SetDefinitionHidden(payload->primary,1);
        ReadResourceCoordinates(payload->primary,&initial_x,&initial_y,&initial_z);
        if (payload->mode == 0) {
            const void *definition = gAbilityDefaultEffectDefinitions;
            payload->effects[0] = CreateDefinitionResource(definition,0,initial_x,
                (s16)(initial_y + 16),initial_z,DEFAULT_EFFECT_ID,6);
            payload->effects[1] = CreateDefinitionResource(definition,1,initial_x,
                (s16)(initial_y + 16),initial_z,DEFAULT_EFFECT_ID,7);
        } else {
            const void *definition;
            u8 alternate = (u16)ReadContinuationRecordField18(payload->record) != 45;
            CopyCountedPaletteGroupsToShadow(gAbilityAlternateEffectPalette,9,1,alternate,1);
            definition = gAbilityAlternateEffectDefinitions;
            payload->effects[0] = CreateDefinitionResource(definition,alternate,
                initial_x,(s16)(initial_y + 16),initial_z,ALTERNATE_EFFECT_ID,9);
            payload->effects[1] = CreateDefinitionResource(definition,2,
                initial_x,(s16)(initial_y + 16),initial_z,ALTERNATE_EFFECT_ID,9);
        }
        SetDefinitionLinked(payload->effects[0],1);
        SetDefinitionLinked(payload->effects[1],1);
        if ((u8)GetDefinitionOption(payload->primary) != 0) {
            SetDefinitionObjectOption(payload->effects[0],1);
            SetDefinitionObjectOption(payload->effects[1],1);
        }
        if ((u8)GetDefinitionAlternateOption(payload->primary) != 0) {
            SetDefinitionAlternateOption(payload->effects[0],1);
            SetDefinitionAlternateOption(payload->effects[1],1);
        }
        SetDefinitionObjectSortKey(payload->effects[0],-1);
        SetDefinitionObjectSortKey(payload->effects[1],-2);
        event->state++;
        break;
    }
    case 261: {
        TaskNode *pending;
        ReadResourceCoordinates(payload->primary,&current_x,&current_y,&current_z);
        if (*payload->completion == 0 &&
            (u8)IsDefinitionTransitionAtEnd(payload->point_motion) != 0)
            *payload->completion = 1;
        SetDefinitionResourceCoordinates(payload->effects[0],current_x,
            (s16)(current_y + 16),current_z);
        SetDefinitionResourceCoordinates(payload->effects[1],current_x,
            (s16)(current_y + 16),current_z);
        pending = PollAndReleaseDefinitionTransition(payload->point_motion);
        payload->point_motion = pending;
        if (pending != 0)
            break;
        RemoveDefinitionResource(payload->effects[0]);
        RemoveDefinitionResource(payload->effects[1]);
        payload->effects[0] = pending;
        payload->effects[1] = pending;
        SelectActorFlag256(payload->actor,0);
        ReleaseActorMotion(payload->actor_motion);
        payload->actor_motion = CreateActorContinuation(payload->actor,1,
            &payload->motion_complete,gAbilityFinalActorSequence,0,0,task);
        event->state++;
        break;
    }
    case 262: {
        u8 index;
        if (payload->motion_complete == 0)
            break;
        AttachRecordDefinition(payload->actor,payload->primary,255);
        for (index = 0; index <= 2; index++)
            AttachRecordDefinition(payload->actor,payload->copies[index],255);
        FinishDefinitionTransition(payload->object_motion);
        SetDefinitionHidden(payload->primary,1);
        event->state++;
        break;
    }
    case 263: {
        TaskNode *pending;
        if ((u8)IsDefinitionTransitionAtEnd(payload->object_motion) != 0)
            SetDefinitionRecordFlag(payload->actor,1);
        pending = PollAndReleaseDefinitionTransition(payload->object_motion);
        payload->object_motion = pending;
        if (pending != 0)
            break;
        RemoveDefinitionResource(payload->primary);
        payload->primary = pending;
        ReleaseDefinitionResourceArray(payload->copies,3);
        SelectActorFlag256(payload->actor,0);
        ReleaseActorMotion(payload->actor_motion);
        event->state++;
        break;
    }
    case 264:
        if ((u8)PollDefinitionRecordHandles(payload->actor) == 0)
            break;
        ApplyMappedActorDefaultAction(payload->actor,payload->saved_direction,1);
        event->state = 2;
        break;
    }
    return 0;
}


