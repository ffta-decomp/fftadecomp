#include "abi/upstream/shubshub/headers-abf21d825bd8/control_flags.h"

/* Selected upstream control_flags.h retains its original source attribution.
 * This body is reconstructed from complete original B351C..B41CC operations. */

typedef struct Object0809836C Object0809836C;
extern void RetailCall_0809836c(Object0809836C *, u16, s8, u16);
extern s32 RetailCall_08099c1c(u32, s32, s32);
extern u32 RetailCall_08099c64(u32);
extern u32 RetailCall_0809a530(u32, u32);
extern u32 RetailCall_0809a570(u32, u32, u32);
extern u32 RetailCall_0809a6c4(u32, u32);
extern void RetailCall_080a8390(s32, s32, s8 *, s8 *);
extern u32 RetailCall_080a92e4(s32, s32, s32, s32, u32);
extern u32 RetailCall_080ca7a4(u32, u32);
extern u32 RetailCall_080d3508(u32, u32, u32);
extern u32 RetailCall_080d376c(void);
extern u32 RetailCall_080d37ac(void);
extern u32 RetailCall_080d37c4(void);
extern u32 RetailCall_080d37f8(void);
extern u32 RetailCall_080d3864(u32);
extern u32 RetailCall_080d3878(u32);
extern u32 RetailCall_080e2bdc(u32);
extern u32 RetailCall_0812f0d8(u32, u32);
extern u32 RetailCall_08141520(u32);
typedef void (*ClearCallback)(u8 *, u32);
typedef u32 (*BattleRecordCallback)(u32, u32, u32, u32, u32, u32);
extern ClearCallback data_0836D4B8;
extern BattleRecordCallback data_08394034;
extern u32 RetailCall_0814168c(u32);

struct PendingHandleFlagWord { u32 flags; };
extern void RetailCall_08021de4(struct PendingHandleFlagWord *, u16, u16);
extern u32 RetailCall_0809a548(u32, u32, u32);
extern u32 RetailCall_080a83a4(u32, u32, u32, s32, s32);
extern u32 RetailCall_080a9940(u32);
extern u32 RetailCall_080a9d18(u32);
extern u32 RetailCall_080b2f20(u32);
extern u32 RetailCall_080bd130(u32);
extern u32 RetailCall_0814168c(u32);




/* The retail bridge at 0x08142254 branches through the ROM callback word. */

#define CONTEXT_BYTE(offset) (*(u8 *)((u32)context + (u32)(offset)))
#define CONTEXT_HALF(offset) (*(u16 *)((u32)context + (u32)(offset)))
#define CONTEXT_WORD(offset) (*(u32 *)((u32)context + (u32)(offset)))
#define WORD_AT(address) (*(u32 *)(u32)(address))
#define HALF_AT(address) (*(u16 *)(u32)(address))
#define BYTE_AT(address) (*(u8 *)(u32)(address))

/* The four independent 8-byte descriptors are passed as two words to A83A4.
 * Native RMW stores preserve their other halfword. The upper half of word1 is
 * unspecified and ignored by 9FDC0; it is not given an invented initializer. */
struct PackedCoordinates { s32 x : 16; s32 height : 16; s32 z : 16; };
/* Adjacent physical arrays:13 actor words at14E8,13 texture halfwords at151C,
 * then count at1536. No capacity or initialization is added. */
struct RecordList { u32 records[13]; u16 textures[13]; u16 count; };
/* Retail addresses these three actual adjacent words through offsets0/4/8. */
struct MotionCounters { u32 step; u32 value; s32 limit; };
typedef char motion_counter_size[sizeof(struct MotionCounters) == 12 ? 1 : -1];
typedef char list_count_offset[(u32)&((struct RecordList *)0)->count == 0x4e ? 1 : -1];
#define RECORD_LIST ((struct RecordList *)(context + 0x14e8))

typedef char packed_size[sizeof(struct PackedCoordinates) == 8 ? 1 : -1];

extern u32 func_080AB674(u8 *);
extern u32 func_080ABBD8(u8 *);
extern u32 func_080AC05C(u8 *);
extern u32 func_080ACC24(u8 *);
extern u32 func_080AD168(u8 *);
extern u32 func_080AD66C(u8 *);
extern u32 func_080AE7D8(u8 *);
extern u32 func_080AF230(u8 *);
extern u32 func_080AFF70(u8 *);
extern u32 func_080B0510(u8 *);
extern u32 func_080B0E78(u8 *);
extern u32 func_080B18C0(u8 *);
extern u32 func_080B264C(u8 *);

u32 BattleCallbackProducer_000B351C(u8 *context)
{
    u32 result;
    u32 state;
    u32 captured_action;
    s8 turn_a, turn_b;
    struct PackedCoordinates descriptor4, descriptor5, descriptor6, descriptor10;

    /* The entry toggles bit one before polling the retained action object. */
    CONTEXT_HALF(0x153c) = (u16)(CONTEXT_HALF(0x153c) ^ 2u);
    {
        u32 node_address = CONTEXT_WORD(0x14dc);
        if (node_address != 0 &&
            (u8)RetailCall_080d3878(node_address) != 0) {
            node_address = CONTEXT_WORD(0x14dc);
            RetailCall_080d3864(node_address);
            CONTEXT_WORD(0x14dc) = 0;
        }
    }

    captured_action = RetailCall_080a9940((u32)context);
    RetailCall_080a9d18((u32)context);
    state = CONTEXT_HALF(0x157c);
    if (state > 13u)
        goto pending_return;

    switch (state) {
    case 0: {
        s32 index;
        u32 helper_address;
        u8 *node;
        u16 *count_cell;
        if ((u8)RetailCall_080bd130(0) != 0)
            goto pending_return;
        index = 0;
        /* Retail carries this real count-cell address into the initial jump,
         * then replaces it after each helper call. */
        count_cell = &RECORD_LIST->count;
        goto test_state0_records;
    visit_state0_record: {
            u32 record_byte_offset = (u32)index * sizeof(u32);
            u8 *record_table_base;
            register u32 clear_mask __asm__("r1");
            /* These are the two independent addresses in the retail body:
             * form the table base before adding the actual byte index. */
            __asm__("" : "+r"(record_byte_offset), "+r"(context));
            record_table_base = context + 0x14e8;
            __asm__("" : "+r"(record_table_base));
            node = (u8 *)*(u32 *)(record_table_base + record_byte_offset);
            helper_address = *(u32 *)(node + 68);
            clear_mask = 0;
            /* The original prepares this real clear-mask argument before
             * building the two-instruction 256 set-mask value. */
            __asm__("" : : "r"(clear_mask));
            RetailCall_08021de4((struct PendingHandleFlagWord *)helper_address,
                               (u16)clear_mask, 256);
            ++index;
            /* Keep the actual retained context at the original post-call
             * address phase; the following limit is freshly addressed. */
            __asm__("" : "+r"(context));
            count_cell = &RECORD_LIST->count;
            }
    test_state0_records:
        if (index < *count_cell)
            goto visit_state0_record;
        CONTEXT_HALF(0x157c) = 1;
        goto pending_return;

    }

    case 1: {
        s32 index;
        u32 active_node_address;
        u8 *node;
        u32 *source_record_cell;
        {
        s32 next_fade_frame = CONTEXT_BYTE(0x1540) + 1u;
        CONTEXT_BYTE(0x1540) = (u8)next_fade_frame;
        if ((u8)next_fade_frame <= 16u) {
            if ((u8)RetailCall_0814168c(1) != 0)
                goto pending_return;
            if ((u8)RetailCall_0814168c(2) != 0)
                goto pending_return;
            if ((u8)RetailCall_0814168c(3) != 0)
                goto pending_return;
        }
        }
        RetailCall_0809a570(CONTEXT_WORD(0x1420), 0, 0x8000);
        source_record_cell = &CONTEXT_WORD(0x141c);
        RetailCall_0809a6c4(*(u32 *)(*source_record_cell + 128), 0);
        RetailCall_0809a548(*(u32 *)(*source_record_cell + 128), 0, 0x10006);

        active_node_address = CONTEXT_WORD(0x1420);
        node = (u8 *)active_node_address;
        *(u32 *)(node + 48) &= 0xfffefffbu;
        g_control_flags_03000940.bldcnt_lo = 64;
        g_control_flags_03000940.bldcnt_hi = 63;
        g_control_flags_03000940.bldalpha_lo = 15;
        g_control_flags_03000940.bldalpha_hi = 0;
        index = 0;
        if (index < RECORD_LIST->count) {
            BattleRecordCallback *callback_cell = &data_08394034;
            /* Original keeps the callback-slot address across both calls,
             * while re-forming the count address after each iteration. */
            __asm__("" : "+r"(callback_cell));
        visit_state1_record: {
            u32 record_byte_offset = (u32)index * sizeof(u32);
            u8 *record_table_base;
            u32 *candidate_cell;
            struct PendingHandleFlagWord *flag_handle;
            register u32 clear_mask __asm__("r1");
            u32 active_address;
            u8 *candidate;
            __asm__("" : "+r"(record_byte_offset), "+r"(context));
            record_table_base = context + 0x14e8;
            __asm__("" : "+r"(record_table_base));
            candidate_cell = (u32 *)(record_table_base + record_byte_offset);
            flag_handle = (struct PendingHandleFlagWord *)
                *(u32 *)(*candidate_cell + 68);
            clear_mask = 0;
            __asm__("" : : "r"(clear_mask));
            RetailCall_08021de4(flag_handle, (u16)clear_mask, 256);
            active_address = CONTEXT_WORD(0x1420);
            candidate = (u8 *)*candidate_cell;
            if (active_address != (u32)candidate) {
                u32 callback_argument = *(u32 *)(candidate + 84);
                (*callback_cell)(callback_argument, 1, 0, 0, 0, 0);
            }
            ++index;
            __asm__("" : "+r"(context));
            }
            if (index < RECORD_LIST->count)
                goto visit_state1_record;
        }
        CONTEXT_BYTE(0x1540) = 0;
        RetailCall_08141520(0x101);
        CONTEXT_HALF(0x157c) = 2;
        goto pending_return;

    }

    case 2: {
        s32 index;
        u32 node_address, helper_address;
        u8 *node;
        index = CONTEXT_BYTE(0x1540) + 1u;
        CONTEXT_BYTE(0x1540) = (u8)index;
        if ((u8)index <= 15u)
            g_control_flags_03000940.bldalpha_hi = (u8)index;
        else
            g_control_flags_03000940.bldalpha_lo = (u8)(30u - index);
        if (CONTEXT_BYTE(0x1540) <= 29u)
            goto pending_return;

        helper_address = CONTEXT_WORD(0x141c);
        helper_address = *(u32 *)(helper_address + 128);
        RetailCall_0809a548(helper_address, 0, 1);
        g_control_flags_03000940.bldcnt_lo = 0;
        g_control_flags_03000940.bldcnt_hi = 0;
        g_control_flags_03000940.bldalpha_lo = 15;
        g_control_flags_03000940.bldalpha_hi = 0;
        index = 0;
        if (index < RECORD_LIST->count) {
            u32 callback_stack_zero;
            u32 *active_cell_value = &CONTEXT_WORD(0x1420);
            BattleRecordCallback *callback_cell_value = &data_08394034;
            register u32 *active_record_cell __asm__("r8");
            BattleRecordCallback *callback_cell;
            /* Actual original copies of two distinct retained addresses.
             * Early-clobber separates the new high values from all inputs. */
            __asm__("mov %0, %3\n\tmov %1, %4\n\tmov %2, #0"
                : "=&h"(active_record_cell), "=&r"(callback_cell),
                  "=l"(callback_stack_zero)
                : "l"(active_cell_value), "l"(callback_cell_value) : "cc");
        visit_state2_record: {
            u32 record_byte_offset = (u32)index * sizeof(u32);
            u8 *record_table_base;
            register u32 *candidate_cell __asm__("r1");
            register u32 *active_low __asm__("r2");
            u32 active_address, candidate_address;
            u8 *candidate;
            __asm__("" : "+r"(record_byte_offset), "+r"(context));
            record_table_base = context + 0x14e8;
            __asm__("" : "+r"(record_table_base));
            candidate_cell = (u32 *)(record_table_base + record_byte_offset);
            __asm__("" : "+l"(candidate_cell));
            /* Retail copies the actual retained field address from a high
             * register into R2 before the ordinary word read. */
            __asm__("mov %0, %1" : "=l"(active_low) : "h"(active_record_cell));
            active_address = *active_low;
            candidate_address = *candidate_cell;
            candidate = (u8 *)candidate_address;
            if (active_address != candidate_address) {
                u32 callback_argument = *(u32 *)(candidate + 84);
                /* Keep the real target as a memory function designator:
                 * agbcc loads it after storing the outgoing stack arguments. */
                (*callback_cell)(callback_argument, 0, 0, 0,
                         callback_stack_zero, callback_stack_zero);
            }
            ++index;
            /* Original freshly addresses the count after this call phase. */
            __asm__("" : "+r"(context));
            }
            if (index < RECORD_LIST->count)
                goto visit_state2_record;
        }
        node_address = CONTEXT_WORD(0x1420);
        node = (u8 *)node_address;
        *(u32 *)(node + 48) &= ~1u;
        RetailCall_080d376c();
        CONTEXT_HALF(0x157c) = 3;
        goto pending_return;

    }

    case 3: {
        u32 active_node_address;
        u8 *node;
        if ((u8)RetailCall_080d37f8() == 0)
            goto pending_return;
        {
            u32 node_14e0 = RetailCall_080d3508(346, 0, 0);
            CONTEXT_WORD(0x14e0) = node_14e0;
        }
        {
            u32 node_14e4 = RetailCall_080d3508(0x15b, 0, 0);
            CONTEXT_WORD(0x14e4) = node_14e4;
        }
        {
            u32 node_14dc = RetailCall_080d3508(342, 0, 1);
            CONTEXT_WORD(0x14dc) = node_14dc;
        }

        if ((CONTEXT_HALF(0x153c) & 4u) == 0) {
            struct MotionCounters *motion = (struct MotionCounters *)(context + 0x1544);
            u32 value = motion->value;
            u32 step = motion->step;
            s32 maximum;
            value += step;
            motion->value = value;
            step -= 153u;
            motion->step = step;
            maximum = motion->limit;
            if (maximum >= (s32)value && (s32)step <= 0)
                motion->value = (u32)maximum;
            {
                u8 *source_node = (u8 *)CONTEXT_WORD(0x141c);
                s32 direction = (s8)source_node[31];
                u16 item;
                /* Retail 38BE reads direction before forming the item address.
                 * Retain that real context-address phase after the read. */
                __asm__("" : "+r"(context) : "r"(direction));
                item = CONTEXT_HALF(0x153a);
                RetailCall_0809836c((Object0809836C *)source_node, 6, direction, item);
            }
        }

        {
            u8 *source_node = (u8 *)CONTEXT_WORD(0x141c);
            u8 saved_direction = source_node[31];
            /* Retail 38D2 observes the source before forming the target.
             * Preserve this actual context-address phase and byte value. */
            __asm__("" : "+r"(context) : "r"(saved_direction));
            CONTEXT_BYTE(0x1541) = saved_direction;
        }
        active_node_address = CONTEXT_WORD(0x1420);
        node = (u8 *)active_node_address;
        if ((*(u32 *)(node + 48) & 72u) == 64u) {
            result = (u32)(s32)(s8)node[31];
            RetailCall_0809836c((Object0809836C *)(active_node_address), 1, result, 0);
            active_node_address = CONTEXT_WORD(0x1420);
            RetailCall_0809a530(active_node_address, 1);
            active_node_address = CONTEXT_WORD(0x1420);
            RetailCall_0809a570(active_node_address, 0, 256);
        }
        CONTEXT_HALF(0x157c) = 4;
        goto pending_return;

    }

    case 4: {
        u32 next_bits;
        u32 counter_bits;
        s32 next_value;
        s32 counter;
        s32 maximum;
        u32 *active_record;
        u8 *source_record;
        u32 result_word;
        s32 first_coordinate;
        s32 second_coordinate;
        s32 direction_flag;
        struct MotionCounters *motion;

        motion = (struct MotionCounters *)(context + 0x1544);
        next_bits = motion->value;
        counter_bits = motion->step;
        next_bits += counter_bits;
        motion->value = next_bits;
        counter_bits -= 153u;
        motion->step = counter_bits;
        next_value = (s32)next_bits;
        counter = (s32)counter_bits;
        maximum = motion->limit;
        if (maximum >= next_value && counter <= 0)
            motion->value = (u32)maximum;

        if ((maximum >= next_value && counter <= 0) || (CONTEXT_HALF(0x153c) & 4u) != 0) {
            CONTEXT_WORD(0x1544) = 0x00000a00;
            CONTEXT_HALF(0x157c) = 5;
            active_record = (u32 *)CONTEXT_WORD(0x1420);
            source_record = (u8 *)active_record[0];
            first_coordinate = (s8)source_record[246];
            second_coordinate = (s8)source_record[247];
            result_word = RetailCall_08099c1c((u32)active_record, first_coordinate, second_coordinate);
            CONTEXT_WORD(0x154c) = result_word << 12;
            active_record = (u32 *)CONTEXT_WORD(0x1420);
            RetailCall_0809836c((Object0809836C *)(active_record), 5,
                                (s32)(s8)((u8 *)active_record)[31], 0);
            active_record = (u32 *)CONTEXT_WORD(0x1420);
            RetailCall_0809a570((u32)active_record, 0, 0x8000);

            source_record = (u8 *)CONTEXT_WORD(0x141c);
            first_coordinate = (s8)source_record[31];
            active_record = (u32 *)CONTEXT_WORD(0x1420);
            second_coordinate = (s8)((u8 *)active_record)[31];
            RetailCall_080a8390(first_coordinate, second_coordinate,
                                &turn_a, &turn_b);
            direction_flag = turn_a;
            if (direction_flag != 0) {
                active_record = (u32 *)CONTEXT_WORD(0x1420);
                RetailCall_0809a570((u32)active_record, 0, 0x200);
            }
            direction_flag = turn_b;
            if (direction_flag != 0) {
                active_record = (u32 *)CONTEXT_WORD(0x1420);
                RetailCall_0809a570((u32)active_record, 0, 0x400);
            }
        }

        {
            u32 *descriptor_parent_cell = &CONTEXT_WORD(0x1420);
            u8 *height_target = (u8 *)*descriptor_parent_cell;
            u8 *descriptor_source;
            *(u16 *)(height_target + 10) =
                (u16)((s32)CONTEXT_WORD(0x1548) >> 8);
            /* Retail 3A20 independently observes the parent after STRH. */
            __asm__("" : "+r"(descriptor_parent_cell));
            descriptor_source = (u8 *)*descriptor_parent_cell;
            descriptor4.height = *(u16 *)(descriptor_source + 10);
            descriptor4.x = *(u16 *)(descriptor_source + 8);
            descriptor4.z = *(u16 *)(descriptor_source + 12);
        }
        RetailCall_080a83a4((u32)&descriptor4, 8, 1,
                            (u32)(s32)-120, (u32)(s32)-86);
        goto pending_return;
    }

    case 5: {
        u32 active_node_address, helper_address;
        u8 *node;
        u8 *descriptor_source;
        u8 *height_target;
        u32 *descriptor_parent_cell;
        u32 next_bits;
        u32 counter_bits;
        s32 next_value;
        s32 counter;
        s32 maximum;
        struct MotionCounters *motion;

        active_node_address = CONTEXT_WORD(0x1420);
        node = (u8 *)active_node_address;
        *(u32 *)(node + 48) &= ~1u;
        CONTEXT_HALF(0x153c) ^= 1u;
        motion = (struct MotionCounters *)(context + 0x1544);
        next_bits = motion->value;
        counter_bits = motion->step;
        next_bits += counter_bits;
        motion->value = next_bits;
        counter_bits -= 153u;
        motion->step = counter_bits;
        next_value = (s32)next_bits;
        counter = (s32)counter_bits;
        maximum = motion->limit;
        if (maximum >= next_value && counter <= 0)
            motion->value = (u32)maximum;

        if ((s32)CONTEXT_WORD(0x1544) < 0) {
            helper_address = CONTEXT_WORD(0x141c);
            RetailCall_0809a548(*(u32 *)(helper_address + 128), 0, 1);
            active_node_address = CONTEXT_WORD(0x1420);
            node = (u8 *)active_node_address;
            *(u32 *)(node + 48) &= ~1u;
            RetailCall_080b2f20((u32)context);
            RetailCall_0809836c((Object0809836C *)(CONTEXT_WORD(0x141c)), 0,
                                (s32)(s8)CONTEXT_BYTE(0x1541), 0);
            CONTEXT_HALF(0x157c) = 6;
        }

        descriptor_parent_cell = (u32 *)(context + 0x1420);
        height_target = (u8 *)*descriptor_parent_cell;
        *(u16 *)(height_target + 10) =
            (u16)((s32)CONTEXT_WORD(0x1548) >> 8);
        /* The original retains this same field address while independently
         * observing the parent again after the child halfword store. */
        __asm__("" : "+r"(descriptor_parent_cell));
        descriptor_source = (u8 *)*descriptor_parent_cell;
        descriptor5.height = *(u16 *)(descriptor_source + 10);
        descriptor5.x = *(u16 *)(descriptor_source + 8);
        descriptor5.z = *(u16 *)(descriptor_source + 12);
        RetailCall_080a83a4((u32)&descriptor5, 8, 1,
                            (u32)(s32)-120, (u32)(s32)-86);
        goto pending_return;
    }

    case 6: {
        u32 *active_record = (u32 *)CONTEXT_WORD(0x1420);
        u32 descriptor_result;
        descriptor6.height = *(u16 *)((u8 *)active_record + 10);
        descriptor6.x = *(u16 *)((u8 *)active_record + 8);
        descriptor6.z = *(u16 *)((u8 *)active_record + 12);
        descriptor_result = RetailCall_080a83a4((u32)&descriptor6, 8, 1,
                                    (u32)(s32)-120, (u32)(s32)-86);
        if (descriptor_result == 0)
            CONTEXT_HALF(0x157c) = 7;
        goto pending_return;
    }

    case 7: {
        u32 helper_address;
        u32 selector;
        result = RetailCall_080e2bdc(CONTEXT_WORD(0x14e4));
        if ((u8)result == 0 || captured_action != 0 ||
            CONTEXT_WORD(0x14dc) != 0)
            goto pending_return;
        helper_address = CONTEXT_WORD(0x141c);
        result = ((u32)data_0836D4B8);
        ((ClearCallback)result)(context, 396);
        CONTEXT_WORD(0) = helper_address;
        CONTEXT_BYTE(0x40) = 1;
        CONTEXT_BYTE(0x3c) = (u8)captured_action;
        result = RetailCall_0812f0d8(
            *(u32 *)CONTEXT_WORD(0), (u32)(context + 0x36));
        CONTEXT_BYTE(0x3d) = (u8)result;
        if ((u8)result == 0) {
            CONTEXT_BYTE(0x3d) = 1;
            CONTEXT_HALF(0x36) = 0;
        }
        CONTEXT_HALF(0x14c0) = 0;
        CONTEXT_BYTE(0x3e) = CONTEXT_BYTE(0x1542);
        CONTEXT_HALF(0x42) = CONTEXT_HALF(0x155c);
        selector = CONTEXT_HALF(0x36);
        if (selector == 0) selector = 17;
        else {
            /* Retail 3C5C rereads the selector on the nonzero arm. */
            __asm__("" : "+r"(context));
            selector = RetailCall_080ca7a4(CONTEXT_HALF(0x36), 3);
        }
        switch (selector) {
        case 3:
        case 17:
            CONTEXT_WORD(0x148c) = (u32)func_080AD168;
            break;
        case 9:
            CONTEXT_WORD(0x148c) = (u32)func_080B264C;
            break;
        case 7:
            CONTEXT_WORD(0x148c) = (u32)func_080B18C0;
            break;
        case 1:
        case 4:
            CONTEXT_WORD(0x148c) = (u32)func_080B0E78;
            break;
        case 2:
        case 5:
        case 6:
            CONTEXT_WORD(0x148c) = (u32)func_080AE7D8;
            break;
        case 18:
            CONTEXT_WORD(0x148c) = (u32)func_080B0510;
            break;
        case 15:
            CONTEXT_WORD(0x148c) = (u32)func_080AC05C;
            break;
        case 8:
            CONTEXT_WORD(0x148c) = (u32)func_080AF230;
            break;
        case 19:
            CONTEXT_WORD(0x148c) = (u32)func_080ACC24;
            break;
        case 13:
        case 14:
            CONTEXT_WORD(0x148c) = (u32)func_080AD66C;
            break;
        case 10:
        case 11:
            CONTEXT_WORD(0x148c) = (u32)func_080AB674;
            break;
        case 16:
            CONTEXT_WORD(0x148c) = (u32)func_080AFF70;
            break;
        case 12:
        default:
            CONTEXT_WORD(0x148c) = (u32)func_080ABBD8;
            break;
        }
        if (CONTEXT_BYTE(0x1538) == 0)
            CONTEXT_BYTE(0x1538) = 1;
        CONTEXT_HALF(0x157c) = 8;
        goto pending_return;
    }

    case 8: {
        u32 node_address;
        if (captured_action != 0)
            goto pending_return;
        result = RetailCall_08099c64(CONTEXT_WORD(0x1420));
        if (result == 0)
            goto pending_return;
        node_address = CONTEXT_WORD(0x14e4);
        if (node_address != 0) {
            if ((u8)RetailCall_080d3878(node_address) == 0)
                goto pending_return;
            node_address = CONTEXT_WORD(0x14e4);
            RetailCall_080d3864(node_address);
            CONTEXT_WORD(0x14e4) = 0;
        }
        node_address = CONTEXT_WORD(0x14e0);
        if (node_address != 0) {
            if ((u8)RetailCall_080d3878(node_address) == 0)
                goto pending_return;
            node_address = CONTEXT_WORD(0x14e0);
            RetailCall_080d3864(node_address);
            CONTEXT_WORD(0x14e0) = 0;
        }
        if (CONTEXT_WORD(0x14dc) != 0)
            goto pending_return;
        {
            u32 node_14dc = RetailCall_080d3508(0x157, 0, 1);
            CONTEXT_WORD(0x14dc) = node_14dc;
        }
        CONTEXT_HALF(0x157c) = 9;
        goto pending_return;
    }

    case 9: {
        s32 index;
        u32 node_address;
        u8 *node;
        u32 *active_record;
        s32 left;
        s32 right;
        s32 result_value;
        u16 *count_cell;
        index = 0;
        count_cell = &RECORD_LIST->count;
        goto test_state9_records;
    visit_state9_record: {
            u32 record_byte_offset = (u32)index * sizeof(u32);
            u8 *record_table_base;
            u16 texture_set_mask;
            struct PendingHandleFlagWord *flag_handle;
            __asm__("" : "+r"(record_byte_offset), "+r"(context));
            record_table_base = context + 0x14e8;
            __asm__("" : "+r"(record_table_base));
            flag_handle = (struct PendingHandleFlagWord *)
                *(u32 *)(*(u32 *)(record_table_base + record_byte_offset) + 68);
            texture_set_mask = RECORD_LIST->textures[index];
            RetailCall_08021de4(flag_handle, 256, texture_set_mask);
            ++index;
            __asm__("" : "+r"(context));
            count_cell = &RECORD_LIST->count;
        }
    test_state9_records:
        if (index < *count_cell)
            goto visit_state9_record;
        if ((CONTEXT_HALF(0x153c) & 1u) != 0)
            RetailCall_0809a548(*(u32 *)(CONTEXT_WORD(0x141c) + 128), 0, 1);
        else
            RetailCall_0809a548(*(u32 *)(CONTEXT_WORD(0x141c) + 128), 1, 0);

        active_record = (u32 *)CONTEXT_WORD(0x1420);
        node = (u8 *)active_record;
        *(u32 *)(node + 48) &= ~1u;
        CONTEXT_HALF(0x153c) ^= 1u;
        RetailCall_0809836c((Object0809836C *)(active_record), 0, (s32)(s8)node[31], 0);
        active_record = (u32 *)CONTEXT_WORD(0x1420);
        RetailCall_0809a530((u32)active_record, 1);
        active_record = (u32 *)CONTEXT_WORD(0x1420);
        RetailCall_0809a570((u32)active_record, 0, 0x100);
        node_address = CONTEXT_WORD(0x141c);
        node = (u8 *)node_address;
        RetailCall_0809836c((Object0809836C *)(node_address), 0,
                            (s32)(s8)CONTEXT_BYTE(0x1541), 0);
        left = (s16)CONTEXT_HALF(0x153e);
        active_record = (u32 *)CONTEXT_WORD(0x1420);
        node = (u8 *)active_record;
        right = (s16)*(u16 *)(node + 8);
        result_value = (s16)((u16)*(u16 *)(node + 10) + 48u);
        RetailCall_080a92e4(left, right, result_value,
                            (s16)*(u16 *)(node + 12), 0);
        CONTEXT_HALF(0x157c) = 10;
        goto pending_return;
    }

    case 10: {
        u32 node_address, helper_address;
        u32 *active_record = (u32 *)CONTEXT_WORD(0x1420);
        u8 *source;
        s32 x;
        s32 y;
        descriptor10.height = *(u16 *)((u8 *)active_record + 10);
        descriptor10.x = *(u16 *)((u8 *)active_record + 8);
        descriptor10.z = *(u16 *)((u8 *)active_record + 12);
        result = RetailCall_080a83a4((u32)&descriptor10, 8, 1,
                                    (u32)(s32)-120, (u32)(s32)-86);
        if (result != 0 || CONTEXT_WORD(0x14dc) != 0)
            goto pending_return;
        RetailCall_080d37ac();
        node_address = CONTEXT_WORD(0x141c);
        source = (u8 *)*(u32 *)node_address;
        *(u16 *)((u8 *)node_address + 8) =
            (u16)(((u32)source[246] << 5) + 16u);
        node_address = CONTEXT_WORD(0x141c);
        source = (u8 *)*(u32 *)node_address;
        *(u16 *)((u8 *)node_address + 12) =
            (u16)(((u32)source[247] << 5) + 16u);
        node_address = CONTEXT_WORD(0x141c);
        source = (u8 *)*(u32 *)node_address;
        x = (s8)source[246];
        y = (s8)source[247];
        result = RetailCall_08099c1c(node_address, x, y);
        node_address = CONTEXT_WORD(0x141c);
        *(u16 *)((u8 *)node_address + 10) =
            (u16)(result << 4);
        node_address = CONTEXT_WORD(0x141c);
        helper_address = *(u32 *)(node_address + 128);
        RetailCall_0809a548(helper_address, 0x10006, 0);
        CONTEXT_HALF(0x157c) = 11;
        goto pending_return;
    }

    case 11: {
        s32 index;
        if ((u8)RetailCall_080d37c4() == 0)
            goto pending_return;
        CONTEXT_HALF(0x157c) = 12;
        g_control_flags_03000940.bldcnt_lo = 64;
        g_control_flags_03000940.bldcnt_hi = 63;
        g_control_flags_03000940.bldalpha_lo = 0;
        g_control_flags_03000940.bldalpha_hi = 15;
        RetailCall_0809a548(*(u32 *)(CONTEXT_WORD(0x141c) + 128), 1, 0);
        index = 0;
        if (index < RECORD_LIST->count) {
            u32 callback_stack_zero;
            u32 *active_cell_value = &CONTEXT_WORD(0x1420);
            BattleRecordCallback *callback_cell_value = &data_08394034;
            register u32 *active_record_cell __asm__("r8");
            BattleRecordCallback *callback_cell;
            /* Actual original copies of two distinct retained addresses.
             * Early-clobber separates the new high values from all inputs. */
            __asm__("mov %0, %3\n\tmov %1, %4\n\tmov %2, #0"
                : "=&h"(active_record_cell), "=&r"(callback_cell),
                  "=l"(callback_stack_zero)
                : "l"(active_cell_value), "l"(callback_cell_value) : "cc");
        visit_state11_record: {
            u32 record_byte_offset = (u32)index * sizeof(u32);
            u8 *record_table_base;
            register u32 *candidate_cell __asm__("r1");
            register u32 *active_low __asm__("r3");
            u32 active_address, candidate_address;
            u8 *candidate;
            __asm__("" : "+r"(record_byte_offset), "+r"(context));
            record_table_base = context + 0x14e8;
            __asm__("" : "+r"(record_table_base));
            candidate_cell = (u32 *)(record_table_base + record_byte_offset);
            __asm__("" : "+l"(candidate_cell));
            /* Retail copies the actual retained field address from a high
             * register into R2 before the ordinary word read. */
            __asm__("mov %0, %1" : "=l"(active_low) : "h"(active_record_cell));
            active_address = *active_low;
            candidate_address = *candidate_cell;
            candidate = (u8 *)candidate_address;
            if (active_address != candidate_address) {
                u32 callback_argument = *(u32 *)(candidate + 84);
                /* Keep the real target as a memory function designator:
                 * agbcc loads it after storing the outgoing stack arguments. */
                (*callback_cell)(callback_argument, 1, 0, 0,
                         callback_stack_zero, callback_stack_zero);
            }
            ++index;
            /* Original freshly addresses the count after this call phase. */
            __asm__("" : "+r"(context));
            }
            if (index < RECORD_LIST->count)
                goto visit_state11_record;
        }
        CONTEXT_BYTE(0x1540) = 0;
        RetailCall_08141520(0x124);
        goto pending_return;
    }

    case 12: {
        s32 index;
        index = CONTEXT_BYTE(0x1540) + 1u;
        CONTEXT_BYTE(0x1540) = (u8)index;
        if ((u8)index <= 15u)
            g_control_flags_03000940.bldalpha_lo = (u8)index;
        else
            g_control_flags_03000940.bldalpha_hi = (u8)(30u - index);
        if (CONTEXT_BYTE(0x1540) <= 29u)
            goto pending_return;
        g_control_flags_03000940.bldcnt_lo = 0;
        g_control_flags_03000940.bldcnt_hi = 0;
        g_control_flags_03000940.bldalpha_lo = 15;
        g_control_flags_03000940.bldalpha_hi = 0;
        index = 0;
        if (index < RECORD_LIST->count) {
            u32 callback_stack_zero;
            u32 *active_cell_value = &CONTEXT_WORD(0x1420);
            BattleRecordCallback *callback_cell_value = &data_08394034;
            register u32 *active_record_cell __asm__("r8");
            BattleRecordCallback *callback_cell;
            /* Actual original copies of two distinct retained addresses.
             * Early-clobber separates the new high values from all inputs. */
            __asm__("mov %0, %3\n\tmov %1, %4\n\tmov %2, #0"
                : "=&h"(active_record_cell), "=&r"(callback_cell),
                  "=l"(callback_stack_zero)
                : "l"(active_cell_value), "l"(callback_cell_value) : "cc");
        visit_state12_record: {
            u32 record_byte_offset = (u32)index * sizeof(u32);
            u8 *record_table_base;
            register u32 *candidate_cell __asm__("r1");
            register u32 *active_low __asm__("r3");
            u32 active_address, candidate_address;
            u8 *candidate;
            __asm__("" : "+r"(record_byte_offset), "+r"(context));
            record_table_base = context + 0x14e8;
            __asm__("" : "+r"(record_table_base));
            candidate_cell = (u32 *)(record_table_base + record_byte_offset);
            __asm__("" : "+l"(candidate_cell));
            /* Retail copies the actual retained field address from a high
             * register into R2 before the ordinary word read. */
            __asm__("mov %0, %1" : "=l"(active_low) : "h"(active_record_cell));
            active_address = *active_low;
            candidate_address = *candidate_cell;
            candidate = (u8 *)candidate_address;
            if (active_address != candidate_address) {
                u32 callback_argument = *(u32 *)(candidate + 84);
                /* Keep the real target as a memory function designator:
                 * agbcc loads it after storing the outgoing stack arguments. */
                (*callback_cell)(callback_argument, 0, 0, 0,
                         callback_stack_zero, callback_stack_zero);
            }
            ++index;
            /* Original freshly addresses the count after this call phase. */
            __asm__("" : "+r"(context));
            }
            if (index < RECORD_LIST->count)
                goto visit_state12_record;
        }
        CONTEXT_HALF(0x157c) = 13;
        goto pending_return;
    }

    case 13: {
        if ((u8)RetailCall_080bd130(1) != 0)
            goto pending_return;
        return 0;
    }

    default:
        goto pending_return;
    }

pending_return:
    return 1;
}
