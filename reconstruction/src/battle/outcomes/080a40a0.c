#define ADDR_0836D4BC 0x0836d4bc
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;
typedef struct Unit { u8 before_hp[24]; u16 current_hp; u8 before_position[220]; u8 x,y; } Unit;
typedef struct Actor { Unit *unit; } Actor;
typedef struct TargetRow {
    Actor *actor;
    u8 before_flags[8];
    u16 flags;
    u8 before_word_flags[2];
    u32 word_flags;
    u8 descriptor[8];
    u8 before_amount[2];
    u16 amount;
    u8 remaining[12];
} TargetRow;
typedef struct OutcomeBlock {
    Actor *actor;
    u16 flags;
    u8 before_mode[3];
    u8 mode,x,y;
    u8 before_sentinel[16];
    u8 sentinel;
    u8 before_targets[3];
    TargetRow first_target;
    u8 before_target_count[628];
    u8 target_count;
    u8 end_alignment[3];
} OutcomeBlock;
typedef struct OutcomeContext {u8 before_count[0x26bd];u8 count;} OutcomeContext;
typedef struct EffectWorkspace { Unit *actor,*target; u8 before_descriptor[8];u8 descriptor[8];u8 before_amounts[8];u16 amounts[2];u8 before_flags[2];u16 flags; } EffectWorkspace;
extern EffectWorkspace BattleEffectWorkspace;
extern void (*BattleCopyBytes)(const void*,void*,u32);
extern void InitializeEffect(u32,u32,u32);
extern void SelectEffectUnit(Unit*);
extern void SelectEffectChannel(u32);
extern u32 EffectChannelEnabled(void);
extern void PrepareEffectChannel(u32);
extern u32 CalculateEffectAmount(void);
extern void ApplySelectedEffect(void);
typedef char CheckRow[(sizeof(TargetRow)==44)?1:-1];
typedef char CheckBlock[(sizeof(OutcomeBlock)==708)?1:-1];

typedef char CheckWorkspaceFlags[((u32)&((EffectWorkspace*)0)->flags==38)?1:-1];

/* Existing retail BX r4 thunk; this binding emits no instructions. */


typedef struct EffectPayload {u8 descriptor[8];u8 before_amounts[8];u16 amounts[2];u8 before_flags[2];u16 flags;} EffectPayload;
extern u16 BattleEffectAmounts[2];

typedef void (*EffectCopyFunction)(const void *,void *,u32);
/* Real retail BX r3 dispatch, preserving r0/r1/r2 callback arguments. */
extern void DispatchEffectCopy(const void *,void *,u32,EffectCopyFunction);

void AppendFlaggedBattleOutcomes(OutcomeContext *) __asm__("CoreFrontier_000A40A0");
void AppendFlaggedBattleOutcomes(OutcomeContext *context)
{
    Actor *collected[13];
    s32 collected_count = 0;
    OutcomeBlock *block = (OutcomeBlock *)context;
    s32 index = 0;
    s32 original_count;
    Actor **write_cursor;
    s32 target_index;
    TargetRow *row;
    s32 channel;
    u32 amount;

    /* Retail has no separate capacity guard for this stack collection. */
    if (index < context->count) {
        /* Native retains this scan snapshot only after the entry guard succeeds. */
        original_count = context->count;
        write_cursor = collected;
        do {
            if (block->flags & 0x800) {
                *write_cursor++ = block->actor;
                collected_count++;
            }
            target_index = 0;
            if (target_index < block->target_count) {
                register u8 *live_target_count __asm__("ip") = &block->target_count;
                register u32 *target_flags __asm__("r1");
                register u32 actor_offset __asm__("r2");
                Actor **target_write;
                u8 *actor_base;
                register u32 target_mask __asm__("r8");
                __asm__("" : "+r"(live_target_count));
                target_flags = &block->first_target.word_flags;
                actor_offset = 0;
                /* Native flag cursor R1 coexists with the actual zero byte offset R2 here. */
                __asm__("" : "+r"(actor_offset) : "r"(target_flags));
                target_write = collected + collected_count;
                target_mask = 0x1000;
                /* The native loop mask exists before the independent actor-array base. */
                __asm__("" : "+r"(target_mask));
                actor_base = (u8 *)&block->first_target;
                __asm__("" : "+r"(actor_base));
                do {
                    if (*target_flags & target_mask) {
                        *target_write++ = *(Actor **)(actor_base + actor_offset);
                        write_cursor++;
                        collected_count++;
                    }
                    target_flags = (u32 *)((u8 *)target_flags + 44);
                    actor_offset += 44;
                    target_index++;
                } while (target_index < ({
                    register s32 observed_target_count __asm__("r7");
                    __asm__("mov %0, %1\n\tldrb %0, [%0]"
                            : "=l"(observed_target_count)
                            : "h"(live_target_count) : "memory");
                    observed_target_count;
                }));
            }
            index++;
            {
                register u32 collection_stride __asm__("r0") = sizeof(*block);
                __asm__("" : "+r"(collection_stride));
                block = (OutcomeBlock *)((u8 *)block + collection_stride);
            }
        } while (index < original_count);
    }
    if (!collected_count)
        return;
    block = ({
        register OutcomeContext *append_context __asm__("r3") = context;
        /* Native loads this actual root once, retaining it through live-count scaling. */
        __asm__("" : "+r"(append_context));
        (OutcomeBlock *)append_context + append_context->count;
    });
    index = 0;
    if (index < collected_count) {
        register u32 amount_address __asm__("r0");
        register EffectPayload *temporary __asm__("r8");
        amount_address = (u32)BattleEffectAmounts;
        /* Retail actual SUBR0/MOVR8; output pointer is fully defined. */
        __asm__("sub %0, %0, #16\n\tmov %1, %0" : "+l"(amount_address), "=h"(temporary) : : "cc");
        do {
        block->first_target.actor = collected[index];
        block->x = collected[index]->unit->x;
        block->y = collected[index]->unit->y;
        block->mode = 10;
        block->sentinel = 255;
        block->target_count = 1;
        {
            u16 *record_flags = &block->first_target.flags;
            /* A real halfword object, not a bit-field insertion into its containing record. */
            *record_flags |= 0xc0;
        }
        InitializeEffect(5,0,0);
        {
            Unit *selected_unit = block->first_target.actor->unit;
            BattleEffectWorkspace.actor = selected_unit;
            BattleEffectWorkspace.target = selected_unit;
        }
        channel = 0;
        for (; channel <= 2; channel++) {
            SelectEffectUnit(0);
            SelectEffectChannel((u8)channel);
            if ((u8)EffectChannelEnabled()) {
                PrepareEffectChannel(channel);
                SelectEffectUnit(block->first_target.actor->unit);
                amount = CalculateEffectAmount();
                if (channel <= 1) {
                    register u32 amount_byte_offset __asm__("r0") = (u32)channel * sizeof(u16);
                    register u16 *amount_table __asm__("r7") = BattleEffectAmounts;
                    /* Original ADD consumes exactly these initialized values. */
                    __asm__("add %0, %0, %1" : "+l"(amount_byte_offset) : "l"(amount_table) : "cc");
                    *(u16 *)amount_byte_offset = amount;
                }
                block->first_target.amount = amount;
                {
                    u16 *record_flags = &block->first_target.flags;
                    *record_flags |= 1;
                }
                block->first_target.actor->unit->current_hp -= amount;
                {
                    register EffectCopyFunction *copy_cell __asm__("r0") =
                        (EffectCopyFunction *)ADDR_0836D4BC;
                    register EffectCopyFunction callback __asm__("r3");
                    /* Original forms this initialized cell address after HP store. */
                    /* Actual function-pointer cell read; preserve its real memory dependency. */
                    __asm__("ldr %0, [%1]" : "=l"(callback) : "l"(copy_cell), "m"(*copy_cell));
                    DispatchEffectCopy(temporary->descriptor,
                                       block->first_target.descriptor,8,callback);
                }
                ApplySelectedEffect();
                {
                    register EffectCopyFunction *copy_cell __asm__("r1") =
                        (EffectCopyFunction *)ADDR_0836D4BC;
                    register EffectCopyFunction callback __asm__("r3");
                    /* The second real address is formed after effect application. */
                    /* Actual function-pointer cell read; preserve its real memory dependency. */
                    __asm__("ldr %0, [%1]" : "=l"(callback) : "l"(copy_cell), "m"(*copy_cell));
                    DispatchEffectCopy(block->first_target.descriptor,
                                       temporary->descriptor,8,callback);
                }
                {
                    register EffectPayload *flags_owner __asm__("r2");
                    __asm__("mov %0, %1" : "=l"(flags_owner) : "h"(temporary));
                    if (flags_owner->flags & 0x20)
                        block->first_target.word_flags |= 0x4000;
                }
            }
        }
        /* Native restores the actual current ordinal before advancing the record/root count. */
        index++;
        {
            register u32 append_stride __asm__("r3") = sizeof(*block);
            __asm__("add %0, %0, %1" : "+l"(block) : "l"(append_stride) : "cc");
        }
        context->count++;
        } while (index < collected_count);
    }
}
