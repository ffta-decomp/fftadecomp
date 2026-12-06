#include "abi/upstream/shubshub/headers-abf21d825bd8/ffta.h" /* Imported from https://github.com/shubshub/fftadecomp, commit ce9961e68f9b1895829cf0e982d911f5959c1cd2; src/080BAEE8.c; SHA256 1d238e800f52baade7ddb042b4c7b724e1b93f2626d606db01b738e7c24d9e63; original notices retained. */

/* Complete [0x080BAEE8, 0x080BB36E): 1158 bytes, including the 27-target_actor
 * jump table at 0x080BAF04 and the literal words at 0x080BB244, 0x080BB300
 * and 0x080BB340.  Runs the field list built by func_080BACF0
 * (src/080BACF0.c).
 * f0b582b0061c308c1a2800d936e28000014940180068874604af0b08a6af0b08
 * bcaf0b08c8af0b08deaf0b08faaf0b08dcb00b082cb10b08dcb10b0810b20b08
 * 48b20b0844b10b088ab10b081cb00b087ab00b0850b20b085eb20b08dcb20b08
 * eeb20b0804b30b08ceb20b08d6b20b082eb30b0844b30b0820b30b0828b30b08
 * 0cb00b0870af0b0830680168c07ff83100240870b069002802d067f767fcb461
 * 7168002909d00868f83000228256081c0a210023ddf7e6f974600020dfe13268
 * 0821505e0a23d15e0c24125fdbf7c2ff0120d2e1dbf7deff002800d0cee1c3e1
 * 72680825505f0a23d15e0c24125fdbf7b1ff0120c1e130681f22825607210023
 * ddf7c0f900207082872086f095fa0420b3e1708a01307082000400143f2800dc
 * ace1a1e130681f22825600210023ddf7a9f999e18020400167f70efcb0613368
 * 717bb27b0090181c4023dff7e7fab08200040014012806dc3068803000680121
 * dff70cfb80e13068006844210cf026ffb0683168b2691425735fe2f7fff93068
 * 7822524256235b421021e2f7b7fb0d2073e10124b068e0f705fc071c0025b068
 * e2f7c4fa002806d13168081c80300068e2f7d2fa051ce1f729fd013c002ce9da
 * 002f00d05ae1002800d057e1002d00d054e13068016800894009f63108703068
 * 016880894009f7310870b06967f7befbb56139e13468357b7268108900044015
 * 218909044915401a00060016918909044915a28912045215891a09060916e2f7
 * d9fa021c12061216201c291c0023ddf729f9002070820d203073882086f0fcf9
 * 06201ae1718a1222b05e772802dc481c708213e13068def791fd03e174683268
 * 108900044015218909044915401a00060016918909044915a28912045215891a
 * 09060916e2f7a6fa021c12061216201c05210023ddf7f6f8892086f0cdf90b20
 * ebe07068def76afd002800d1e6e07468206b0821084320633268108900044015
 * 218909044915401a00060016918909044915a28912045215891a09060916e2f7
 * 79fa021c12061216201c00210023ddf7c9f8b9e0348a7068006800210cf05efe
 * 021c201c00216af74bfa232030820d200ef0d6f90006002802d0c42040003082
 * 002070820820a8e06af728f9708a01307082000400140f2807dd0848c18a0320
 * 0840002801d0782070821223f05e772800dc93e06ef76af909208ee090f30002
 * 6af70cf900047de000207082dd2086f063f90f2081e0ff247068016b01225140
 * 01631225715f031c0a2909d00a2902dc002903d007e0142904d004e0062402e0
 * 052400e004242406002c0cdbf0690822995e0a255a5f0c255b5f240e00940224
 * 019427f0a9fc708a01307082000400141f2853dd7068def775fc7068def77cf9
 * 0020706040e018f04dfa142045e018f08ffa36e0ab2040000021012218f010f9
 * f061122039e004480021012218f008f9f061122031e0000057010000f0690028
 * 22d018f0b5fa0006002827d0f06918f0a5fa0020f06117e018f044fa18201ce0
 * 18f04cfa0de004480021002218f0e8f8f061162011e000005b010000f06927f0
 * 49fc0006002809d0708c013870840004c00b311c2431091808883084012002b0
 * f0bc02bc0847
 */

enum BattleInteractionCapacity { BATTLE_INTERACTION_RETURN_STATE_COUNT = 34 };

enum BattleInteractionState {
    INTERACTION_FOCUS_ACTOR = 0,
    INTERACTION_WAIT_COORDINATE_TRANSITION = 1,
    INTERACTION_FOCUS_TARGET = 2,
    INTERACTION_START_ACTOR_VISUAL7 = 3,
    INTERACTION_WAIT_ACTOR_VISUAL7_DELAY = 4,
    INTERACTION_START_DIRECTED_ACTOR_VISUAL = 5,
    INTERACTION_WAIT_DIRECTED_ACTOR_VISUAL = 6,
    INTERACTION_OPEN_MESSAGE = 7,
    INTERACTION_HOLD_MESSAGE = 8,
    INTERACTION_WAIT_MESSAGE_RESULT = 9,
    INTERACTION_START_TARGET_VISUAL5 = 10,
    INTERACTION_WAIT_TARGET_VISUAL5 = 11,
    INTERACTION_COLLECT_COORDINATE_CANDIDATES = 12,
    INTERACTION_ADVANCE_ROUTE = 13,
    INTERACTION_BEGIN_TARGET_DISPOSAL = 14,
    INTERACTION_ANIMATE_AND_DISPOSE_TARGET = 15,
    INTERACTION_CREATE_DEFINITION156 = 16,
    INTERACTION_CREATE_DEFINITION157 = 17,
    INTERACTION_WAIT_AND_REMOVE_DEFINITION = 18,
    INTERACTION_CREATE_MANAGED_TASK = 19,
    INTERACTION_WAIT_MANAGED_PAYLOAD_BITS = 20,
    INTERACTION_CREATE_DEFINITION15B = 21,
    INTERACTION_WAIT_DEFINITION_CONTINUATION = 22,
    INTERACTION_CLEAR_MANAGED_PAYLOAD = 23,
    INTERACTION_WAIT_MANAGED_TASK_RELEASE = 24,
    INTERACTION_RESET_ACTOR_VISUAL = 25,
    INTERACTION_FINISH = 26,
};

typedef struct {
    u8 unknown_00[0xF6];
    u8 tile_x;
    u8 tile_z;
    s8 direction;
} BattleInteractionUnitView;

/* The actor and the target_actor share this layout: both are read at +0, +8,
 * +0xA and +0xC, and both go to func_0809836C and PollBattleRecordHandles. */
typedef struct {
    BattleInteractionUnitView *unit;
    u8 unknown_04[4];
    s16 x;
    s16 y;
    s16 z;
    u8 unknown_0E[0x11];
    s8 direction;
    u8 unknown_20[0x10];
    u32 flags;
    u8 unknown_34[0x4C];
    void *scene;
} BattleInteractionActorView;

typedef struct {
    BattleInteractionActorView *actor;
    BattleInteractionActorView *target_actor;
    void *route_record;
    u8 visual_action;
    u8 query_first;
    u8 query_second;
    u8 query_third;
    u16 message_id;
    s16 timer;
    s16 result;
    u8 unknown_16[2];
    void *candidate_buffer;
    void *definition_task;
    u16 state;
    u16 return_depth;
    u16 return_states[BATTLE_INTERACTION_RETURN_STATE_COUNT];
} BattleActorInteractionSequence;

typedef struct {
    u8 unknown_00[0x16];
    u16 filtered_pressed;
} BattleInteractionInputState;

extern BattleInteractionInputState g_state_0200F390;

extern void func_08022854(u8 *object);
extern void *func_08022840(u32 size);
extern void func_0809836C(void *object, u16 action, s8 value, u16 option);
extern void BeginBattleCoordinateTransition(s16 x, s16 y, s16 z) __asm__("func_08096F3C");
extern u32 PollBattleCoordinateTransition(void) __asm__("func_08096F7C");
extern void func_08141520(u16 value);
extern int CollectBattleCoordinateCandidates(void *context, u8 query_first, u8 query_second, u8 query_third, int fourth) __asm__("func_0809A604");
extern void func_0809A664(void *state, u8 value);
extern s32 func_080C7EA4(const void *object, u32 selector);
extern void func_0809D464(void *route_record, BattleInteractionActorView *actor, void *candidate_buffer, s32 return_depth);
extern void func_0809D7E4(BattleInteractionActorView *actor, u32 mode, s16 x, s16 y);
extern u32 AdvanceBattleSceneRecordProgression(void *resource) __asm__("func_0809B88C");
extern u32 GetBattleRouteAdjustmentFlag(const void *state) __asm__("func_0809D614");
extern u32 QueryBattleRouteNodePending(void *owner, BattleInteractionActorView *record) __asm__("func_0809D640");
extern u32 func_0809CAF4(void);
extern s32 ChooseBattleDisplacementDirection(s8 x, s8 y) __asm__("func_0809D6BC");
extern u32 PollBattleRecordHandles(const void *owner) __asm__("func_08099C64");
extern void func_08025688(u16 message_id, u16 value, const void *argument);
extern u8 func_080C95A8(u16 index);
extern s32 ServiceManagedRecordResult(void) __asm__("func_08025464");
extern void SetManagedRecordHalfwords(void) __asm__("func_08029514");
extern void func_080E2C00(void *object, s16 x, s16 y, s16 z, u8 effect, u8 argument);
extern void ResetBattleActorAndLinkedStateBits(BattleInteractionActorView *state) __asm__("func_08099BAC");
extern u32 DisposeBattleContentActor(BattleInteractionActorView *object) __asm__("func_080995C0");
extern void CreateManagedTask(void) __asm__("func_080D376C");
extern u8 QueryBothManagedTaskPayloadBits(void) __asm__("func_080D37F8");
extern void *CreateDefinitionTaskRequest(u16 id, void *object, u32 arg) __asm__("func_080D3508");
extern u8 PollTaskStateByte(const void *object) __asm__("func_080D3878");
extern void RemoveManagedTask(void *definition_task) __asm__("func_080D3864");
extern void ClearManagedTaskPayloadByte(void) __asm__("func_080D37AC");
extern u8 PollAndReleaseManagedTask(void) __asm__("func_080D37C4");
extern u8 IsRecordContinuationGateOpen(void *object) __asm__("func_080E2BDC");

/* Takes the next field off the list: the counterpart of commit_field in
 * src/080BACF0.c, and the same operation as next_step in src/080BBC38.c.
 * Its one copy in the ROM is the shared tail at 0x080BB350-0x080BB362. */
static inline void PopInteractionReturnState(BattleActorInteractionSequence *context)
{
    context->state = context->return_states[--context->return_depth];
}

u32 StepBattleActorInteractionSequence(BattleActorInteractionSequence *context) __asm__("func_080BAEE8");
u32 StepBattleActorInteractionSequence(BattleActorInteractionSequence *context)
{
    u32 busy;
    u32 blocked;
    u32 moving;
    s32 i;
    s8 frame;

    switch (context->state) {
    case INTERACTION_FINISH:
        context->actor->unit->direction = context->actor->direction;
        if (context->candidate_buffer) {
            func_08022854(context->candidate_buffer);
            context->candidate_buffer = 0;
        }
        if (context->target_actor) {
            func_0809836C(context->target_actor, 10, context->target_actor->unit->direction, 0);
            context->target_actor = 0;
        }
        return 0;
    case INTERACTION_FOCUS_ACTOR:
        BeginBattleCoordinateTransition(context->actor->x, context->actor->y, context->actor->z);
        context->state = INTERACTION_WAIT_COORDINATE_TRANSITION;
        break;
    case INTERACTION_WAIT_COORDINATE_TRANSITION:
        if (!PollBattleCoordinateTransition())
            PopInteractionReturnState(context);
        break;
    case INTERACTION_FOCUS_TARGET:
        BeginBattleCoordinateTransition(context->target_actor->x, context->target_actor->y, context->target_actor->z);
        context->state = INTERACTION_WAIT_COORDINATE_TRANSITION;
        break;
    case INTERACTION_START_ACTOR_VISUAL7:
        func_0809836C(context->actor, 7, context->actor->direction, 0);
        context->timer = 0;
        func_08141520(0x87);
        context->state = INTERACTION_WAIT_ACTOR_VISUAL7_DELAY;
        break;
    case INTERACTION_WAIT_ACTOR_VISUAL7_DELAY:
        if (++context->timer > 0x3F)
            PopInteractionReturnState(context);
        break;
    case INTERACTION_RESET_ACTOR_VISUAL:
        func_0809836C(context->actor, 0, context->actor->direction, 0);
        PopInteractionReturnState(context);
        break;
    case INTERACTION_COLLECT_COORDINATE_CANDIDATES:
        context->candidate_buffer = func_08022840(0x1000);
        context->result = CollectBattleCoordinateCandidates(context->actor, context->query_first,
                                        context->query_second, 0x40, (int)context->candidate_buffer);
        if (context->result <= 1) {
            func_0809A664(context->actor->scene, 1);
            PopInteractionReturnState(context);
            break;
        }
        func_080C7EA4(context->actor->unit, 0x44);
        func_0809D464(context->route_record, context->actor, context->candidate_buffer,
                      context->result);
        func_0809D7E4(context->actor, 0x10, -0x78, -0x56);
        context->state = INTERACTION_ADVANCE_ROUTE;
        break;
    case INTERACTION_ADVANCE_ROUTE:
        /* 0x080BB07A-0x080BB0A6: the body runs twice (r4 counts 1, 0). */
        for (i = 0; i < 2; i++) {
            busy = AdvanceBattleSceneRecordProgression(context->route_record);
            blocked = 0;
            if (!GetBattleRouteAdjustmentFlag(context->route_record))
                blocked = QueryBattleRouteNodePending(context->actor->scene, context->actor);
            moving = func_0809CAF4();
        }
        if (busy || moving || blocked)
            break;
        context->actor->unit->tile_x = context->actor->x >> 5;
        context->actor->unit->tile_z = context->actor->z >> 5;
        func_08022854(context->candidate_buffer);
        context->candidate_buffer = 0;
        PopInteractionReturnState(context);
        break;
    case INTERACTION_START_DIRECTED_ACTOR_VISUAL:
        func_0809836C(context->actor, context->visual_action,
                      ChooseBattleDisplacementDirection((context->target_actor->x >> 5) - (context->actor->x >> 5),
                                    (context->target_actor->z >> 5) - (context->actor->z >> 5)), 0);
        context->timer = 0;
        context->visual_action = 13;
        func_08141520(0x88);
        context->state = INTERACTION_WAIT_DIRECTED_ACTOR_VISUAL;
        break;
    case INTERACTION_WAIT_DIRECTED_ACTOR_VISUAL:
        if (context->timer <= 0x77) {
            context->timer++;
            break;
        }
        if (PollBattleRecordHandles(context->actor))
            PopInteractionReturnState(context);
        break;
    case INTERACTION_START_TARGET_VISUAL5:
        func_0809836C(context->target_actor, 5,
                      ChooseBattleDisplacementDirection((context->actor->x >> 5) - (context->target_actor->x >> 5),
                                    (context->actor->z >> 5) - (context->target_actor->z >> 5)), 0);
        func_08141520(0x89);
        context->state = INTERACTION_WAIT_TARGET_VISUAL5;
        break;
    case INTERACTION_WAIT_TARGET_VISUAL5:
        if (!PollBattleRecordHandles(context->target_actor))
            break;
        context->target_actor->flags |= 8;
        func_0809836C(context->target_actor, 0,
                      ChooseBattleDisplacementDirection((context->actor->x >> 5) - (context->target_actor->x >> 5),
                                    (context->actor->z >> 5) - (context->target_actor->z >> 5)), 0);
        PopInteractionReturnState(context);
        break;
    case INTERACTION_OPEN_MESSAGE:
        func_08025688(context->message_id, 0,
                      (const void *)func_080C7EA4(context->target_actor->unit, 0));
        context->message_id = 0x23;
        if (func_080C95A8(13))
            context->message_id = 0x188;
        context->timer = 0;
        context->state = INTERACTION_HOLD_MESSAGE;
        break;
    case INTERACTION_HOLD_MESSAGE:
        ServiceManagedRecordResult();
        if (++context->timer > 0xF && (g_state_0200F390.filtered_pressed & 3))
            context->timer = 0x78;
        if (context->timer > 0x77) {
            SetManagedRecordHalfwords();
            context->state = INTERACTION_WAIT_MESSAGE_RESULT;
        }
        break;
    case INTERACTION_WAIT_MESSAGE_RESULT:
        /* 0x080BB24C: only the low halfword of the result is tested. */
        if ((u16)ServiceManagedRecordResult())
            PopInteractionReturnState(context);
        break;
    case INTERACTION_BEGIN_TARGET_DISPOSAL:
        context->timer = 0;
        func_08141520(0xDD);
        context->state = INTERACTION_ANIMATE_AND_DISPOSE_TARGET;
        break;
    case INTERACTION_ANIMATE_AND_DISPOSE_TARGET:
        frame = -1;
        context->target_actor->flags ^= 1;
        switch (context->timer) {
        case 0:
            frame = 6;
            break;
        case 10:
            frame = 5;
            break;
        case 20:
            frame = 4;
            break;
        }
        if (frame >= 0)
            func_080E2C00(context->definition_task, context->target_actor->x, context->target_actor->y,
                          context->target_actor->z, frame, 2);
        if (++context->timer > 0x1F) {
            ResetBattleActorAndLinkedStateBits(context->target_actor);
            DisposeBattleContentActor(context->target_actor);
            context->target_actor = 0;
            PopInteractionReturnState(context);
        }
        break;
    case INTERACTION_CREATE_MANAGED_TASK:
        CreateManagedTask();
        context->state = INTERACTION_WAIT_MANAGED_PAYLOAD_BITS;
        break;
    case INTERACTION_WAIT_MANAGED_PAYLOAD_BITS:
        if (QueryBothManagedTaskPayloadBits())
            PopInteractionReturnState(context);
        break;
    case INTERACTION_CREATE_DEFINITION156:
        context->definition_task = CreateDefinitionTaskRequest(0x156, 0, 1);
        context->state = INTERACTION_WAIT_AND_REMOVE_DEFINITION;
        break;
    case INTERACTION_CREATE_DEFINITION157:
        context->definition_task = CreateDefinitionTaskRequest(0x157, 0, 1);
        context->state = INTERACTION_WAIT_AND_REMOVE_DEFINITION;
        break;
    case INTERACTION_WAIT_AND_REMOVE_DEFINITION:
        if (!context->definition_task) {
            PopInteractionReturnState(context);
            break;
        }
        if (PollTaskStateByte(context->definition_task)) {
            RemoveManagedTask(context->definition_task);
            context->definition_task = 0;
            PopInteractionReturnState(context);
        }
        break;
    case INTERACTION_CLEAR_MANAGED_PAYLOAD:
        ClearManagedTaskPayloadByte();
        context->state = INTERACTION_WAIT_MANAGED_TASK_RELEASE;
        break;
    case INTERACTION_WAIT_MANAGED_TASK_RELEASE:
        if (PollAndReleaseManagedTask())
            PopInteractionReturnState(context);
        break;
    case INTERACTION_CREATE_DEFINITION15B:
        context->definition_task = CreateDefinitionTaskRequest(0x15B, 0, 0);
        context->state = INTERACTION_WAIT_DEFINITION_CONTINUATION;
        break;
    case INTERACTION_WAIT_DEFINITION_CONTINUATION:
        if (IsRecordContinuationGateOpen(context->definition_task))
            PopInteractionReturnState(context);
        break;
    }
    return 1;
}
