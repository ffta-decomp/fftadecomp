#include "items/interfaces/08046a4c_bindings.h"

/* The eight-byte ASM entry preserves a demonstrated legacy stack input
 * before any C frame can overwrite it. This is an explicitly mixed module;
 * the captured value is compatibility metadata, not a public game argument. */

asm(".syntax unified\n"
    ".cpu arm7tdmi\n"
    ".thumb\n"
    ".balign 4\n"
    ".global AdvanceProgressionController\n"
    ".type AdvanceProgressionController, %function\n"
    ".thumb_func\n"
    "AdvanceProgressionController:\n"
    "mov r1, sp\n"
    "subs r1, #92\n"
    "ldr r1, [r1]\n"
    "b AdvanceProgressionControllerBody\n"
    ".size AdvanceProgressionController, .-AdvanceProgressionController\n"
    ".syntax divided\n");

/* Integer address constants preserve the legacy O1 constant-address lowering.
 * Each original pointer cast and volatile view remains at its use site. */
#define PROGRESSION_ADDRESS_03002810 0x03002810
#define PROGRESSION_ADDRESS_030009E0 0x030009e0
#define PROGRESSION_ADDRESS_0201F4F0 0x0201f4f0
#define PROGRESSION_ADDRESS_0201F4F1 0x0201f4f1
#define PROGRESSION_ADDRESS_0201F502 0x0201f502
#define PROGRESSION_ADDRESS_0201F4F2 0x0201f4f2
#define PROGRESSION_ADDRESS_0201F4F3 0x0201f4f3
#define PROGRESSION_ADDRESS_0201F4F4 0x0201f4f4
#define PROGRESSION_ADDRESS_0201F4F5 0x0201f4f5
#define PROGRESSION_ADDRESS_0201F4F6 0x0201f4f6
#define PROGRESSION_ADDRESS_0201F4F7 0x0201f4f7
#define PROGRESSION_ADDRESS_0201F4F8 0x0201f4f8
#define PROGRESSION_ADDRESS_0201F4F9 0x0201f4f9
#define PROGRESSION_ADDRESS_0201F4FA 0x0201f4fa
#define PROGRESSION_ADDRESS_0201F4FC 0x0201f4fc
#define PROGRESSION_ADDRESS_0201F4FE 0x0201f4fe
#define PROGRESSION_ADDRESS_0201F500 0x0201f500
#define PROGRESSION_ADDRESS_0201F504 0x0201f504
#define PROGRESSION_ADDRESS_0201F508 0x0201f508
#define PROGRESSION_ADDRESS_0201F510 0x0201f510
#define PROGRESSION_ADDRESS_0201F514 0x0201f514
#define PROGRESSION_ADDRESS_0201F530 0x0201f530
#define PROGRESSION_ADDRESS_0201F50C 0x0201f50c
#define PROGRESSION_ADDRESS_0201F518 0x0201f518
#define PROGRESSION_ADDRESS_02002CBA 0x02002cba
#define PROGRESSION_ADDRESS_020020D0 0x020020d0
#define PROGRESSION_ADDRESS_02003C24 0x02003c24
#define PROGRESSION_ADDRESS_08564671_U 0x08564671U
#define PROGRESSION_ADDRESS_03000002 0x03000002
#define PROGRESSION_ADDRESS_02000096_U 0x02000096U
#define PROGRESSION_ADDRESS_02000080_U 0x02000080U
#define PROGRESSION_ADDRESS_0855AE4C_U 0x0855ae4cU
#define PROGRESSION_ADDRESS_08391B61_U 0x08391b61U
#define PROGRESSION_ADDRESS_08391B62_U 0x08391b62U
#define PROGRESSION_ADDRESS_020020D4 0x020020d4
#define PROGRESSION_ADDRESS_02003C2B 0x02003c2b
#define PROGRESSION_ADDRESS_08564670_U 0x08564670U
#define PROGRESSION_ADDRESS_02001F64 0x02001f64
#define PROGRESSION_ADDRESS_08520080_U 0x08520080U
#define PROGRESSION_ADDRESS_0851D19D_U 0x0851d19dU
#define PROGRESSION_ADDRESS_02002FC4 0x02002fc4
#define PROGRESSION_ADDRESS_03000990 0x03000990
#define PROGRESSION_ADDRESS_030008B0 0x030008b0
#define PROGRESSION_ADDRESS_020021B4 0x020021b4
#define PROGRESSION_ADDRESS_020021B5 0x020021b5
#define PROGRESSION_ADDRESS_08527E62_U 0x08527e62U
#define PROGRESSION_ADDRESS_08527E62 0x08527e62
#define PROGRESSION_ADDRESS_02003DB0 0x02003db0
#define PROGRESSION_ADDRESS_083917FA 0x083917fa
#define PROGRESSION_ADDRESS_085669DC 0x085669dc
#define PROGRESSION_ADDRESS_085567F0_U 0x085567f0U
#define PROGRESSION_ADDRESS_02003CB0 0x02003cb0
#define PROGRESSION_ADDRESS_083917FD 0x083917fd
#define PROGRESSION_ADDRESS_02002CC1_U 0x02002cc1U
#define PROGRESSION_ADDRESS_083919EE 0x083919ee

#define PROGRESSION_ACCUMULATED_VALUE_CAP 99999999U

#define CURRENT_CONTEXT (*(u8 * volatile *)PROGRESSION_ADDRESS_03002810)
#define DISPLAY ((volatile u8 *)PROGRESSION_ADDRESS_030009E0)
#define NEXT_STATE (*(volatile u8 *)PROGRESSION_ADDRESS_0201F4F0)
#define RETURN_STATE (*(volatile u8 *)PROGRESSION_ADDRESS_0201F4F1)
#define WAIT_COUNTER (*(volatile u16 *)PROGRESSION_ADDRESS_0201F502)
#define SERVICE_ENABLED (*(volatile u8 *)PROGRESSION_ADDRESS_0201F4F2)
#define SELECTION_MODE (*(volatile u8 *)PROGRESSION_ADDRESS_0201F4F3)
#define DISPLAY_READY (*(volatile u8 *)PROGRESSION_ADDRESS_0201F4F4)
#define ENTRY_NODE_MODE (*(volatile u8 *)PROGRESSION_ADDRESS_0201F4F5)
#define PREVIOUS_PANEL (*(volatile u8 *)PROGRESSION_ADDRESS_0201F4F6)
#define AUXILIARY_FLAG (*(volatile u8 *)PROGRESSION_ADDRESS_0201F4F7)
#define INDICATOR_PHASE (*(volatile u8 *)PROGRESSION_ADDRESS_0201F4F8)
#define RECORD_PROPERTY (*(volatile u8 *)PROGRESSION_ADDRESS_0201F4F9)
#define RECORD_ID (*(volatile u16 *)PROGRESSION_ADDRESS_0201F4FA)
#define CHOSEN_INDEX (*(volatile u16 *)PROGRESSION_ADDRESS_0201F4FC)
#define CANDIDATE_COUNT (*(volatile u16 *)PROGRESSION_ADDRESS_0201F4FE)
#define SELECTION_FLAGS (*(volatile u16 *)PROGRESSION_ADDRESS_0201F500)
#define PROGRESSION_FLAGS (*(volatile u16 *)PROGRESSION_ADDRESS_0201F504)
#define CURRENT_DEFINITION (*(const u8 * volatile *)PROGRESSION_ADDRESS_0201F508)
#define REWARD_AMOUNT (*(volatile u32 *)PROGRESSION_ADDRESS_0201F510)
#define REWARD_COUNT (*(volatile u16 *)PROGRESSION_ADDRESS_0201F514)
#define PROGRESSION_THRESHOLDS (*(const u8 * volatile *)PROGRESSION_ADDRESS_0201F530)
#define CURRENT_RECORD (*(const u8 * volatile *)PROGRESSION_ADDRESS_0201F50C)
#define CANDIDATE_LIST ((u8 *)PROGRESSION_ADDRESS_0201F518)

static inline u8 *node_from(u8 *context)
{
    return *(u8 **)(context + 4);
}

static inline u16 packed_record_id(const u8 *record)
{
    return record[0] | ((record[1] & 3U) << 8);
}

static inline void set_state(u32 stride, u8 value)
{
    *(u8 *)((u32)CURRENT_CONTEXT + stride + 0x987U) = value;
}

/* Ordered, short-circuit property tests shared by the message-producing
 * branches. The roster pointer is a snapshot even if a helper changes it. */
static inline u32 unit_message_base(const u8 *unit, u32 suffix)
{
    u32 base;
    if ((u8)IP03_TestUnitCondition(unit, 2))
        base = 0;
    else if ((u8)IP03_TestUnitCondition(unit, 94))
        base = 80;
    else if ((u8)IP03_TestUnitCondition(unit, 10))
        base = 48;
    else if ((u8)IP03_TestUnitCondition(unit, 9))
        base = 56;
    else if ((u8)IP03_TestUnitCondition(unit, 4))
        base = 64;
    else if ((u8)IP03_TestUnitCondition(unit, 12))
        base = 72;
    else if (suffix == 0)
        base = (unit[6] & 31U) << 3;
    else
        base = unit[6] << 3;
    return (u8)(base + suffix);
}

/* One ordinary public entry owns every shared-frame state and exit. */
/* raw_legacy_preferred is compatibility metadata captured from entrySP-92,
 * not a new game-level argument. Only selector5 consumes it. */
void AdvanceProgressionControllerBody(u32 slot, u32 raw_legacy_preferred)
{
    u32 stride = 204U * slot;
    u8 *context = CURRENT_CONTEXT;
    u8 *node;
    u8 *row;
    u8 *counter;
    const u8 *record;
    u8 state;
    u8 phase;
    u8 mode;
    u8 reward_category;
    u16 fill;
    u16 outcome[4];
    const u8 *unit;
    const u8 *definition;
    u32 message;
    u32 roster_index;
    u32 equipment_index;
    u32 ability_entry;
    u32 ability_index;
    u32 ability_count;
    u32 learned_count;
    u32 any_learned;
    u32 unit_job;
    u32 progress;
    u32 retained_flag;
    u32 threshold;
    const u8 *ability_group;
    const u8 *unit_name;
    const u8 *ability_name;
    u8 *record_pool;
    u32 use_direct_record;
    u32 application_value;
    u32 index;
    u32 value;
    s32 preferred = -1;
    s32 last = -1;
    s32 count;

    /* A deferred selector overrides this slot exactly once, before dispatch. */
    state = context[132];
    if (state != 0) {
        *(u8 *)((u32)context + stride + 0x987U) = state;
        CURRENT_CONTEXT[132] = 0;
    }
    state = *(u8 *)((u32)CURRENT_CONTEXT + stride + 0x987U);

    if (state == 13) {
        context = CURRENT_CONTEXT;
        value = context[0x7b4];
        if (value > 70) {
            node = node_from(context);
            record = (const u8 *)((u32)*(u8 **)context + 548U +
                                  6U * node[102] - 6U);
            if ((record[4] | ((record[5] & 1U) << 8)) == 0)
                IP03_AdvanceEmptyRecord((void *)record);
            CURRENT_CONTEXT[0x7e9] &= 0xf0;
            /* MOVS r4,#1 at46EDA replaces the earlier548 pool base;
             * shared491F6 stores that preserved byte, returning to init. */
            set_state(stride, 1);
            goto shared_exit;
        }
        if (value > 60) {
            u16 *remaining = (u16 *)(context + 0x7e2);
            const u8 *table = *(const u8 **)(context + 0x67c);
            if ((s32)*remaining > (s32)(8U * table[20U * context[0x7bb]]))
                --*remaining;
        }
        context = CURRENT_CONTEXT;
        if (context[0x7b4] == 60) {
            fill = 0;
            IT02_CpuSet(&fill, context + 1976U +
                        52U * node_from(context)[102], 0x0100001a);
        } else {
            if (context[0x7b4] & 1) {
                row = context + 52U * node_from(context)[102] + 0x7e9;
                *row = (*row & 0xf0U) | ((*row + 1U) & 7U);
            }
            context = CURRENT_CONTEXT;
            if ((context[0x7b4] & 3) == 0) {
                row = context + 52U * node_from(context)[102] + 0x7b9;
                *row = (*row & (u8)~0x18U) |
                       ((((*row >> 3) & 3U) ^ 2U) << 3);
            }
        }
        ++CURRENT_CONTEXT[0x7b4];
        goto shared_exit;
    }
    if (state == 0) {
        DISPLAY_READY = 0;
        ENTRY_NODE_MODE = node_from(CURRENT_CONTEXT)[169];
        value = *(volatile u8 *)PROGRESSION_ADDRESS_02002CBA;
        if (value == 0 || ENTRY_NODE_MODE <= 2)
            goto initialize_selection;
        IP03_StopSound(158);
        CURRENT_CONTEXT[0x7b4] = 0;
        node_from(CURRENT_CONTEXT)[102] = *(volatile u8 *)PROGRESSION_ADDRESS_02002CBA;
        context = CURRENT_CONTEXT;
        row = context + 52U * node_from(context)[102] + 0x7b9;
        *row |= 4;
        context = CURRENT_CONTEXT;
        row = context + 52U * node_from(context)[102] + 0x7b9;
        *row &= (u8)~0x18U;
        set_state(stride, 13);
        goto shared_exit;
    }
    if (state == 1)
        goto initialize_selection;
    if (state == 2) {
        SELECTION_MODE = 0;
        if (DISPLAY_READY == 0) {
            DISPLAY_READY = 1;
            IT01_PlaySound(101);
            IP03_PrepareSelectionDisplay();
            PREVIOUS_PANEL = 4;
            DISPLAY[309] = 2;
            IT01_ChangePanel(4, 11);
            NEXT_STATE = 6;
            set_state(stride, 87);
        } else
            set_state(stride, 7);
        goto shared_exit;
    }
    if (state == 3) {
        preferred = -1;
        last = -1;
        SELECTION_MODE = 1;
        record = IP03_ResolveRecord(*(u16 *)(node_from(CURRENT_CONTEXT) + 32));
        CURRENT_RECORD = record;
        *(const u8 **)PROGRESSION_ADDRESS_020020D0 = record;
        RECORD_ID = packed_record_id(record);
        count = IP03_BuildCandidateList(CANDIDATE_LIST, &preferred, &last);
        RECORD_PROPERTY = IP03_ReadRecordProperty(CURRENT_RECORD);
        CANDIDATE_COUNT = count;
        if (count == 1)
            CHOSEN_INDEX = CANDIDATE_LIST[0];
        else if (last != -1)
            CHOSEN_INDEX = last;
        else if (preferred >= 0)
            CHOSEN_INDEX = preferred;
        else {
            index = IT03_SignedRemainder((s16)IP03_RandomWord(), count);
            CHOSEN_INDEX = *(u8 *)((u32)CANDIDATE_LIST + index);
        }
        SELECTION_FLAGS = *(volatile u32 *)PROGRESSION_ADDRESS_02003C24 & 1;
        set_state(stride, 8);
        goto shared_exit;
    }
    if (state == 5) {
        last = -1;
        preferred = (s32)raw_legacy_preferred;
        SELECTION_MODE = 1;
        record = IP03_ResolveRecord(*(u16 *)(node_from(CURRENT_CONTEXT) + 32));
        CURRENT_RECORD = record;
        *(const u8 **)PROGRESSION_ADDRESS_020020D0 = record;
        RECORD_ID = packed_record_id(record);
        RECORD_PROPERTY = IP03_ReadRecordProperty(record);
        count = IP03_BuildCandidateList(CANDIDATE_LIST, &preferred, &last);
        CANDIDATE_COUNT = count;
        if (count == 1)
            CHOSEN_INDEX = CANDIDATE_LIST[0];
        else if (last != -1)
            CHOSEN_INDEX = last;
        else if (preferred >= 0)
            CHOSEN_INDEX = preferred;
        else {
            index = IT03_SignedRemainder((s16)IP03_RandomWord(), count);
            CHOSEN_INDEX = *(u8 *)((u32)CANDIDATE_LIST + index);
        }
        context = CURRENT_CONTEXT;
        mode = node_from(context)[169];
        if ((u8)(mode - 4) <= 1) {
            SELECTION_FLAGS = 1;
            set_state(stride, 8);
        } else if (mode == 6) {
            index = node_from(context)[168];
            SELECTION_FLAGS =
                (*(const u8 *)(PROGRESSION_ADDRESS_08564671_U + 27U * index) & 2) ? 0 : 1;
            set_state(stride, 8);
        } else if (mode == 7) {
            SELECTION_FLAGS = 0;
            set_state(stride, 8);
        }
        goto shared_exit;
    }
    if (state == 4) {
        last = -1;
        SELECTION_MODE = 2;
        count = IP03_BuildAlternateList(CANDIDATE_LIST, &last);
        CANDIDATE_COUNT = count;
        if (count == 1)
            CHOSEN_INDEX = CANDIDATE_LIST[0];
        else if (last != -1)
            CHOSEN_INDEX = last;
        else {
            index = IT03_SignedRemainder((s16)IP03_RandomWord(), count);
            CHOSEN_INDEX = *(u8 *)((u32)CANDIDATE_LIST + index);
        }
        SELECTION_FLAGS = *(volatile u32 *)PROGRESSION_ADDRESS_02003C24 & 1;
        set_state(stride, 10);
        goto shared_exit;
    }
    if (state == 6) {
        if ((*(volatile u16 *)PROGRESSION_ADDRESS_03000002 & 1) != 0) {
            IT01_PlaySound(105);
            PREVIOUS_PANEL = 4;
            DISPLAY[309] = 2;
            IT01_ChangePanel(4, 12);
            NEXT_STATE = 7;
            set_state(stride, 87);
        }
        goto shared_exit;
    }
    if (state == 7) {
        IT01_SetSlotMode(1, 16);
        set_state(stride, 9);
        goto shared_exit;
    }
    if (state == 8) {
        if (SELECTION_FLAGS != 0) {
            IT02_SelectionSound(2);
            NEXT_STATE = 20;
        } else {
            IT02_SelectionSound(3);
            NEXT_STATE = 17;
        }
        set_state(stride, 87);
        goto shared_exit;
    }
    if (state == 9) {
        context = CURRENT_CONTEXT;
        if (context[0xa52] != 255)
            goto shared_exit;
        node = node_from(context);
        *(u16 *)(node + 34) = *(u16 *)(context + 0xa60);
        record = *(const u8 **)(node + 36U +
                              4U * *(u16 *)(node + 34));
        CURRENT_RECORD = record;
        *(u16 *)(node + 32) = packed_record_id(record);
        *(const u8 **)PROGRESSION_ADDRESS_020020D0 = record;
        RECORD_ID = packed_record_id(record);
        RECORD_PROPERTY = IP03_ReadRecordProperty(record);
        count = 0;
        for (index = 0; index < 24; ++index) {
            /* The property helper can change the live selected ID. */
            if (*(u16 *)(PROGRESSION_ADDRESS_02000096_U + 264U * index) == RECORD_ID)
                CANDIDATE_LIST[count++] = index;
        }
        CANDIDATE_COUNT = count;
        CHOSEN_INDEX = CANDIDATE_LIST[0];
        record = CURRENT_RECORD;
        SELECTION_FLAGS = record[6] | (record[7] << 8);
        set_state(stride, 8);
        goto shared_exit;
    }
    if (state == 58) {
        value = IT01_CommitPending();
        IT01_ClearText();
        NEXT_STATE = value == 0 ? 64 : 48;
        set_state(stride, 83);
        goto shared_exit;
    }

    if (state == 11 || state == 12 || state == 17 || state == 20) {
        unit = (const u8 *)(PROGRESSION_ADDRESS_02000080_U + 264U * CHOSEN_INDEX);
        if (state == 12)
            IP03_ClearBuffer(outcome, 0, 8);
        node_from(CURRENT_CONTEXT)[0] &= (u8)~0x20U;
        node_from(CURRENT_CONTEXT)[0] &= (u8)~0x40U;
        DISPLAY[230] = (DISPLAY[230] & (u8)~7U) | 6;
        DISPLAY[154] = (DISPLAY[154] & (u8)~7U) | 6;
        IT03_EmitInterfaceEvent(66);
        if (state == 20) {
            definition = (const u8 *)(PROGRESSION_ADDRESS_0855AE4C_U +
                                      70U * packed_record_id(CURRENT_RECORD));
            CURRENT_DEFINITION = definition;
            REWARD_AMOUNT = 2U * definition[51] *
                (100U + *(const u8 *)(PROGRESSION_ADDRESS_08391B61_U +
                                      4U * (SELECTION_FLAGS - 1U)));
            mode = node_from(CURRENT_CONTEXT)[169];
            if ((u8)(mode - 6) <= 1)
                REWARD_COUNT = 0;
            else {
                value = definition[52];
                REWARD_COUNT = value + IP03_SignedDivide(
                    value * *(const u8 *)(PROGRESSION_ADDRESS_08391B62_U +
                                          4U * (SELECTION_FLAGS - 1U)), 100);
            }
        } else if (state == 12) {
            outcome[0] = IP03_ReadStagePrimary();
            outcome[2] = IP03_ReadStageSecondary();
            REWARD_AMOUNT = (u16)IP03_ReadStageAmount();
            REWARD_COUNT = IP03_ReadStageCount();
        }
        if (state == 20 || state == 12) {
            if (RECORD_PROPERTY == 1)
                REWARD_COUNT += 2;
            else if (RECORD_PROPERTY == 2)
                REWARD_COUNT *= 2;
        }
        *(const u8 **)PROGRESSION_ADDRESS_020020D4 =
            (const u8 *)(PROGRESSION_ADDRESS_02000080_U + 264U * CHOSEN_INDEX);
        SERVICE_ENABLED = 1;
        if (state == 20) {
            message = unit_message_base(unit, 0);
            value = IP03_AdjustSelectionAmounts(
                (u32 *)PROGRESSION_ADDRESS_0201F510, (u16 *)PROGRESSION_ADDRESS_0201F514);
            if (value != 0 ||
                *(const u8 *)(PROGRESSION_ADDRESS_08391B61_U +
                              4U * (SELECTION_FLAGS - 1U)) == 0)
                message = (u8)(message +
                    (s16)IP03_RandomWord() % 2 + 1);
        } else if (state == 12) {
            IP03_AdjustSelectionAmounts((u32 *)PROGRESSION_ADDRESS_0201F510, (u16 *)PROGRESSION_ADDRESS_0201F514);
            message = unit_message_base(unit, 3);
        } else if (state == 11)
            message = unit_message_base(unit, 7);
        else {
            message = unit_message_base(unit, 4);
            message = (u8)(message +
                IT03_SignedRemainder((s16)IP03_RandomWord(), 3));
        }
        IT03_SetInterfaceParameter(11, message, CHOSEN_INDEX);
        if (state == 11 || state == 17)
            set_state(stride, 18);
        else {
            IP03_RefreshSelectionRecord();
            IP03_ApplyRecordOutcome(CURRENT_RECORD, REWARD_AMOUNT,
                REWARD_COUNT, state == 12 ? (const void *)outcome :
                                           (const void *)(CURRENT_DEFINITION + 34));
            set_state(stride, 21);
        }
        goto shared_exit;
    }
    if (state == 85) {
        node_from(CURRENT_CONTEXT)[169] = 0;
        node_from(CURRENT_CONTEXT)[174] = 0;
        count = IP03_FindRecordPosition(
            *(u16 *)(node_from(CURRENT_CONTEXT) + 32));
        if (count == -1) {
            for (index = 0; index < 16; ++index)
                *(u32 *)(node_from(CURRENT_CONTEXT) + 36U + 4U * index) = 0;
            IT01_ClearText();
            node_from(CURRENT_CONTEXT)[169] = ENTRY_NODE_MODE;
            context = CURRENT_CONTEXT;
            *(u16 *)(node_from(context) + 32) = 0;
            RETURN_STATE = 255;
            node_from(context)[169] = 0;
            node_from(CURRENT_CONTEXT)[173] = 0;
            context = CURRENT_CONTEXT;
            *(u16 *)(node_from(context) + 166) = 0;
            NEXT_STATE = node_from(context)[140] != 0 ? 76 : 255;
        } else {
            if (count == 0)
                node_from(CURRENT_CONTEXT)[172] = 1;
            IT01_ClearText();
            context = CURRENT_CONTEXT;
            *(u16 *)(node_from(context) + 32) = 0;
            RETURN_STATE = 1;
            NEXT_STATE = node_from(context)[140] != 0 ? 76 : 1;
        }
        set_state(stride, 83);
        goto shared_exit;
    }
    if (state == 255) {
        node_from(CURRENT_CONTEXT)[169] = 0;
        node_from(CURRENT_CONTEXT)[173] = 0;
        context = CURRENT_CONTEXT;
        *(u16 *)(node_from(context) + 32) = 0;
        *(u16 *)(node_from(context) + 166) = 0;
        *(volatile u8 *)PROGRESSION_ADDRESS_02003C2B = 0;
        SceneHelper_080C9574(69, 0);
        IT02_SelectionSound(12);
        if (SELECTION_MODE == 0)
            node_from(CURRENT_CONTEXT)[172] = 0;
        IT03_RefreshCurrency();
        IP03_ResetInterface();
        node_from(CURRENT_CONTEXT)[0] |= 0x20;
        node_from(CURRENT_CONTEXT)[0] |= 0x40;
        DISPLAY[230] = (DISPLAY[230] & (u8)~7U) | 5;
        DISPLAY[154] = (DISPLAY[154] & (u8)~7U) | 5;
        CURRENT_CONTEXT[1208U + slot] = 0;
        goto shared_exit;
    }
    if (state == 86) {
        record = (const u8 *)(PROGRESSION_ADDRESS_08564670_U +
                              27U * node_from(CURRENT_CONTEXT)[168]);
        if (SELECTION_FLAGS != 0) {
            value = *(volatile u32 *)PROGRESSION_ADDRESS_02001F64;
            value += REWARD_AMOUNT;
            REWARD_AMOUNT = value;
            *(volatile u32 *)PROGRESSION_ADDRESS_02001F64 =
                value > PROGRESSION_ACCUMULATED_VALUE_CAP ? PROGRESSION_ACCUMULATED_VALUE_CAP : value;
        }
        value = IP03_TestMissionProgressRoute(
            *(u16 *)(node_from(CURRENT_CONTEXT) + 32));
        if (value != 0) {
            value = *(u16 *)(node_from(CURRENT_CONTEXT) + 32);
            if (value != 0) {
                definition = (const u8 *)(PROGRESSION_ADDRESS_0855AE4C_U + 70U * value);
                index = (definition[2] >> 6) |
                        ((definition[3] & 15U) << 2);
                if (SELECTION_FLAGS != 0)
                    IP03_ApplyMissionProgress(index);
                else
                    IP03_ApplyMissionFailure(index);
            }
        }
        mode = node_from(CURRENT_CONTEXT)[169];
        if (mode == 4 || mode == 5 || mode == 6 || mode == 7) {
            index = mode == 4 || mode == 6 ? 18 : 22;
            value = record[index] | (record[index + 1] << 8);
            if (value != 0)
                SceneHelper_080C9574(value, (u16)(s8)record[index + 3]);
            if (mode == 7) {
                application_value = 0;
                use_direct_record = (record[13] & 192U) == 64U;
            } else {
                application_value = SELECTION_FLAGS;
                if (application_value == 0)
                    use_direct_record = (record[13] & 12U) == 4U;
                else if (mode == 6)
                    use_direct_record = (record[13] & 48U) == 16U;
                else
                    use_direct_record = (record[13] & 3U) == 1U;
            }
            context = CURRENT_CONTEXT;
            record_pool = *(u8 **)context + 548;
            if (use_direct_record)
                IP03_ApplyLiveRecord(CURRENT_RECORD, application_value != 0);
            else {
                row = *(u8 **)context + 542U +
                      6U * node_from(context)[170];
                if (mode == 6)
                    application_value = application_value != 0;
                else if (mode != 7 && application_value != 0)
                    application_value = SELECTION_FLAGS;
                IP03_ApplyAuxiliaryRecord(row, application_value);
            }
            index = node_from(CURRENT_CONTEXT)[102];
            if (index != 0) {
                IP03_AdvanceEmptyRecord(record_pool + 6U * index - 6U);
                fill = 0;
                context = CURRENT_CONTEXT;
                index = node_from(context)[102];
                IT02_CpuSet(&fill, context + 1976U + 52U * index,
                             0x0100001a);
                node_from(CURRENT_CONTEXT)[102] = 0;
            }
            if (mode == 6)
                value = IP03_AdvanceRecordGroup(0, 6);
            else if (mode == 7)
                value = IP03_AdvanceRecordGroup(0, 7);
            else
                value = IP03_AdvanceRecordGroup(1,
                              node_from(CURRENT_CONTEXT)[169]);
            node_from(CURRENT_CONTEXT)[172] = value;
            IP03_ActivateProgressionRules(0);
        } else if (node_from(CURRENT_CONTEXT)[172] != 0 &&
                   CURRENT_RECORD != 0) {
            IP03_ApplyLiveRecord(CURRENT_RECORD, SELECTION_FLAGS);
            IP03_ActivateProgressionRules(0);
        } else if (SELECTION_MODE != 2) {
            record_pool = *(u8 **)CURRENT_CONTEXT + 548;
            IP03_ApplyLiveRecord(CURRENT_RECORD, SELECTION_FLAGS);
            index = node_from(CURRENT_CONTEXT)[102];
            if (index != 0)
                IP03_AdvanceEmptyRecord(record_pool + 6U * index - 6U);
            value = IP03_AdvanceRecordGroup(1, 3);
            node_from(CURRENT_CONTEXT)[172] = value;
            IP03_ActivateProgressionRules(0);
        }
        node_from(CURRENT_CONTEXT)[142] &= (u8)~0x20U;
        if (SELECTION_FLAGS != 0) {
            value = *(u16 *)(node_from(CURRENT_CONTEXT) + 32);
            if (value != 0) {
                definition = (const u8 *)(PROGRESSION_ADDRESS_0855AE4C_U + 70U * value);
                value = definition[18] | (definition[19] << 8);
                if (value == 1664) {
                    value = IP03_ReadProgressionField(128);
                    node_from(CURRENT_CONTEXT)[140] = value;
                    node = node_from(CURRENT_CONTEXT);
                    if (node[140] == 1)
                        node[26] = 28;
                    else if (node[140] == 30)
                        node[26] = 9;
                }
            }
        }
        set_state(stride, 85);
        goto shared_exit;
    }
    if (state == 29) {
        if (!(*(volatile u16 *)PROGRESSION_ADDRESS_03000002 & 1))
            goto shared_exit;
        fill = 0;
        IT02_CpuSet(&fill, CURRENT_CONTEXT + 0x4c4, 0x0100000c);
        CURRENT_CONTEXT[0x68c] = 0;
        CURRENT_CONTEXT[0x68d] = 0;
        for (index = 0; index < 8; ++index) {
            CURRENT_CONTEXT[0x694U + 36U * index] = 255;
            CURRENT_CONTEXT[0x695U + 36U * index] = 0;
        }
        for (roster_index = 0; roster_index < CANDIDATE_COUNT; ++roster_index) {
            learned_count = 0;
            any_learned = 0;
            unit = (const u8 *)(PROGRESSION_ADDRESS_02000080_U +
                                264U * CANDIDATE_LIST[roster_index]);
            unit_job = unit[7];
            for (equipment_index = 0; equipment_index < 5; ++equipment_index) {
                value = *(const u16 *)(unit + 42U + 2U * equipment_index);
                if (value == 0)
                    continue;
                ability_group = (const u8 *)(PROGRESSION_ADDRESS_08520080_U + 20U *
                    *(const u8 *)(PROGRESSION_ADDRESS_0851D19D_U + 32U * value));
                ability_count = ability_group[0];
                for (ability_entry = 0; ability_entry < ability_count;
                     ++ability_entry) {
                    if (ability_group[2U + 2U * ability_entry] != unit_job)
                        continue;
                    ability_index = ability_group[3U + 2U * ability_entry];
                    counter = (u8 *)unit + 64U + ability_index;
                    progress = *counter;
                    threshold = IP03_ResolveUnitAbilityRow(unit[6],
                                                         ability_index)[7];
                    if (progress == threshold + 128U)
                        continue;
                    retained_flag = progress & 128U;
                    progress &= 127U;
                    if (progress >= threshold)
                        continue;
                    progress = (u8)(progress + (u8)REWARD_COUNT);
                    if (progress >= threshold) {
                        any_learned = 1;
                        progress = threshold | 128U;
                        context = CURRENT_CONTEXT;
                        context[0x696U + 36U * roster_index + learned_count] =
                            ability_index;
                        learned_count = (u8)(learned_count + 1);
                    }
                    *counter = progress | retained_flag;
                    IP03_RefreshUnitAbility((void *)unit, ability_index);
                }
            }
            CURRENT_CONTEXT[0x4c4U + roster_index] = any_learned;
            if (learned_count != 0) {
                CURRENT_CONTEXT[0x694U + 36U * roster_index] =
                    CANDIDATE_LIST[roster_index];
                CURRENT_CONTEXT[0x695U + 36U * roster_index] = learned_count;
            }
        }
        CURRENT_CONTEXT[133] = 0;
        set_state(stride, 30);
        goto shared_exit;
    }
    if (state == 48) {
        IT03_EmitInterfaceEvent(253);
        value = IP03_CountUnitSlots();
        context = CURRENT_CONTEXT;
        node = node_from(context);
        *(u32 *)(node + 104) = value;
        if (value == 0) {
            set_state(stride, 40);
            goto shared_exit;
        }
        if (SELECTION_FLAGS == 0) {
            set_state(stride, 86);
            goto shared_exit;
        }
        value = IP03_SelectMissionReward(*(u16 *)(node + 32),
                                             (u8 *)PROGRESSION_ADDRESS_02002FC4);
        if ((u8)value == 0) {
            set_state(stride, 40);
            goto shared_exit;
        }
        IP03_StopSound(16);
        IP03_InitializeResultText(*(void **)(CURRENT_CONTEXT + 0xc08),
            1, 20, (void *)PROGRESSION_ADDRESS_03000990, (void *)PROGRESSION_ADDRESS_030008B0,
            2, 1, 24, 4, 203);
        CURRENT_CONTEXT[157] = 0;
        RETURN_STATE = 49;
        NEXT_STATE = 54;
        set_state(stride, 53);
        goto shared_exit;
    }
    if (state == 35) {
        PROGRESSION_FLAGS = 0;
        value = *(volatile u8 *)PROGRESSION_ADDRESS_020021B4;
        if (value <= 98) {
            index = (u8)(*(volatile u8 *)PROGRESSION_ADDRESS_020021B5 + CURRENT_DEFINITION[42]);
            if (index > 99) {
                index = (u8)IP03_UnsignedRemainder(index, 100);
                value = (u8)(value + 1);
                PROGRESSION_FLAGS = 1;
            }
            *(volatile u8 *)PROGRESSION_ADDRESS_020021B4 = value;
            *(volatile u8 *)PROGRESSION_ADDRESS_020021B5 = index;
        } else
            *(volatile u8 *)PROGRESSION_ADDRESS_020021B5 = 0;
        if (PROGRESSION_FLAGS & 1) {
            IT03_SetAudioParameter(1, 8);
            IP03_ShowProgressionIncrease();
            IT03_EmitInterfaceEvent(87);
            PROGRESSION_THRESHOLDS = (const u8 *)(PROGRESSION_ADDRESS_08527E62_U + 10U * value);
            IP03_ActivateProgressionRules(1);
            IP03_RefreshProgressionRules();
            IT01_ChangePanel(6, 2);
            WAIT_COUNTER = 160;
            NEXT_STATE = 36;
            set_state(stride, 82);
        } else {
            PROGRESSION_THRESHOLDS = (const u8 *)PROGRESSION_ADDRESS_08527E62;
            IP03_ActivateProgressionRules(0);
            WAIT_COUNTER = 1;
            set_state(stride, 37);
        }
        goto shared_exit;
    }
    if (state == 36) {
        WAIT_COUNTER = 0;
        IT01_PlaySound(105);
        PREVIOUS_PANEL = 6;
        IT01_ChangePanel(6, 10);
        NEXT_STATE = 37;
        set_state(stride, 87);
        goto shared_exit;
    }
    if (state == 37) {
        value = (u16)(WAIT_COUNTER + 1);
        WAIT_COUNTER = value;
        if (value == 1) {
            IP03_ShowProgressionRecord(CURRENT_RECORD, PROGRESSION_FLAGS);
            IT01_ChangePanel(5, 2);
            goto shared_exit;
        }
        WAIT_COUNTER = value + 1;
        if (value <= 30)
            goto shared_exit;
        WAIT_COUNTER = 0;
        IT03_EmitInterfaceEvent(66);
        for (index = 0; index < 8; ++index)
            IP03_ApplyProgressionThreshold(CURRENT_DEFINITION,
                (u16 *)PROGRESSION_ADDRESS_0201F504, index + 1, 2U << index,
                PROGRESSION_THRESHOLDS[index]);
        if ((PROGRESSION_FLAGS & 510U) == 0) {
            set_state(stride, 39);
            goto shared_exit;
        }
        value = (u16)IP03_ResolveThresholdReward(&reward_category);
        IT03_SetAudioParameter(1, 8);
        if (value != 0) {
            IP03_ShowThresholdReward(value, reward_category);
            IT03_EmitInterfaceEvent(111);
        } else
            IP03_ShowThresholdIncrease();
        if (value == 0)
            IT03_EmitInterfaceEvent(87);
        PREVIOUS_PANEL = 6;
        IT01_ChangePanel(6, 2);
        WAIT_COUNTER = 160;
        NEXT_STATE = 38;
        set_state(stride, 82);
        goto shared_exit;
    }
    if (state == 27) {
        PREVIOUS_PANEL = 5;
        set_state(stride, 68);
        NEXT_STATE = (u8)GetGameFlag(0x203) != 0 ? 28 : 58;
        goto shared_exit;
    }
    if (state == 28) {
        if (SELECTION_MODE == 2)
            set_state(stride, 58);
        else {
            IT01_PlaySound(101);
            IP03_RefreshSelectionRecord();
            IP03_ShowProgressionRecord(CURRENT_RECORD, 0);
            PREVIOUS_PANEL = 5;
            DISPLAY[385] = 1;
            IT01_ChangePanel(5, 11);
            NEXT_STATE = 35;
            set_state(stride, 87);
        }
        goto shared_exit;
    }
    if (state == 30) {
        context = CURRENT_CONTEXT;
        count = context[133];
        value = CANDIDATE_COUNT;
        while (count < (s32)value && context[0x695U + 36U * count] == 0)
            ++count;
        if (count >= (s32)value)
            set_state(stride, 27);
        else {
            unit = (const u8 *)(PROGRESSION_ADDRESS_02000080_U +
                                264U * CANDIDATE_LIST[count]);
            context[133] = count;
            IP03_ShowLearnedUnit();
            IT03_EmitInterfaceEvent(111);
            IT01_ChangePanel(6, 2);
            context = CURRENT_CONTEXT;
            *(const u8 **)(context + 0x690) = unit;
            context[0x68d] = 0;
            CURRENT_CONTEXT[0x68c] = count;
            set_state(stride, 31);
        }
        goto shared_exit;
    }
    if (state == 31) {
        context = CURRENT_CONTEXT;
        index = context[0x68c];
        row = context + 36U * index;
        ability_entry = context[0x68d];
        if (ability_entry >= row[0x695]) {
            state = 32;
            goto advance_message_unit;
        }
        unit = (const u8 *)(PROGRESSION_ADDRESS_02000080_U +
                            264U * CANDIDATE_LIST[index]);
        context[0x68d] = ability_entry + 1;
        ability_index = row[0x696U + ability_entry];
        unit_name = IP03_GetUnitName(unit, 0);
        IP03_FormatThreeStrings((u8 *)PROGRESSION_ADDRESS_02003DB0, unit_name,
            (const u8 *)PROGRESSION_ADDRESS_083917FA, *(const u8 **)PROGRESSION_ADDRESS_085669DC);
        unit = *(const u8 **)(CURRENT_CONTEXT + 0x690);
        record = IP03_ResolveUnitAbilityRow(unit[6], ability_index);
        ability_name = *(const u8 **)(PROGRESSION_ADDRESS_085567F0_U +
                                    4U * *(const u16 *)record);
        IP03_FormatFourStrings((u8 *)PROGRESSION_ADDRESS_02003CB0,
            (const u8 *)PROGRESSION_ADDRESS_02003DB0, (const u8 *)PROGRESSION_ADDRESS_083917FA,
            ability_name, (const u8 *)PROGRESSION_ADDRESS_083917FD);
        IT01_PlaySound(103);
        IT01_WaitForVBlank();
        fill = 0;
        IT02_CpuSet(&fill, (void *)0x0600c9e0, 0x01000700);
        IT01_RenderText(CURRENT_CONTEXT + 0xc4c, 0x0600c9e0,
                         (const u8 *)PROGRESSION_ADDRESS_02003DB0, 5, 1);
        IP03_FormatTwoStrings((u8 *)PROGRESSION_ADDRESS_02003CB0, ability_name,
                              (const u8 *)PROGRESSION_ADDRESS_083917FD);
        IT01_RenderText(CURRENT_CONTEXT + 0xc4c, 0x0600cfe0,
                         (const u8 *)PROGRESSION_ADDRESS_02003CB0, 5, 1);
        WAIT_COUNTER = 120;
        NEXT_STATE = 31;
        set_state(stride, 82);
        goto shared_exit;
    }
advance_message_unit:
    if (state == 32 || state == 33) {
        if (state == 32)
            ++CURRENT_CONTEXT[0x68c];
        IT01_PlaySound(105);
        PREVIOUS_PANEL = 6;
        IT01_ChangePanel(6, 10);
        if (state == 32) {
            context = CURRENT_CONTEXT;
            context[133] = context[133] + 1;
            NEXT_STATE = context[133] > 24 ? 27 : 30;
        } else
            NEXT_STATE = 27;
        set_state(stride, 34);
        goto shared_exit;
    }
    if (state == 21) {
        if ((u16)IT01_PollText() != 0) {
            INDICATOR_PHASE = 0;
            PREVIOUS_PANEL = 5;
            DISPLAY[385] = 2;
            IT01_ChangePanel(5, 11);
            NEXT_STATE = 29;
            set_state(stride, 87);
        }
        goto shared_exit;
    }
    if (state == 38) {
        IT03_EmitInterfaceEvent(87);
        IT01_PlaySound(105);
        IT01_ChangePanel(PREVIOUS_PANEL, 10);
        WAIT_COUNTER = 10;
        NEXT_STATE = 39;
        set_state(stride, 82);
        goto shared_exit;
    }
    if (state == 39) {
        IP03_ShowProgressionRecord(CURRENT_RECORD, PROGRESSION_FLAGS);
        IT01_ChangePanel(5, 2);
        WAIT_COUNTER = 60;
        NEXT_STATE = 57;
        set_state(stride, 82);
        goto shared_exit;
    }
    if (state == 40) {
        context = CURRENT_CONTEXT;
        definition = (const u8 *)(PROGRESSION_ADDRESS_0855AE4C_U +
                        70U * *(u16 *)(node_from(context) + 32));
        value = definition[2];
        index = (value >> 6) | ((definition[3] & 15U) << 2);
        if (SELECTION_FLAGS == 0 || (value & 56U) != 16U) {
            set_state(stride, 86);
            goto shared_exit;
        }
        IT03_EmitInterfaceEvent(254);
        *(u8 *)(PROGRESSION_ADDRESS_02002CC1_U + 12U * (index - 1U)) |= 2;
        if ((u8)IP03_TestCollectionFlag(index))
            IP03_ClearCollectionFlag(index);
        IP03_StopSound(16);
        CURRENT_CONTEXT[0x686] = index - 1;
        CURRENT_CONTEXT[0x687] = 255;
        CURRENT_CONTEXT[0x688] = 0;
        CURRENT_CONTEXT[0x685] = 3;
        IP03_ConfigureProgressionPanel(-1, 1);
        IP03_RefreshProgressionPanel();
        PREVIOUS_PANEL = 4;
        DISPLAY[309] = 1;
        IT01_ChangePanel(4, 11);
        RETURN_STATE = 41;
        NEXT_STATE = 45;
        set_state(stride, 46);
        goto shared_exit;
    }
    if (state == 41) {
        if (*(volatile u16 *)PROGRESSION_ADDRESS_03000002 & 1) {
            IT01_PlaySound(100);
            set_state(stride, 42);
        }
        goto shared_exit;
    }
    if (state == 42 || state == 44) {
        PREVIOUS_PANEL = 4;
        DISPLAY[309] = 1;
        IT01_ChangePanel(4, 12);
        NEXT_STATE = state == 42 ? 43 : 86;
        set_state(stride, 46);
        goto shared_exit;
    }
    if (state == 43) {
        value = (u8)(30U - CountStatusRecordsWithBits0And1());
        IP03_ConfigureProgressionPanel(0, 2);
        definition = CURRENT_DEFINITION;
        index = (definition[2] >> 6) | ((definition[3] & 15U) << 2);
        IP03_SetProgressionPanelRecord(index, value);
        PREVIOUS_PANEL = 4;
        DISPLAY[309] = 1;
        IT01_ChangePanel(4, 11);
        CURRENT_CONTEXT[0x685] = 0;
        RETURN_STATE = 44;
        NEXT_STATE = 47;
        set_state(stride, 46);
        goto shared_exit;
    }
    if (state == 45) {
        if (node_from(CURRENT_CONTEXT)[17] == 0) {
            set_state(stride, NEXT_STATE);
            NEXT_STATE = RETURN_STATE;
        }
        goto shared_exit;
    }
    if (state == 46) {
        if (DISPLAY[76U * PREVIOUS_PANEL] == 0) {
            set_state(stride, NEXT_STATE);
            NEXT_STATE = RETURN_STATE;
        }
        goto shared_exit;
    }
    if (state == 47) {
        if (*(volatile u16 *)PROGRESSION_ADDRESS_03000002 & 1) {
            IT01_PlaySound(100);
            set_state(stride, NEXT_STATE);
            NEXT_STATE = RETURN_STATE;
        }
        goto shared_exit;
    }
    if (state == 57) {
        if (*(volatile u16 *)PROGRESSION_ADDRESS_03000002 & 1) {
            PREVIOUS_PANEL = 5;
            NEXT_STATE = 58;
            set_state(stride, 68);
        }
        goto shared_exit;
    }
    if (state == 14) {
        SELECTION_MODE = 1;
        record = IP03_ResolveRecord(*(u16 *)(node_from(CURRENT_CONTEXT) + 32));
        CURRENT_RECORD = record;
        *(const u8 **)PROGRESSION_ADDRESS_020020D0 = record;
        RECORD_ID = packed_record_id(record);
        RECORD_PROPERTY = IP03_ReadRecordProperty(record);
        CHOSEN_INDEX = 0;
        index = node_from(CURRENT_CONTEXT)[168];
        SELECTION_FLAGS = (*(const u8 *)(PROGRESSION_ADDRESS_08564671_U + 27U * index) & 2)
                        ? 0 : 1;
        set_state(stride, 8);
        goto shared_exit;
    }
    if (state == 15 || state == 16) {
        last = -1;
        SELECTION_MODE = 1;
        record = IP03_ResolveRecord(*(u16 *)(node_from(CURRENT_CONTEXT) + 32));
        CURRENT_RECORD = record;
        *(const u8 **)PROGRESSION_ADDRESS_020020D0 = record;
        RECORD_ID = packed_record_id(record);
        count = IP03_BuildAlternateList(CANDIDATE_LIST, &last);
        if (state == 16) {
            /* This arm intentionally ignores count and the helper's choice. */
            CHOSEN_INDEX = 0;
            if (node_from(CURRENT_CONTEXT)[169] == 7) {
                SELECTION_FLAGS = 0;
                set_state(stride, 8);
            }
        } else {
            CANDIDATE_COUNT = count;
            if (count == 1)
                CHOSEN_INDEX = CANDIDATE_LIST[0];
            else if (last != -1)
                CHOSEN_INDEX = last;
            else {
                index = IT03_SignedRemainder((s16)IP03_RandomWord(), count);
                CHOSEN_INDEX = *(u8 *)((u32)CANDIDATE_LIST + index);
            }
            SELECTION_FLAGS = 0;
            set_state(stride, 8);
        }
        goto shared_exit;
    }
    if (state == 18) {
        if ((u16)IT01_PollText() != 0) {
            /* Retail also reads this byte before replacing its arithmetic
             * result with the fixed continuation selector. */
            (void)*(volatile u8 *)(node_from(CURRENT_CONTEXT) + 169);
            NEXT_STATE = 48;
            set_state(stride, 19);
        }
        goto shared_exit;
    }
    if (state == 19) {
        if (*(volatile u16 *)PROGRESSION_ADDRESS_03000002 & 1)
            set_state(stride, NEXT_STATE);
        goto shared_exit;
    }
    if (state == 49) {
        RETURN_STATE = 52;
        NEXT_STATE = 52;
        set_state(stride, 79);
        goto shared_exit;
    }
    if (state == 53) {
        IT01_PollText();
        if (((*(volatile u16 *)PROGRESSION_ADDRESS_03000002 & 1) &&
             CURRENT_CONTEXT[157] > 30) || CURRENT_CONTEXT[157] > 90) {
            CURRENT_CONTEXT[157] = 0;
            IT01_ClearText();
            NEXT_STATE = RETURN_STATE;
            set_state(stride, RETURN_STATE);
        } else
            ++CURRENT_CONTEXT[157];
        goto shared_exit;
    }
    if (state == 54) {
        IT01_PollText();
        counter = CURRENT_CONTEXT + 157;
        value = *counter;
        *counter = value + 1;
        if (value > 15)
            set_state(stride, NEXT_STATE);
        goto shared_exit;
    }
    if (state == 56) {
        set_state(stride, 40);
        goto shared_exit;
    }
    if (state == 10) {
        if (SELECTION_FLAGS != 0) {
            IT02_SelectionSound(2);
            NEXT_STATE = 12;
        } else {
            IT02_SelectionSound(3);
            NEXT_STATE = 11;
        }
        set_state(stride, 87);
        goto shared_exit;
    }
    if (state == 59) {
        if (*(volatile u16 *)PROGRESSION_ADDRESS_03000002 & 1) {
            NEXT_STATE = 61;
            set_state(stride, 60);
        }
        goto shared_exit;
    }
    if (state == 60 || state == 62) {
        if (*(volatile u16 *)PROGRESSION_ADDRESS_03000002 & 1) {
            IT01_ChangePanel(6, 10);
            set_state(stride, state == 60 ? NEXT_STATE : 61);
        }
        goto shared_exit;
    }
    if (state == 64) {
        IT01_SetSlotMode(1, 17);
        set_state(stride, 65);
        goto shared_exit;
    }
    if (state == 65) {
        if (CURRENT_CONTEXT[0xa53] == 255)
            set_state(stride, 48);
        goto shared_exit;
    }
    if (state == 68 || state == 69) {
        if (state == 69 && !(*(volatile u16 *)PROGRESSION_ADDRESS_03000002 & 1))
            goto shared_exit;
        IT01_PlaySound(105);
        DISPLAY[76U * PREVIOUS_PANEL + 5] = 2;
        IT01_ChangePanel(PREVIOUS_PANEL, state == 68 ? 12 : 13);
        set_state(stride, 87);
        goto shared_exit;
    }
    if (state == 76) {
        IP03_ResetInterface();
        set_state(stride, 77);
        goto shared_exit;
    }
    if (state == 78 || state == 81) {
        NEXT_STATE = RETURN_STATE;
        set_state(stride, RETURN_STATE);
        goto shared_exit;
    }
    if (state == 79) {
        set_state(stride, 80);
        goto shared_exit;
    }
    if (state == 82) {
        if (WAIT_COUNTER != 0)
            --WAIT_COUNTER;
        value = WAIT_COUNTER;
        if (value <= 60 &&
            (value == 0 || (*(volatile u16 *)PROGRESSION_ADDRESS_03000002 & 1)))
            set_state(stride, NEXT_STATE);
        goto shared_exit;
    }
    if (state == 83) {
        if ((u16)IT01_PollText() != 0)
            set_state(stride, NEXT_STATE);
        goto shared_exit;
    }
    if (state == 87 || state == 253) {
        if (DISPLAY[76U * PREVIOUS_PANEL] == 0)
            set_state(stride, NEXT_STATE);
        goto shared_exit;
    }
    if (state == 34) {
        if (DISPLAY[76U * PREVIOUS_PANEL] == 0) {
            IT03_EmitInterfaceEvent(66);
            set_state(stride, NEXT_STATE);
        }
        goto shared_exit;
    }

    /* All other byte selectors share the original terminal service tail. */
    goto shared_exit;

initialize_selection:
    AUXILIARY_FLAG = 0;
    INDICATOR_PHASE = 0;
    SERVICE_ENABLED = 0;
    PROGRESSION_FLAGS = 0;
    SELECTION_MODE = 0;
    RECORD_PROPERTY = 0;
    IP03_ResetInterface();
    IT01_ClearPendingRows();
    SELECTION_FLAGS = *(volatile u32 *)PROGRESSION_ADDRESS_02003C24 & 1;
    context = CURRENT_CONTEXT;
    node = node_from(context);
    mode = node[169];
    if (mode == 2)
        set_state(stride, 3);
    else if (mode == 3)
        set_state(stride, 4);
    else if (mode == 4 || mode == 5)
        set_state(stride, SELECTION_FLAGS != 0 ? 5 : 15);
    else if (mode == 6)
        set_state(stride, 14);
    else if (mode == 7)
        set_state(stride, 16);
    else if (node[172] != 0) {
        *(u16 *)(node + 34) = 0xffff;
        record = *(const u8 **)(node_from(context) + 36);
        CURRENT_RECORD = record;
        *(const u8 **)PROGRESSION_ADDRESS_020020D0 = record;
        RECORD_ID = packed_record_id(record);
        CHOSEN_INDEX = 0;
        while (*(u16 *)(PROGRESSION_ADDRESS_02000096_U + 264U * CHOSEN_INDEX) != RECORD_ID) {
            ++CHOSEN_INDEX;
            if (CHOSEN_INDEX > 23)
                break;
        }
        set_state(stride, 2);
    } else
        *(u8 *)((u32)context + stride + 0x987U) = 255;

shared_exit:
    if (SERVICE_ENABLED != 0)
        IT01_ServiceText();
    phase = INDICATOR_PHASE;
    if (phase != 0) {
        IP03_DrawIndicator((const u8 *)PROGRESSION_ADDRESS_083919EE, 112,
            (phase >> 4) + 158, 0, 0, 0, 0, 1, 0, 0, 0);
        /* The draw helper may have changed the byte: reload before wrapping. */
        phase = INDICATOR_PHASE + 1;
        INDICATOR_PHASE = phase;
        if (phase > 40)
            INDICATOR_PHASE = 1;
    }
}
