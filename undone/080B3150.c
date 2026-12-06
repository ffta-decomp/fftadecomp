/* Original B3150 constructor. Continues the retained worker2/worker6/worker5
 * reconstruction with ordinary typed fields and callback declarations. */
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;

typedef struct BattleUnit {
    u8 unknown000[246];
    s8 x246, y247;
} BattleUnit;
typedef struct BattleContent BattleContent;
typedef struct BattleActor {
    BattleUnit *unit;
    u8 unknown004[124];
    BattleContent *content;
} BattleActor;

typedef struct ActorSelection {
    BattleActor *excluded;
    BattleActor *target;
    BattleActor **output;
    u8 count;
    u8 mode;
} ActorSelection;

typedef struct BattleTargetWork {
    u8 unknown0000[0x141c];
    BattleActor *context;
    BattleActor *target;
    /* Physical spans between the observed fields, not runtime count guards. */
    BattleActor *first_targets[13];
    BattleActor *second_targets[56];
    u8 first_count, second_count;
    u16 initial_halfword;
    u16 flags, result;
    u32 unknown1540;
    u32 span1544, projection1548, projection154c;
    u8 unknown1550[44];
    u16 trailing157c;
    u8 unknown157e[70];
} BattleTargetWork;

#define OFF(T,F) ((u32)&((T *)0)->F)
typedef char selection_size[sizeof(ActorSelection) == 16 ? 1 : -1];
typedef char work_size[sizeof(BattleTargetWork) == 0x15c4 ? 1 : -1];
typedef char work_context[OFF(BattleTargetWork,context) == 0x141c ? 1 : -1];
typedef char work_target[OFF(BattleTargetWork,target) == 0x1420 ? 1 : -1];
typedef char work_first[OFF(BattleTargetWork,first_targets) == 0x1424 ? 1 : -1];
typedef char work_second[OFF(BattleTargetWork,second_targets) == 0x1458 ? 1 : -1];
typedef char work_count[OFF(BattleTargetWork,first_count) == 0x1538 ? 1 : -1];
typedef char work_end[OFF(BattleTargetWork,trailing157c) == 0x157c ? 1 : -1];

typedef void (*ClearCallback)(void *, u32);
typedef u32 (*ActorCallback)(BattleActor *, ActorSelection *);
extern ClearCallback data_0836D4B8;
/* Existing BX-R2 veneer consumes its third control operand as branch target;
 * it forwards only destination and byte count as the clear callback ABI. */
extern void CallClear(void *, u32, ClearCallback);
extern BattleTargetWork *AllocateGlobalPoolBytes(u32);
extern BattleActor *func_08099644(BattleContent *, s8, s8);
extern u32 func_08099C1C(BattleActor *, s8, s8);
extern u32 func_080C8240(BattleUnit *);
extern void VisitContextPayloadsAt18(BattleContent *, ActorCallback, ActorSelection *);
extern void VisitContextPayloadsAt14(BattleContent *, ActorCallback, ActorSelection *);
extern u32 AppendEligibleBattleActor(BattleActor *, ActorSelection *);
extern u32 func_081304E0(BattleUnit *);
extern u32 func_08130454(BattleUnit *, BattleUnit *, u32);

BattleTargetWork *BattleCallbackProducer_000B3150(
    BattleActor *context, u8 input_x, u8 input_y, u16 initial_halfword)
{
    BattleTargetWork *work;
    BattleActor *target;
    BattleUnit *unit;
    BattleActor **context_slot;
    BattleActor *first_context, *first_target;
    BattleActor *second_target;
    BattleActor *sum_context, *sum_target;
    BattleActor **first_output, **second_output, **cursor;
    register BattleActor **sum_base asm("r0");
    s32 remaining;
    ClearCallback clear;
    ActorSelection selection;
    u32 projection, total;
    register u32 allocation_size asm("r0");
    s32 index, count;

    /* Retained native T26 already showed this original input phase. */
    allocation_size=sizeof(BattleTargetWork);
    asm("" : "+r"(allocation_size));
    work = AllocateGlobalPoolBytes(allocation_size);
    {
    register ClearCallback *first_clear_cell asm("r1");
    register ClearCallback *clear_slot asm("r10");
    first_clear_cell = &data_0836D4B8;
    /* Native fresh R1 interval starts after Allocate returns in R0, and
     * ends at the real first load before the next callback. */
    asm("" : "+l"(first_clear_cell));
    clear_slot = first_clear_cell;
    /* Native317C..3180 captures the actual cell address for both later loads. */
    asm("" : "+r"(clear_slot));
    /* Native317C..3180 first read still consumes the fresh low address. */
    clear = *first_clear_cell;
    CallClear(work, sizeof(BattleTargetWork), clear);
    context_slot = &work->context;
    *context_slot = context;
    target = func_08099644(context->content, (s8)input_x, (s8)input_y);
    work->target = target;
    unit = target->unit;
    projection = func_08099C1C(target, unit->x246, unit->y247);
    work->projection154c = (projection << 12) + 0x1000;
    work->projection1548 = (projection << 12) + 0x1000;
    work->span1544 = 1536;
    work->initial_halfword = initial_halfword;

    first_context = *context_slot;
    first_target = work->target;
    first_output = work->first_targets;
    CallClear(&selection, sizeof(ActorSelection), *clear_slot);
    }
    selection.excluded = first_context;
    selection.target = first_target;
    selection.mode = 0;
    selection.output = first_output;
    selection.count = 0;
    if ((u8)func_080C8240(first_context->unit))
        VisitContextPayloadsAt18(first_context->content, AppendEligibleBattleActor, &selection);
    else
        VisitContextPayloadsAt14(first_context->content, AppendEligibleBattleActor, &selection);
    work->first_count = selection.count;

    {
    register u32 second_mode asm("r5");
    register BattleActor *second_context asm("r9");
    second_context = work->context;
    asm("" : : "r"(second_context));
    second_target = work->target;
    second_output = work->second_targets;
    second_mode = 1;
    asm("" : "+r"(second_mode));
    CallClear(&selection, sizeof(ActorSelection), data_0836D4B8);
    selection.excluded = second_context;
    selection.target = second_target;
    selection.mode = second_mode;
    selection.output = second_output;
    {
        register u32 count_zero asm("r1")=0;
        asm("" : "+r"(count_zero));
        selection.count = count_zero;
    }
    if ((u8)func_080C8240(({
        register BattleActor *status_context asm("r2") = second_context;
        asm("" : "+r"(status_context));
        status_context;
    })->unit))
        VisitContextPayloadsAt18(second_context->content, AppendEligibleBattleActor, &selection);
    else
        VisitContextPayloadsAt14(second_context->content, AppendEligibleBattleActor, &selection);
    work->second_count = selection.count;
    count = work->second_count;
    }

    sum_context = work->context;
    sum_target = work->target;
    sum_base = work->second_targets;
    asm("" : "+r"(sum_base));
    total = 0;
    asm("" : "+r"(total));
    if ((s32)total < count) {
        cursor = sum_base;
        remaining = count;
        do {
            total += func_081304E0((*cursor++)->unit);
        } while (--remaining != 0);
    }
    work->result = func_08130454(sum_context->unit, sum_target->unit, total);
    work->flags |= 4;
    work->trailing157c = 0;
    return work;
}
