#define ADDRESS_088F63C0 0x088f63c0
#define ADDRESS_08949554 0x08949554
#define ADDRESS_08949564 0x08949564
#define ADDRESS_083A180C 0x083a180c
#define ADDRESS_083A1838 0x083a1838
#define ADDRESS_03000940 0x03000940
#define ADDRESS_08109665 0x08109665
typedef unsigned char u8;
typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;
typedef struct TaskNode TaskNode;
typedef void (*TaskCallback)(TaskNode *, u16 *, void *);

typedef struct ControlEvent {
    u16 state;
    u16 unknown02;
    void *record;
    u32 unknown08[3];
    s16 first;
    u16 second;
    u16 third;
    u16 unknown1A;
} ControlEvent;

typedef struct ActionState {
    u8 mode;
    u8 count;
    u8 variant;
    u8 unknown03;
    u8 index;
    u8 delay;
    s16 x;
    s16 y;
    u16 unknown0A;
    TaskNode *targets[2];
    TaskNode *animation;
    TaskNode *objects[3];
    TaskNode *transition;
    TaskNode *motion;
    void *record;
    TaskNode *stage;
} ActionState;

typedef char EventHasOriginalSize[sizeof(ControlEvent)==28?1:-1];
typedef char StateHasOriginalSize[sizeof(ActionState)==52?1:-1];
/* This caller consumes the full R0 mask. Retail helper ends LDRH R0; upper16 are zero. */
extern u32 RetailCall_080035a8(u8 index);
extern TaskNode *RetailCall_08005b6c(TaskCallback, u16, const u32 *, TaskNode *);
extern void RetailCall_080d38b4(void);
extern TaskNode *RetailCall_080d3e9c(const void *, TaskNode *);
extern void *RetailCall_080d3f08(void *);
extern TaskNode *RetailCall_080d4704(const void *, TaskNode *);
extern TaskNode *RetailCall_080d4724(const void *, TaskNode *, u16);
extern void RetailCall_080d47a0(void *, u8);
extern void RetailCall_080d4938(u32 *, u16);
/* This caller passes signed coordinate words; the service consumes low16. */
extern void RetailCall_080d7220(const void *, u8, u8, s16, s16, u16);
extern u8 RetailCall_080d8858(void *, u16);
extern void RetailCall_080d8c58(void *, s16 *, s16 *);
extern TaskNode *RetailCall_080d979c(u8, u8, u8, const void *, TaskNode *);
extern TaskNode *RetailCall_080d9b64(TaskNode *);
extern void *RetailCall_080dd4a4(void *, u8);
extern TaskNode *RetailCall_080dfd8c(const void *, u8, u16, u16, TaskNode *);
extern TaskNode *RetailCall_080e03f8(void *, const void *, u8, u8, const s16 *, TaskNode *);
extern u32 RetailCall_080e0570(TaskNode **, u16);
extern void *RetailCall_080e05dc(void *);

extern const u8 ActionEffectCounts[2];
extern const void *const ActionTransitionSequences[2];
extern const u8 ActionAnimationDefault[];
extern const u8 ActionAnimationVariant[];
extern const u8 ActionObjectsDefault[];
extern const u8 ActionObjectsVariant[];

int OriginalActionCallback_0010973C(TaskNode *owner, ControlEvent *event, ActionState *state)
{
    ControlEvent childEvent;
    switch (event->state) {
    case 0: {
        u8 effectCount;
        state->mode = event->second;
        state->record = event->record;
        state->variant = 0;
        if (event->first == 278)
            state->variant = 1;
        effectCount = ActionEffectCounts[state->variant];
        if (state->mode != 0)
            effectCount = 0;
        state->transition = RetailCall_080e03f8(state->record,
            ActionTransitionSequences[state->variant],
            effectCount, 1, 0, owner);
        break;
    }
    case 1:
        RetailCall_080d38b4();
        break;
    case 0x100: {
        u32 mode;
        state->transition = RetailCall_080e05dc(state->transition);
        if (state->transition != 0)
            break;
        mode = state->mode;
        if (mode != 0) {
            state->delay = 1;
            state->count = RetailCall_080d8858(state->record, 0);
            event->state = 0x102;
            break;
        }
        RetailCall_080d8c58(state->record, &state->x, &state->y);
        RetailCall_080d7220((const void *)ADDRESS_088F63C0, 0, 2, state->x, state->y, mode);
        if (state->variant == 0)
            state->animation = RetailCall_080d3e9c(ActionAnimationDefault, owner);
        else
            state->animation = RetailCall_080d3e9c(ActionAnimationVariant, owner);
        state->objects[0] = RetailCall_080d4704((const void *)ADDRESS_08949554, owner);
        state->objects[1] = RetailCall_080d4704((const void *)ADDRESS_08949564, owner);
        RetailCall_080d47a0(state->objects[0], 1);
        RetailCall_080d47a0(state->objects[1], 1);
        if (state->variant == 0)
            state->objects[2] = RetailCall_080d4724(ActionObjectsDefault, owner, 40);
        else
            state->objects[2] = RetailCall_080d4724(ActionObjectsVariant, owner, 40);
        state->motion = RetailCall_080d979c(0, 2, 0, (const void *)ADDRESS_083A180C, owner);
        state->stage = RetailCall_080dfd8c((const void *)ADDRESS_083A1838, 1, 4, 0, owner);
        event->state++;
        break;
    }
    case 0x101: {
        u32 mask;
        state->animation = RetailCall_080d3f08(state->animation);
        if (state->animation != 0)
            break;
        mask = RetailCall_080035a8(2);
        *(u16 *)ADDRESS_03000940 &= ~mask;
        state->motion = RetailCall_080d9b64(state->motion);
        if (state->motion != 0)
            break;
        RetailCall_080d4938((u32 *)state->objects, 3);
        state->delay = 1;
        state->count = RetailCall_080d8858(state->record, 0);
        if (state->count == 0)
            event->state = 0x103;
        else
            event->state++;
        break;
    }
    case 0x102: {
        TaskNode **targets = state->targets;
        u8 slot;
        RetailCall_080e0570(targets, 2);
        state->delay--;
        if (state->delay != 0)
            break;
        slot = state->targets[0] != 0;
        childEvent.record = RetailCall_080dd4a4(state->record, state->index);
        childEvent.first = state->index;
        targets[slot] = RetailCall_08005b6c((TaskCallback)ADDRESS_08109665, 40,
            (const u32 *)&childEvent, owner);
        state->delay = 40;
        state->index++;
        if (state->index == state->count)
            event->state++;
        break;
    }
    case 0x103:
        if ((u8)RetailCall_080e0570(state->targets, 2) != 0)
            event->state = 2;
        break;
    }
    return 0;
}
