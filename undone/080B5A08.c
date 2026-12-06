typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;
typedef signed int s32;

struct BattleNode {
    void *unit;
    u32 field04;
    s16 x, height, y;
    u8 field0e[16];
    u8 state;
    s8 direction;
    u8 field20[96];
    void *context;
};
struct ExchangeList {
    void *context;
    struct BattleNode *nodes[13];
    u8 saved_states[13];
    u8 node_marks[13];
    u8 field52[3];
    s8 selected;
    s8 count;
    u8 field57[73];
};
/* Rows start at byte274, not the compiler's default four-byte alignment. */
struct GridPoint { u8 x, y, height, field03; } __attribute__((packed));
/* One observed control frame: shared base +0 selector, +2 depth, +4 entries. */
struct ContinuationFrame { u16 selector, depth; u16 entries[34]; };
struct ActionDecision {
    struct BattleNode *primary, *first, *second, *temporary, *saved;
    struct BattleNode *members[13];
    u8 member_count, saved_direction;
    u8 field4a[2];
    struct ExchangeList list;
    u16 action, equipment;
    u8 fieldf0[4];
    u8 parameter, saved_mode;
    s8 program_index;
    u8 fieldf7;
    u8 options[4];
    u16 program[4];
    u8 fade_tick;
    s8 fade_factor;
    u8 fade_increment, fade_cycles;
    u8 variant, result_x, result_y, requested_x, requested_y;
    u8 field10d, wait_count, field10f;
    s16 point_count;
    struct GridPoint points[1024];
    u16 flags, delay, field1116;
    struct ContinuationFrame flow;
};
/* These array extents describe the allocation's physical spacing. They do not
 * establish a natural count domain or authorize a capacity clamp. */
#define OFFSET_CHECK(type, field, offset) \
    typedef char check_##type##_##field[((u32)&((struct type *)0)->field == (offset)) ? 1 : -1]
OFFSET_CHECK(BattleNode, state, 30);
OFFSET_CHECK(BattleNode, context, 128);
OFFSET_CHECK(ExchangeList, selected, 85);
OFFSET_CHECK(ExchangeList, count, 86);
OFFSET_CHECK(ActionDecision, list, 76);
OFFSET_CHECK(ActionDecision, action, 236);
OFFSET_CHECK(ActionDecision, program_index, 246);
OFFSET_CHECK(ActionDecision, points, 274);
OFFSET_CHECK(ActionDecision, flags, 0x1112);
OFFSET_CHECK(ActionDecision, flow, 0x1118);
OFFSET_CHECK(ContinuationFrame, selector, 0);
OFFSET_CHECK(ContinuationFrame, depth, 2);
OFFSET_CHECK(ContinuationFrame, entries, 4);
typedef char check_record_size[sizeof(struct ActionDecision) == 0x1160 ? 1 : -1];

struct PackedPoint { s32 x:16; s32 height:16; s32 y:16; };
typedef char check_packed_point_size[sizeof(struct PackedPoint) == 8 ? 1 : -1];
struct EntryMetadata { u16 copy_high[8]; };
struct ActionRequest { void *unit; u8 x, y, target_x, target_y; u16 action, equipment; };
struct Capture { struct BattleNode *source; struct GridPoint *out; u32 count; u16 action, equipment; };
/* Original SP20 scratch: byte OUT/request starts at0; visitor starts at4.
 * The owners are mutually exclusive source paths, not simultaneous objects. */
union ActionScratch {
    struct ActionRequest request;
    struct { u32 field00; struct Capture capture; } visitor;
    u8 slot;
};
OFFSET_CHECK(Capture, count, 8);
typedef char check_action_scratch[sizeof(union ActionScratch) == 20 ? 1 : -1];

u8 ReadCellHeight(u8, u8);
void EvaluateCellCorners(u8, u8, u8);
u32 IsSharedSelectorThree(void);
void SetSharedUpdateTwo(void);
void ResetContinuationBuffers(void);
u16 ReadUnitSlot(void *, u8 *);
void SetHighlightModes(u8, u8);
void RunDisplaySetup(void);
void SetCursorMode(void *, u8);
s32 ServiceManagedResult(void);
u32 GetManagedResultCode(void);
void BeginActionChoice(void);
void ResetManagedHalfwords(void);
void RequestFlaggedAction(u16);
void *CreateUnitTask(void *, u16);
u32 ReadUnitTaskState(void *);
void CloseUnitTask(void *);
void NotifyWorkspaceEnded(void);
void *GetUnitTask(u32);
void BeginCoordinateTransition(s16, s16, s16);
u32 PollCoordinateTransition(void);
void ApplyEntityOperation(struct BattleNode *, u32, s32, u32);
struct BattleNode *FindActor(void *, s32, s32);
void VisitContext(void *, u32 (*)(struct BattleNode *, struct Capture *), struct Capture *);
u32 ExchangeNodeState(struct BattleNode *, u32);
void SetContextFlag(void *, u32);
void RefreshNodeStatus(struct BattleNode *);
s32 DirectionFromDelta(s32, s32);
u32 QueryCursorUnitFlags(void);
void StoreDirectionParameter(u32);
void InitializeDirection(struct BattleNode *, s32, s32, s32, s32);
s32 PollDirection(u32, u32);
void BeginBattleTransition(void);
u8 QueryMemberList(struct BattleNode *, struct BattleNode *, struct BattleNode **, u8);
u32 BuildCoordinateList(struct ActionRequest *, u8, u8, struct GridPoint *);
u8 PendingEffect(void *, void *, u16, u16);
void BuildExchangeList(void *, struct BattleNode *, struct ExchangeList *, struct GridPoint *, s32, u16, u16, u8, u8);
void StepListColors(struct ExchangeList *, u32);
u32 AdvanceListSelection(struct ExchangeList *, u32, s32, s32);
u32 TestPairCode(struct BattleNode *, struct BattleNode *, u16);
void PreparePairTasks(struct BattleNode *, struct BattleNode *, u16, u16, u8, u8);
void RefreshCursorActor(void *, u8, u8);
u32 PendingArea(struct BattleNode *, u8, u8, u16, u16);
u32 ReadAdvanceMode(void);
u8 ReadGameFlag(u16);
void PlayService(u32);
s32 SignedDivide(s32, s32);
u32 CaptureCoordinates(struct BattleNode *, struct Capture *);
/* The existing indirect-call veneers forward these exact argument registers.
 * The callback-cell load stays at the individual source callsite. */
void CallClear(void *, u32, void (*)(void *, u32));
void CallCopy(void *, const void *, u32, void (*)(void *, const void *, u32));

#define ADDR_0200F390 0x0200f390u
#define ADDR_0200F3AC 0x0200f3ac
#define ADDR_02010050 0x02010050
#define ADDR_02010058 0x02010058
#define ADDR_02010059 0x02010059
#define ADDR_03003A60 0x03003a60
#define ADDR_03003B20 0x03003b20
#define ADDR_0836D4B8 0x0836d4b8
#define ADDR_0836D4BC 0x0836d4bc
#define ADDR_0855187C 0x0855187c


/* Exact-only native layout trial: padding is copied as in the original packed
 * allocation. This trial has no behavior-equivalence claim unless native
 * identity or all inherited stack slots are independently proved. */

#define CURSOR_BYTE(offset) (*(u8 *)(ADDR_0200F390 + (offset)))
#define CURSOR_HALF(offset) (*(u16 *)(ADDR_0200F390 + (offset)))
#define CURSOR_WORD(offset) (*(u32 *)(ADDR_0200F390 + (offset)))
#define CURSOR_MODE_ADDRESS ADDR_0200F3AC

static inline void PushCurrent(struct ActionDecision *record, u16 selector)
{
    struct ContinuationFrame *flow = &record->flow;
    /* The native index is the 16-bit result of this actual postincrement. */
    flow->entries[flow->depth++] = flow->selector;
    flow->selector = selector;
}

static inline void PopState(struct ActionDecision *record)
{
    struct ContinuationFrame *flow = &record->flow;
    /* Original stores the full-width decrement before narrowing its index. */
    u32 depth = flow->depth - 1u;
    flow->depth = depth;
    flow->selector = flow->entries[(u16)depth];
}

/* The original publishes two complete eight-byte packed coordinates.
 * Direct typed copies do not make each local point address-taken. */
struct CursorPointState {
    u8 field00[38];
    u8 dirty, field27;
    struct PackedPoint current, target;
};
extern struct CursorPointState data_0200F390;
#define StorePackedPoint(point) do { \
    data_0200F390.target = (point); \
    data_0200F390.current = (point); \
    data_0200F390.dirty = 1; \
} while (0)
#define PublishPoint(node_value, point) do { \
    const struct BattleNode *publish_node = (node_value); \
    (point).x = publish_node->x >> 5; \
    (point).y = publish_node->y >> 5; \
    (point).height = publish_node->height >> 4; \
    StorePackedPoint(point); \
} while (0)

/* These three callers consume only the published cursor state. The packed
 * temporary belongs to that inline publication, not to the controller. */
static inline void PublishNodePoint(const struct BattleNode *node)
{
    struct PackedPoint point;
    PublishPoint(node, point);
}

u32 AdvanceActionDecision(struct ActionDecision *record, u32 first_input,
                          u32 second_input)
{
    u16 input = first_input;
    u16 secondary = second_input;
    s32 index, count, result;
    s32 coordinate_x, direction;
    u16 saved_action, saved_equipment;
    struct BattleNode *node, *source_node, *allowed_node;
    union ActionScratch scratch;

    if (record->flags & 0xc0) {
        if (record->delay <= 15)
            record->delay++;
        else if (record->flags & 0x80) {
            record->flags &= ~0x80;
            ResetManagedHalfwords();
        }
        if ((u16)ServiceManagedResult() != 0)
            record->flags &= ~0x40;
    }
    if (record->flags & 0x20)
        StepListColors(&record->list, 9);
    if (record->flags & 0x10) {
        record->fade_tick--;
        if ((s8)record->fade_tick <= 0) {
            record->fade_factor += record->fade_increment;
            if (record->fade_factor <= 0) {
                record->fade_factor = 0;
                record->fade_increment = 8;
                record->fade_cycles--;
                if (record->fade_cycles == 0) {
                    record->fade_cycles = 2;
                    record->fade_tick = 24;
                }
            }
            if (record->fade_factor > 30) {
                record->fade_factor = 31;
                record->fade_increment = (u8)-8;
            }
            if ((s8)record->fade_tick == 0) {
                s32 bank;
                for (bank = 0; bank <= 2; bank++) {
                    u16 *out = (u16 *)(ADDR_03003A60 + 196 + bank * 32);
                    const u16 *source = (const u16 *)(ADDR_03003A60 + 4 + bank * 32);
                    for (index = 13; index >= 0; index--) {
                        u16 color = *source;
                        s32 red = color & 31;
                        s32 green = (color & 0x3e0) >> 5;
                        s32 blue = (color & 0x7c00) >> 10;
                        s32 factor = record->fade_factor;
                        red += SignedDivide((31 - red) * factor, 31);
                        green += SignedDivide((31 - green) * factor, 31);
                        blue += SignedDivide((31 - blue) * factor, 31);
                        if (red > 30) red = 31;
                        if (green > 30) green = 31;
                        if (blue > 30) blue = 31;
                        *out++ = red | ((u32)green << 5) | ((u32)blue << 10);
                        source++;
                    }
                }
                record->fade_tick = 4;
            }
        }
    }
    if (record->flags & 0x80) return 0;
    if (record->flags & 1) {
        secondary = 0;
        input &= 1;
        if (ReadGameFlag(13) != 0 && (u8)ReadAdvanceMode() == 2)
            input |= 1;
        if ((s8)record->wait_count == 0)
            input |= 1;
        else {
            record->wait_count--;
            if (record->wait_count == 0) input = 1;
        }
    }

    switch (record->flow.selector) {
    case 26:
        if (record->action != 0) {
            u16 request_code = *(const u16 *)(ADDR_0855187C + 28 * record->action + 22);
            if (request_code != 0) {
                RequestFlaggedAction(request_code);
                record->flags |= 0x40;
                record->delay = 0;
            }
        }
        goto pop;
    case 31: {
        if (record->flags & 0x20) {
            struct ExchangeList *list = &record->list;
            s32 member_index;
            for (member_index = 0; member_index < list->count; member_index++)
                ExchangeNodeState(list->nodes[member_index], list->saved_states[member_index]);
            SetContextFlag(record->primary->context, 1);
            record->flags &= ~0x20;
        }
        if (record->primary->direction != record->saved_direction)
            ApplyEntityOperation(record->primary, 10, (s8)record->saved_direction, 0);
        PublishNodePoint(record->primary);
        return 2;
    }
    case 30:
        if (record->flags & 0x10) {
            count = record->member_count;
            {
                struct BattleNode **member = record->members;
                if (count != 0) {
                    do {
                        RefreshNodeStatus(*member++);
                    } while (--count != 0);
                }
            }
            SetContextFlag(record->primary->context, 1);
            record->flags &= ~0x10;
        }
        if (record->flags & 0x20) {
            struct ExchangeList *list = &record->list;
            s32 member_index;
            for (member_index = 0; member_index < list->count; member_index++)
                ExchangeNodeState(list->nodes[member_index], list->saved_states[member_index]);
            SetContextFlag(record->primary->context, 1);
            record->flags &= ~0x20;
        }
        return 1;
    case 20:
        {
            s16 x = record->temporary->x;
            u32 height = (u8)ReadCellHeight((u8)(record->temporary->x >> 5),
                                           (u8)(record->temporary->y >> 5));
            BeginCoordinateTransition(x, height << 4, record->temporary->y);
            record->flow.selector = 21;
            return 0;
        }
    case 21:
        if (PollCoordinateTransition() != 0) return 0;
        goto pop;
    case 13:
        CloseUnitTask(GetUnitTask(1));
        CloseUnitTask(GetUnitTask(0));
        record->flow.selector = 14;
        return 0;
    case 14: {
        register u32 tasks_ready __asm__("r0");
        if ((GetUnitTask(1) != 0 && ((u8)ReadUnitTaskState(GetUnitTask(1)) & ~0x10) != 3)
         || (GetUnitTask(0) != 0 && ((u8)ReadUnitTaskState(GetUnitTask(0)) & ~0x10) != 3))
            tasks_ready = 0;
        else
            tasks_ready = 1;
        /* The native predicate joins in r0 after all helper calls. */
        __asm__("" : "+r"(tasks_ready));
        if (tasks_ready) {
            record->flags &= ~0x0c;
            goto pop;
        }
        return 0;
    }
    case 25:
        if (record->saved != 0) {
            PublishNodePoint(record->saved);
            RefreshCursorActor(record->primary->context, CURSOR_BYTE(40), CURSOR_BYTE(44));
        }
        goto pop;
    case 24:
        if (record->saved != 0) {
            void *unit = record->saved->unit;
            u32 flags = QueryCursorUnitFlags();
            CreateUnitTask(unit, (u8)(flags | 1));
        }
        goto pop;
    case 28:
        record->wait_count = ReadGameFlag(13) && (u8)ReadAdvanceMode() == 2 ? 8 : 32;
        goto pop;
    case 29:
        record->wait_count = ReadGameFlag(13) && (u8)ReadAdvanceMode() == 2 ? 16 : 64;
        goto pop;
    case 22:
        record->saved_mode = CURSOR_BYTE(32);
        SetCursorMode((u8 *)CURSOR_MODE_ADDRESS, 0);
        goto pop;
    case 23:
        if (record->saved != 0) {
            PublishNodePoint(record->saved);
        }
        SetCursorMode((u8 *)CURSOR_MODE_ADDRESS, record->saved_mode);
        goto pop;
    case 15:
        if (GetUnitTask(1) != 0) {
            PreparePairTasks(record->first, record->second, record->action,
                             record->equipment, record->variant, record->parameter);
            CreateUnitTask(record->first->unit, 34);
        } else {
            TestPairCode(record->first, record->second, record->action);
            CreateUnitTask(record->first->unit, 34);
            PreparePairTasks(record->first, record->second, record->action,
                             record->equipment, record->variant, record->parameter);
        }
        if (record->second != 0) {
            result = (u8)TestPairCode(record->first, record->second, record->action);
            CreateUnitTask(record->second->unit, result ? 231 : 227);
            record->flags |= 8;
        }
        record->flags |= 4;
        record->flow.selector = 16;
        return 0;
    case 16:
        if ((record->flags & 4) && ((u8)ReadUnitTaskState(GetUnitTask(1)) & ~0x10) != 2)
            return 0;
        if ((record->flags & 8) && ((u8)ReadUnitTaskState(GetUnitTask(0)) & ~0x10) != 2)
            return 0;
        goto pop;
    case 17:
        if (record->first != 0) {
            if (!(record->flags & 4)) CreateUnitTask(record->first->unit, 2);
            record->flags |= 4;
            PreparePairTasks(record->first, record->second, record->action,
                             record->equipment, record->variant, record->parameter);
        }
        if (record->second != 0) {
            if (!(record->flags & 8)) CreateUnitTask(record->second->unit, 195);
            record->flags |= 8;
        }
        goto pop;
    case 18:
        if (record->first != 0) {
            if (!(record->flags & 4)) CreateUnitTask(record->first->unit, 2);
            record->flags |= 4;
            PreparePairTasks(record->first, record->second, record->action,
                             record->equipment, record->variant, record->parameter);
        }
        if (record->second != 0) {
            if (!(record->flags & 8)) CreateUnitTask(record->second->unit, 195);
            record->flags |= 8;
        }
        goto pop;
    case 4:
        if (!(record->flags & 0x10)) {
            source_node = record->primary;
            node = FindActor(source_node->context, (s8)record->result_x, (s8)record->result_y);
            record->member_count = QueryMemberList(source_node, node, record->members, 0);
        }
        /* The original falls through to the same initialization join as 5. */
    case 5:
        record->fade_cycles = 2;
        record->fade_tick = 0;
        count = record->member_count;
        {
            struct BattleNode **member = record->members;
            if (count != 0) {
                do {
                    ReadUnitSlot((*member)->unit, &scratch.slot);
                    ExchangeNodeState(*member++, (u32)scratch.slot + 6);
                } while (--count != 0);
            }
        }
        CallCopy((void *)ADDR_03003B20, (const void *)ADDR_03003A60, 96,
                 *(void (**)(void *, const void *, u32))ADDR_0836D4BC);
        record->fade_increment = 8;
        record->fade_tick = 4;
        record->fade_factor = 0;
        record->flags |= 0x10;
        SetContextFlag(record->primary->context, 0);
        /* Native case5 owns an inline pop with its retained entries root;
         * the other selectors use the separate shared pop tail. */
        PopState(record);
        return 0;
    case 3:
        record->flow.selector = record->program[record->program_index];
        record->program_index++;
        {
            record->flow.entries[record->flow.depth++] = record->flow.selector;
            record->flow.selector = record->program[record->program_index];
        }
        return 0;
    case 0:
        if (record->flags & 0x100) {
            record->flow.selector = 30;
            PushCurrent(record, 13);
        } else if (record->flags & 1) {
            if (input & 1) {
                record->flow.selector = 30;
                PushCurrent(record, 13);
                goto sound100;
            }
        } else if (record->flags & 2) {
            BeginActionChoice();
            record->flow.selector = 2;
        } else record->flow.selector = 1;
        return 0;
    case 1:
        BeginActionChoice();
        record->flow.selector = 2;
        return 0;
    case 2:
        result = (s16)ServiceManagedResult();
        if (result == 0) return 0;
        if (result != -1 && (u16)GetManagedResultCode() == 18) {
            record->flow.selector = 30;
            PushCurrent(record, 13);
            return 0;
        }
        record->program_index--;
        goto pop;
    case 19:
        record->temporary = record->primary;
        record->flow.selector = 20;
        return 0;
    case 11:
        ResetContinuationBuffers();
        goto pop;
    case 12:
        RunDisplaySetup();
        NotifyWorkspaceEnded();
        goto pop;
    case 6: {
        s32 kind;
        if (record->program_index < 0) goto pop;
        kind = record->program[record->program_index] & 15;
        if (kind == 4) {
            if (record->program_index == 0) {
                BeginBattleTransition();
                if (record->flags & 0x20) {
                    struct ExchangeList *list = &record->list;
                    s32 member_index;
                    for (member_index = 0; member_index < list->count; member_index++)
                        ExchangeNodeState(list->nodes[member_index], list->saved_states[member_index]);
                    SetContextFlag(record->primary->context, 1);
                    record->flags &= ~0x20;
                }
                CallClear(&record->list, 160, *(void (**)(void *, u32))ADDR_0836D4B8);
                scratch.visitor.capture.action = record->action;
                scratch.visitor.capture.equipment = record->equipment;
                scratch.visitor.capture.source = record->primary;
                scratch.visitor.capture.out = record->points;
                scratch.visitor.capture.count = 0;
                VisitContext(scratch.visitor.capture.source->context, CaptureCoordinates, &scratch.visitor.capture);
                record->point_count = scratch.visitor.capture.count;
                source_node = record->primary;
                BuildExchangeList(source_node->context, source_node, &record->list,
                    record->points, record->point_count, record->action,
                    record->equipment, 255, 255);
                for (index = 0; index < record->list.count; index++) {
                    ExchangeNodeState(record->list.nodes[index], 9);
                    record->list.node_marks[index] = 0;
                }
                CallCopy((void *)(ADDR_03003A60 + 288), (const void *)(ADDR_03003A60 + 480), 32,
                    *(void (**)(void *, const void *, u32))ADDR_0836D4BC);
                record->flags |= 0x20;
                SetContextFlag(record->primary->context, 0);
            }
            record->temporary = record->primary;
            SetCursorMode((u8 *)CURSOR_MODE_ADDRESS, 0);
            PushCurrent(record, 13);
            PushCurrent(record, 0);
            if (record->flags & 1) PushCurrent(record, 28);
            PushCurrent(record, 20);
            PushCurrent(record, 13);
            return 0;
        }
        node = record->primary;
        if (kind == 1 && (record->flags & 1)) {
            result = (s8)DirectionFromDelta((s8)(record->requested_x - (node->x >> 5)),
                                          (s8)(record->requested_y - (node->y >> 5)));
            node = record->primary;
            if (result != node->direction)
                ApplyEntityOperation(node, 0, result, 0);
        }
        node = record->primary;
        scratch.request.unit = node->unit;
        scratch.request.x = (u16)node->x >> 5;
        scratch.request.y = (u16)node->y >> 5;
        scratch.request.equipment = record->equipment;
        scratch.request.action = record->action;
        scratch.request.target_x = record->result_x;
        scratch.request.target_y = record->result_y;
        if (record->program_index == 0)
            result = (s8)node->direction;
        else {
            result = (s8)DirectionFromDelta((s8)(scratch.request.target_x - scratch.request.x),
                                          (s8)(scratch.request.target_y - scratch.request.y));
            if (result < 0) result = record->primary->direction;
        }
        record->point_count = BuildCoordinateList(&scratch.request, (s8)result,
            record->options[record->program_index], record->points);
        record->flow.selector = (u16)(kind - 2) <= 1 ? 9 : 7;
        return 0;
    }
    case 7:
        if (record->flags & 0x40) return 0;
        if (record->flags & 2) SetHighlightModes(4, 4);
        else SetHighlightModes(3, 3);
        record->flow.selector = 8;
        return 0;
    case 8: {
        s32 point_count, remaining;
        struct GridPoint *point;
        if ((u8)IsSharedSelectorThree() == 0) return 0;
        point_count = record->point_count;
        point = record->points;
        if (point_count > 0) {
            u32 mode_input = 2;
            u32 encoded_mode;
            /* Original LSL24/LSR24 carries this byte in the high lane across
             * calls; both arithmetic operations are explicit, no fixed home. */
            __asm__("" : "+r"(mode_input));
            encoded_mode = mode_input << 24;
            remaining = point_count;
            do {
                EvaluateCellCorners(point->x, point->y, encoded_mode >> 24);
                remaining--;
                point++;
            } while (remaining != 0);
        }
        SetSharedUpdateTwo();
        record->flow.selector = 9;
        return 0;
    }
    case 9: {
        s32 kind;
        s32 mode_bit;
        s8 *command_index;
        struct ExchangeList *restore_list;
        record->flow.selector = 10;
        if (({ u32 restore_flag = record->flags & 0x20;
               restore_list = &record->list;
               /* Original 080B69DC..E0 captures this field address before
                * the restore loop and clear call, reads it only at 6A4A. */
               command_index = &record->program_index;
               __asm__("" : "+r"(command_index)); restore_flag; })) {
            s32 member_index;
            /* Real list root and per-traversal ordinal; count is reloaded
             * after each call because the list is helper-visible. */
            for (member_index = 0; member_index < restore_list->count; member_index++)
                ExchangeNodeState(restore_list->nodes[member_index], restore_list->saved_states[member_index]);
            SetContextFlag(record->primary->context, 1);
            record->flags &= ~0x20;
        }
        CallClear(restore_list, 160, *(void (**)(void *, u32))ADDR_0836D4B8);
        kind = record->program[*command_index] & 15;
        mode_bit = kind;
        /* Retain the original program mask through the kind1 helper calls. */
        __asm__("" : "+r"(mode_bit));
        switch (kind) {
        case 0: {
            if (record->flags & 0x0c) {
                record->flow.selector = 9;
                PushCurrent(record, 13);
                return 0;
            }
            if (CURSOR_BYTE(32) == 0) {
                struct PackedPoint point9a;
                point9a.x = (s8)record->result_x;
                point9a.y = (s8)record->result_y;
                point9a.height = ReadCellHeight((u8)point9a.x, (u8)point9a.y);
                StorePackedPoint(point9a);
            }
            source_node = record->primary;
            BuildExchangeList(source_node->context, source_node, &record->list,
                record->points, record->point_count, record->action, record->equipment,
                (u8)CURSOR_HALF(40), (u8)CURSOR_HALF(44));
            if (record->flags & 1) {
                SetCursorMode((u8 *)CURSOR_MODE_ADDRESS, 0);
                record->saved_mode = 0;
                record->saved = FindActor(record->primary->context,
                    (s8)record->requested_x, (s8)record->requested_y);
                coordinate_x = (s8)record->requested_x * 32 + 16;
                result = (u8)ReadCellHeight(record->requested_x, record->requested_y);
                BeginCoordinateTransition(coordinate_x, result << 4,
                    (s8)record->requested_y * 32 + 16);
                PushCurrent(record, 28);
                PushCurrent(record, 23);
                PushCurrent(record, 24);
                PushCurrent(record, 21);
                goto clear_cursor_scratch;
            }
            SetCursorMode((u8 *)CURSOR_MODE_ADDRESS, 1);
            goto clear_cursor_scratch;
        }
        case 1: {
            union { u32 word; u8 low; } unavailable_modes;
            CallClear((void *)ADDR_02010050, 12, *(void (**)(void *, u32))ADDR_0836D4B8);
            *(u8 *)ADDR_02010058 = 255;
            *(u8 *)ADDR_02010059 = 255;
            kind &= record->flags;
            if (kind) PushCurrent(record, 28);
            {
            /* Original AND/STR/CMP share R3 only until this actual guard. */
            u32 observed_flags = record->flags;
            register u32 condition __asm__("r3") = 0x0c;
            __asm__("" : "+r"(condition));
            condition &= observed_flags;
            unavailable_modes.word = condition;
            __asm__("" : "+r"(condition));
            if (condition) {
                record->flow.selector = 9;
                PushCurrent(record, 13);
                return 0;
            }
            }
            {
            register u16 *action_field __asm__("r9");
            {
                struct BattleNode *source_node;
                source_node = record->primary;
                BuildExchangeList(source_node->context, source_node, &record->list,
                    record->points, record->point_count, ({ action_field = &record->action;
                     /* Native first definition follows point-count read. */
                     __asm__("" : : "r"(action_field)); *action_field; }), record->equipment,
                    CURSOR_BYTE(40), CURSOR_BYTE(44));
            }
            SetCursorMode((u8 *)CURSOR_MODE_ADDRESS, 0);
            if (record->list.count == 0) {
                coordinate_x = record->primary->x;
                result = (u8)ReadCellHeight((u8)(record->primary->x >> 5),
                                           (u8)(record->primary->y >> 5));
                BeginCoordinateTransition(coordinate_x, result << 4, record->primary->y);
                BeginBattleTransition();
                PushCurrent(record, 21);
                goto begin_direction;
            }
            node = record->list.nodes[0];
            record->temporary = node;
            record->saved = node;
            record->result_x = *((u8 *)node->unit + 246);
            record->result_y = *((u8 *)record->saved->unit + 247);
            {
                struct BattleNode *source_node;
                source_node = record->primary;
                node = record->saved;
                __asm__("" : : "r" (action_field));
                BuildExchangeList(source_node->context, source_node, &record->list,
                    record->points, record->point_count, *action_field, record->equipment,
                    (u8)(node->x >> 5), (u8)(node->y >> 5));
            }
            /* The retained mask is consumed in r7 after both list builds. */
            mode_bit &= record->flags;
            __asm__("" : "+r"(mode_bit));
            record->saved_mode = mode_bit ? unavailable_modes.low : 4;
            PushCurrent(record, 23);
            {
                /* The original has one actual stack update in each arm. */
                if (record->flags & 1) PushCurrent(record, 24);
                else PushCurrent(record, 25);
            }
            PushCurrent(record, 20);
            CloseUnitTask(GetUnitTask(0));
            goto begin_direction;
            }
        }
        default:
            return 0;
        case 2:
        case 3: {
        struct PackedPoint selection;
        BeginBattleTransition();
        {
        struct PackedPoint point9b;
        point9b.x = (s8)record->result_x;
        point9b.y = (s8)record->result_y;
        point9b.height = ReadCellHeight((u8)point9b.x, (u8)point9b.y);
        StorePackedPoint(point9b);
        }
        source_node = record->primary;
        BuildExchangeList(source_node->context, source_node, &record->list,
            record->points, record->point_count, record->action, record->equipment,
            record->result_x, record->result_y);
        if (record->list.count > 0 && !(record->flags & 1)) SetCursorMode((u8 *)CURSOR_MODE_ADDRESS, 4);
        else SetCursorMode((u8 *)CURSOR_MODE_ADDRESS, 0);

        /* Original B7004: shared by the two area kinds after their own setup. */
        PushCurrent(record, 29);
        PushCurrent(record, 26);
        saved_action = record->action;
        saved_equipment = record->equipment;
        source_node = record->primary;
        node = FindActor(source_node->context, (s8)record->result_x, (s8)record->result_y);
        if (node != 0 && (u8)PendingEffect(source_node->unit, node->unit,
                                         saved_action, saved_equipment) != 0)
            allowed_node = node;
        else allowed_node = 0;
        if (!(record->flags & 2)) allowed_node = 0;
        for (index = 0; index < record->list.count; index++) {
            if (allowed_node == 0 || record->list.nodes[index] == allowed_node) {
                ExchangeNodeState(record->list.nodes[index], 9);
                record->list.node_marks[index] = 0;
            }
        }
        CallCopy((void *)(ADDR_03003A60 + 288), (const void *)(ADDR_03003A60 + 480), 32,
            *(void (**)(void *, const void *, u32))ADDR_0836D4BC);
        record->flags |= 0x20;
        SetContextFlag(record->primary->context, 0);
        record->first = record->primary;
        if (record->flags & 2) PushCurrent(record, 4);
        else {
            record->second = record->saved;
            PushCurrent(record, 15);
        }
        if (!(record->flags & 0x0c)) PushCurrent(record, 13);
        {
            s32 working_x, working_y;
            working_x = (s8)record->result_x;
            selection.x = working_x;
            working_y = (s8)record->result_y;
            selection.y = working_y;
            count = record->point_count;
            for (index = 0; index < count; index++) {
                if (working_x == record->points[index].x && working_y == record->points[index].y)
                    goto matching_coordinate;
            }
        }
        if (record->list.count > 0) {
            struct PackedPoint point9c;
            PublishPoint(record->list.nodes[0], point9c);
            saved_action = record->action;
            saved_equipment = record->equipment;
            source_node = record->primary;
            node = FindActor(source_node->context, (s8)point9c.x, (s8)point9c.y);
            if (node == 0 || (u8)PendingEffect(source_node->unit, node->unit,
                                              saved_action, saved_equipment) == 0)
                node = 0;
            record->second = node;
            record->list.selected = 0;
            selection.x = point9c.x;
            selection.y = point9c.y;
        } else {
            struct PackedPoint point9d;
            point9d.x = (s8)record->result_x;
            point9d.y = (s8)record->result_y;
            point9d.height = ReadCellHeight((u8)point9d.x, (u8)point9d.y);
            StorePackedPoint(point9d);
        }
        goto transition_to_selection;

matching_coordinate:
        saved_action = record->action;
        saved_equipment = record->equipment;
        source_node = record->primary;
        node = FindActor(source_node->context, (s8)record->result_x, (s8)record->result_y);
        if (node == 0 || (u8)PendingEffect(source_node->unit, node->unit,
                                          saved_action, saved_equipment) == 0)
            node = 0;
        record->second = node;
        if (node != 0) {
            record->list.selected = 0;
            while (record->list.selected < record->list.count) {
                node = record->list.nodes[record->list.selected];
                if ((node->x >> 5) == (s8)record->result_x &&
                    (node->y >> 5) == (s8)record->result_y)
                    goto transition_to_selection;
                record->list.selected++;
            }
            record->list.selected = 0;
        } else if (record->list.count > 0) {
            struct PackedPoint point9e;
            PublishPoint(record->list.nodes[0], point9e);
            record->second = FindActor(record->primary->context, (s8)point9e.x, (s8)point9e.y);
            record->list.selected = 0;
        }
transition_to_selection:
        coordinate_x = (s16)(selection.x * 32 + 16);
        result = (u8)ReadCellHeight((u8)selection.x, (u8)selection.y);
        BeginCoordinateTransition(coordinate_x, result << 4, (s16)(selection.y * 32 + 16));
        PushCurrent(record, 21);
        return 0;
        }
    }
    }
    case 10: {
        s32 kind;
        s32 selection_x, selection_y;
        s32 command_byte_offset;
        u16 *program;
        /* Selector10 reads the low byte; selectors6/9 read the halfword. */
        command_byte_offset = record->program_index * 2;
        program = record->program;
        kind = ((u8 *)program)[command_byte_offset] & 15;
        result = 0;
        if (!(record->flags & 2) || kind != 2)
            result = (u8)AdvanceListSelection(&record->list, input,
                (s8)CURSOR_BYTE(40), (s8)CURSOR_BYTE(44));
        if (result != 0) {
            node = record->list.nodes[record->list.selected];
            record->temporary = node;
            record->saved = node;
            if (record->options[record->program_index] == 0) {
                record->second = node;
                PushCurrent(record, 23);
                if (CURSOR_BYTE(32) != 1)
                    {
                /* The original has one actual stack update in each arm. */
                if (record->flags & 1) PushCurrent(record, 24);
                else PushCurrent(record, 25);
            }
                PushCurrent(record, 20);
                PushCurrent(record, 22);
                CloseUnitTask(GetUnitTask(0));
                CloseUnitTask(GetUnitTask(1));
                return 0;
            }
            record->second = node;
            PushCurrent(record, 23);
            PushCurrent(record, 20);
            PushCurrent(record, 15);
            PushCurrent(record, 22);
            return 0;
        }
        if (kind == 0) {
            if (input & 1) {
                if (record->flags & 1) {
                    record->result_x = record->requested_x;
                    record->result_y = record->requested_y;
                } else {
                    record->result_x = CURSOR_HALF(40);
                    record->result_y = CURSOR_HALF(44);
                }
                if (!(program[record->program_index] & 0x200) ||
                    (record->flags & 2)) {
                    selection_x = (s8)record->result_x;
                    selection_y = (s8)record->result_y;
                    count = record->point_count;
                    for (index = 0; index < count; index++) {
                        if (selection_x == record->points[index].x &&
                            selection_y == record->points[index].y)
                            goto selection_allowed;
                    }
                    goto sound106;
                }
selection_allowed:
                saved_action = record->action;
                saved_equipment = record->equipment;
                source_node = record->primary;
                node = FindActor(source_node->context, (s8)record->result_x, (s8)record->result_y);
                if (node == 0 || (u8)PendingEffect(source_node->unit, node->unit,
                                                  saved_action, saved_equipment) == 0)
                    node = 0;
                if ((program[record->program_index] & 0x80) &&
                    (u8)PendingArea(record->primary, record->result_x, record->result_y,
                                    record->equipment, record->action) == 0)
                    goto sound106;
                if ((program[record->program_index] & 0x100) &&
                    record->primary == node)
                    goto sound106;
                record->program_index++;
                record->flow.selector = 6;
                if (record->flags & 1) {
                    PushCurrent(record, 28);
                    SetCursorMode((u8 *)CURSOR_MODE_ADDRESS, 0);
                } else SetCursorMode((u8 *)CURSOR_MODE_ADDRESS, 4);
                PushCurrent(record, 12);
                PushCurrent(record, 11);
                goto sound100;
            }
            if (input & 2) {
                record->program_index--;
                if (record->program_index < 0) {
                    node = record->primary;
                    if ((node->x >> 5) == CURSOR_HALF(40) &&
                        (node->y >> 5) == CURSOR_HALF(44))
                        SetCursorMode((u8 *)CURSOR_MODE_ADDRESS, 4);
                    else SetCursorMode((u8 *)CURSOR_MODE_ADDRESS, 0);
                } else SetCursorMode((u8 *)CURSOR_MODE_ADDRESS, 4);
                record->flow.selector = 6;
                PushCurrent(record, 12);
                PushCurrent(record, 11);
                PlayService(104);
            }
            if (!(record->flags & 1))
                RefreshCursorActor(record->primary->context, CURSOR_BYTE(40), CURSOR_BYTE(44));
            return 0;
        }
        if (kind == 1) {
            direction = record->primary->direction;
            result = PollDirection(input, secondary);
            if (result == -2) {
                record->program_index--;
                SetCursorMode((u8 *)CURSOR_MODE_ADDRESS, 0);
                CloseUnitTask(GetUnitTask(0));
                record->flow.selector = 6;
                PushCurrent(record, 12);
                PushCurrent(record, 11);
                PlayService(104);
                return 0;
            }
            if (result == -1) {
                if (direction == record->primary->direction) return 0;
                if (!(program[record->program_index] & 0x70)) return 0;
                SetCursorMode((u8 *)CURSOR_MODE_ADDRESS, 0);
                CloseUnitTask(GetUnitTask(0));
                /* B79FE stores the saved R5=0, never an incidental return. */
                record->second = 0;
            } else {
                if (record->list.count == 0) goto sound106;
                PlayService(100);
                record->program_index++;
            }
            record->flow.selector = 6;
            PushCurrent(record, 12);
            PushCurrent(record, 11);
            return 0;
        }
        if (kind != 2 && kind != 3) return 0;
        if (input & 1) {
            if ((u8)PendingArea(record->primary, record->result_x, record->result_y,
                                record->equipment, record->action) == 0)
                goto sound106;
            record->program_index++;
            record->flow.selector = 6;
            PushCurrent(record, 13);
            if (record->flags & 0x40) record->flags |= 0x80;
            goto sound100;
        }
        if (!(input & 2)) return 0;
        if (record->flags & 0x10) {
            count = record->member_count;
            {
                struct BattleNode **member = record->members;
                if (count != 0) {
                    do {
                        RefreshNodeStatus(*member++);
                    } while (--count != 0);
                }
            }
            SetContextFlag(record->primary->context, 1);
            record->flags &= ~0x10;
        }
        if (record->flags & 0x20) {
            struct ExchangeList *list = &record->list;
            s32 member_index;
            for (member_index = 0; member_index < list->count; member_index++)
                ExchangeNodeState(list->nodes[member_index], list->saved_states[member_index]);
            SetContextFlag(record->primary->context, 1);
            record->flags &= ~0x20;
        }
        record->program_index--;
        record->flow.selector = 6;
        PushCurrent(record, 13);
        PlayService(104);
        if (record->flags & 0x40) record->flags |= 0x80;
        return 0;
    }
    case 27:
        return 0;
    default:
        return 0;
    }
pop:
    PopState(record);
    return 0;
sound100:
    PlayService(100);
    return 0;
sound106:
    PlayService(106);
    return 0;
clear_cursor_scratch:
    CallClear((void *)ADDR_02010050, 12, *(void (**)(void *, u32))ADDR_0836D4B8);
    *(u8 *)ADDR_02010058 = 255;
    *(u8 *)ADDR_02010059 = 255;
    return 0;
begin_direction:
    node = record->primary;
    direction = (u8)node->direction;
    if (record->flags & 1)
        direction = (u8)DirectionFromDelta((s8)(record->requested_x - (node->x >> 5)),
                                         (s8)(record->requested_y - (node->y >> 5)));
    node = record->primary;
    direction = (s8)direction;
    if (node->direction != direction) ApplyEntityOperation(node, 0, direction, 0);
    InitializeDirection(record->primary, -1, -1, -1, direction);
    StoreDirectionParameter(0);
    return 0;
}

/* Original external calls are linked by the declarative symbol map. */
