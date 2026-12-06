#include "battle/target-resolution/interfaces/080a23b8_battle_target_resolver.h"

/* The aliases name observed call targets; their gameplay meanings remain open. */
extern u32 RetailCall_08002804(void);
extern u32 RetailCall_08099644();
extern u32 RetailCall_08099bac();
extern u32 RetailCall_0809a740();
extern u32 RetailCall_0809a77c();
extern u32 RetailCall_0809aa94();
extern u32 RetailCall_0809d6bc();
extern u32 RetailCall_0809d86c();
extern u32 RetailCall_080a215c();
extern u32 RetailCall_080a2210();
extern u32 RetailCall_080a39f8();
extern u32 RetailCall_080a8858();
extern u32 RetailCall_080a8968();
extern u32 RetailCall_080c7ea4();
extern u32 RetailCall_080c8240();
extern u32 RetailCall_080c8280();
extern u32 RetailCall_080ca7a4();
extern u32 RetailCall_080ca900();
extern u32 RetailCall_080ca9e8();
extern u32 RetailCall_080ccd50();
extern u32 RetailCall_080cd8cc();
extern u32 RetailCall_0812e0fc();
extern u32 RetailCall_0812e6a4();
extern u32 RetailCall_0812ed98();
extern u32 RetailCall_0812ef94();
extern u32 RetailCall_0812f0cc();
extern u32 RetailCall_0812f0d8();
extern u32 RetailCall_0812f0e4();
extern u32 RetailCall_0812f154();
extern u32 RetailCall_0812f17c();
extern u32 RetailCall_0812f1dc();
extern u32 RetailCall_0812f2a4();
extern u32 RetailCall_0812f328();
extern u32 RetailCall_0812f34c();
extern u32 RetailCall_0812f358();
extern u32 RetailCall_0812f39c();
extern u32 RetailCall_08130200();
extern u32 RetailCall_081302f8();
extern u32 RetailCall_08130654();
extern u32 RetailCall_08130688();
extern u32 RetailCall_08130868();
extern u32 RetailCall_08130fbc();
extern u32 RetailCall_08131024(void);
extern u32 RetailCall_08131378();
extern u32 RetailCall_08131b20(void);
extern u32 RetailCall_08131c58();
extern u32 RetailCall_081329ec();
extern u32 RetailCall_0813388c(void);
extern u32 RetailCall_08133988(void);
extern u32 RetailCall_08133bb4();
extern u32 RetailCall_08133bc4();
extern u32 RetailCall_08133bd4(void);
extern u32 RetailCall_08133c00();
extern u32 RetailCall_08134170();
extern u32 RetailCall_0814224c();
extern u32 RetailCall_08142250();
extern u32 RetailCall_08142950();

#define ReadByte(base, offset) \
    (*((volatile const u8 *)((base) + (offset))))
#define ReadHalfword(base, offset) \
    (*((volatile const u16 *)((base) + (offset))))
#define ReadWord(base, offset) \
    (*((volatile const u32 *)((base) + (offset))))
#define WriteByte(base, offset, value) \
    (*((volatile u8 *)((base) + (offset))) = (u8)(value))
#define WriteHalfword(base, offset, value) \
    (*((volatile u16 *)((base) + (offset))) = (u16)(value))
#define WriteWord(base, offset, value) \
    (*((volatile u32 *)((base) + (offset))) = (u32)(value))
#define RowUnitContext(row) ((u8 *)ReadWord((row), 0))
#define UnitFromContext(context) ((u8 *)ReadWord((context), 0))
#define UnitFromRow(row) (UnitFromContext(RowUnitContext(row)))
#define IncrementSaturatingByte(base, offset) do { \
    u8 saturating_value = ReadByte((base), (offset)); \
    if (saturating_value < 255) \
        saturating_value = (u8)(saturating_value + 1); \
    WriteByte((base), (offset), saturating_value); \
} while (0)
#define SaturateUnitCounter(unit, offset) \
    IncrementSaturatingByte((unit), (offset))
#define MarkClassification(row_pointer, classification_value) do { \
    u8 *classification_row = (row_pointer); \
    u8 classification_kind = (u8)(classification_value); \
    u32 classification_word; \
    if (classification_kind == 1) { \
        classification_word = ReadWord(classification_row, 16) | 0x2000; \
        WriteWord(classification_row, 16, classification_word); \
        if ((u8)RetailCall_0812f17c((u32)UnitFromRow(classification_row)) != 0) { \
            classification_word = ReadWord(classification_row, 16) | 0x1000; \
            WriteWord(classification_row, 16, classification_word); \
        } \
        RetailCall_08099bac((u32)RowUnitContext(classification_row)); \
    } else if (classification_kind == 2) { \
        classification_word = ReadWord(classification_row, 16) | 0x0200; \
        WriteWord(classification_row, 16, classification_word); \
    } else if (classification_kind == 3) { \
        classification_word = ReadWord(classification_row, 16) | 0x0100; \
        WriteWord(classification_row, 16, classification_word); \
    } \
} while (0)
#define MarkAmountClassification(row_pointer, amount_value) do { \
    u8 *amount_row = (row_pointer); \
    s16 amount_classification_input = (s16)(amount_value); \
    u8 amount_classification = (u8)RetailCall_080a2210( \
        (u32)UnitFromRow(amount_row), \
        (u32)(s32)amount_classification_input); \
    MarkClassification(amount_row, amount_classification); \
} while (0)
#define UpdateCounterParts(record_pointer, row_pointer, count_actor) do { \
    u8 *counter_record = (record_pointer); \
    u8 *counter_row = (row_pointer); \
    u8 *counter_context; \
    u8 *counter_unit; \
    if (count_actor) \
        SaturateUnitCounter(UnitFromContext((u8 *)ReadWord(counter_record, 0)), 241); \
    counter_context = RowUnitContext(counter_row); \
    counter_unit = UnitFromContext(counter_context); \
    if ((u8)RetailCall_080cd8cc((u32)counter_unit) == 0) { \
        counter_context = RowUnitContext(counter_row); \
        counter_unit = UnitFromContext(counter_context); \
        SaturateUnitCounter(counter_unit, 242); \
        counter_context = RowUnitContext(counter_row); \
        counter_unit = UnitFromContext(counter_context); \
        if ((u8)RetailCall_080c8240((u32)counter_unit) != 0) { \
            volatile u8 *global_counter = (volatile u8 *)0x02003c2b; \
            *global_counter = (u8)(*global_counter + 1); \
        } \
    } \
} while (0)
#define UpdatePerTargetCounters(record_pointer, row_pointer) \
    UpdateCounterParts((record_pointer), (row_pointer), 1)
#define UpdateEffectCounters(record_pointer, row_pointer) \
    UpdateCounterParts((record_pointer), (row_pointer), \
        ((ReadHalfword((row_pointer), 12) & 0x40) == 0))

u32 BattleCoreFlow_000A23B8(u8 *record, u8 *actor_context,
                            u8 *lookup_context, u32 reaction_flag,
                            u32 option, u32 coordinate_argument,
                            u32 nested_flag, u32 reflection_gate)
{
    u8 *rows;
    u8 *row;
    u8 *row_context;
    u8 *target_unit;
    u8 *actor_unit;
    u8 *target_context;
    u8 *scratch;
    u32 row_count;
    u32 row_index;
    u32 row_slot;
    u32 pass_index;
    u32 result_accumulator;
    u32 pass_result_bits;
    u32 special_row_result;
    u32 amount_word;
    u32 result;
    u32 previous_equipment_value;
    u32 target_flags_snapshot;
    u32 target_flags;
    u32 target_generation;
    u32 target_bytes;
    u32 target_name;
    u32 status_result;
    u32 reaction_tag;
    u32 current_option;
    u32 displacement_enabled;
    u32 current_nested_flag;
    u32 current_reflection_gate;
    u32 local_reaction_enabled;
    u32 classification;
    u32 probability;
    u32 type_selector;
    u32 counter_enabled;
    u32 random_halfword;
    u32 first_split;
    u32 query_result;
    u32 slot_value;
    u32 cumulative_status;
    u32 unit_state;
    u32 state_before;
    u32 late_status;
    u32 saved_reaction_tag;
    u32 random_flag;
    s32 signed_amount;
    s32 signed_cost;
    s32 coordinate_x;
    s32 coordinate_y;
    s32 delta_x;
    s32 delta_y;
    u16 amount_halfword;
    u16 property_value;
    u8 probability_byte;
    u8 classification_byte;
    u8 result_byte;
    u8 destination_x;
    u8 destination_y;
    u8 old_x;
    u8 old_y;
    u8 post_status_x;
    u8 post_status_y;
    u8 direction;

    current_option = (u8)option;
    displacement_enabled = current_option == 2;
    current_nested_flag = (u8)nested_flag;
    current_reflection_gate = (u8)reflection_gate;
    local_reaction_enabled = (u8)reaction_flag;
    result_accumulator = 0;
    pass_result_bits = 0;
    row_index = 0;
    rows = record + 32;
    row_count = ReadByte(record, 704); /* snapshot once before any helper */

    if (ReadWord(record, 0) != 0) {
        RetailCall_08099644((u32)lookup_context,
                            (u32)(s32)(s8)ReadByte(record, 10),
                            (u32)(s32)(s8)ReadByte(record, 11),
                            (u32)record);
    }

    *((volatile u16 *)0x0200f410) = 0;
    *((volatile u16 *)0x0200f412) = 0;

    if (ReadByte(record, 9) == 12) {
        signed_cost = (s16)RetailCall_0812ed98(
            ReadWord(actor_context, 0), ReadHalfword(record, 16));
        actor_unit = UnitFromContext(actor_context);
        target_context = (u8 *)ReadWord(record, 32);
        amount_word = RetailCall_080c7ea4(
            (u32)UnitFromContext(target_context), 21);
        amount_word += (u32)signed_cost;
        target_context = (u8 *)ReadWord(record, 32);
        previous_equipment_value = RetailCall_080c7ea4(
            (u32)UnitFromContext(target_context), 22);
        if (amount_word > previous_equipment_value) {
            target_context = (u8 *)ReadWord(record, 32);
            amount_word = RetailCall_080c7ea4(
                (u32)UnitFromContext(target_context), 22);
        }
        target_context = (u8 *)ReadWord(record, 32);
        WriteHalfword(UnitFromContext(target_context), 28, (u16)amount_word);
        WriteHalfword(record, 44, (u16)(ReadHalfword(record, 44) | 0x82));
        WriteHalfword(record, 64, (u16)(0 - signed_cost));
        WriteHalfword(record, 16, 0);
        WriteHalfword(record, 18, 0);
        amount_word = RetailCall_080a8968(ReadWord(record, 32));
        WriteWord(record, 40, amount_word);
        return 0;
    }

    /* Option 2 bypasses the ordinary numeric path at the observed branch. */
    current_nested_flag = (u8)nested_flag;

    for (row_index = 0; row_index < row_count; ++row_index) {
        row_slot = row_index * 44;
        row = rows + row_slot;
        target_flags = ReadHalfword(row, 12);
        if ((target_flags & 0x8000) != 0)
            continue;
        row_context = RowUnitContext(row);
        if (row_context == (u8 *)0)
            continue;

        actor_unit = UnitFromContext((u8 *)ReadWord(record, 0));
        WriteByte(actor_unit, 248, ReadByte(record, 8));
        reaction_tag = 0;
        local_reaction_enabled = (u8)reaction_flag;
        if (local_reaction_enabled != 0) {
            target_unit = UnitFromContext(RowUnitContext(row));
            reaction_tag = (u8)RetailCall_0812e6a4((u32)target_unit);
            target_unit = UnitFromContext(RowUnitContext(row));
            if ((u8)RetailCall_0812f0e4((u32)target_unit,
                                         (u32)(s32)(s8)ReadByte(target_unit, 246),
                                         (u32)(s32)(s8)ReadByte(target_unit, 247)) == 0)
                reaction_tag = 0;
            if (ReadHalfword(record, 16) == 0x0109)
                reaction_tag = 0;
            if (RowUnitContext(row) == (u8 *)ReadWord(record, 0))
                reaction_tag = 0;
            if (ReadHalfword(record, 16) != 0 &&
                (reaction_tag == 7 || reaction_tag == 9 || reaction_tag == 5)) {
                reaction_tag = 0;
                local_reaction_enabled = 0;
            }
        }

        if (ReadHalfword(record, 16) == 0 ||
            ReadHalfword(record, 16) == 223) {
            {
                u8 *actor_argument = actor_context;
                u8 *lookup_argument = lookup_context;
                u32 reaction_enabled = local_reaction_enabled;
                u32 option = current_option;
                u32 nested_flag = current_nested_flag;

    u8 *actor_context;
    u8 *actor_unit;
    u8 *target_context;
    u8 *target_unit;
    u32 mode;
    u32 action;
    u32 probability_result;
    u32 target_property;
    u32 actor_property;
    u32 amount_result;
    u32 classification;
    u32 amount_word;
    u32 target_max_hp;
    u32 special_result;
    u32 output_result;
    s32 signed_amount;
    s32 signed_probability;
    u16 amount_halfword;
    u8 probability;
    u8 destination_x;
    u8 destination_y;
    u8 delta_x;
    u8 delta_y;
    u8 direction;
    u8 target_x;
    u8 target_y;
    u32 temporary_words[177];

    actor_context = (u8 *)ReadWord(record, 0);
    target_context = RowUnitContext(row);
    actor_unit = UnitFromContext(actor_context);
    target_unit = UnitFromContext(target_context);
    action = ReadHalfword(record, 16);
    mode = ReadByte(record, 9);

    probability = (u8)RetailCall_0812ef94(
        (u32)actor_unit, (u32)target_unit, ReadHalfword(record, 18),
        reaction_enabled, reaction_enabled);
    target_property = RetailCall_080c7ea4((u32)UnitFromContext(RowUnitContext(row)), 19);
    if (target_property == 0 || mode == 3)
        probability = 100;

    if (mode == 2) {
        WriteHalfword(row, 14, 1);
        WriteHalfword(row, 12, (u16)(ReadHalfword(row, 12) | 0x80));
        MarkAmountClassification(row, (s16)ReadHalfword(row, 30));
        counter_enabled = (u8)RetailCall_080a8858((u32)row, 3);
        if (counter_enabled != 0) {
            UpdatePerTargetCounters(record, row);
            RetailCall_080a215c((u32)ReadWord(record, 0),
                                (u32)RowUnitContext(row));
        }
        if ((s16)ReadHalfword(row, 30) != 0) {
            target_unit = UnitFromContext(RowUnitContext(row));
            RetailCall_08133bb4((u32)target_unit, 21);
            RetailCall_08130688(ReadHalfword(record, 18), action,
                                (u32)UnitFromContext(RowUnitContext(row)));
        }
        RetailCall_08131c58((u32)UnitFromContext(RowUnitContext(row)));
        goto ordinary_action_done;
    }

    if (reaction_tag == 7) {
        amount_halfword = 0;
        target_unit = UnitFromContext(RowUnitContext(row));
        special_result = RetailCall_0812f0d8((u32)target_unit,
                                              (u32)&amount_halfword);
        if (special_result == 0)
            amount_halfword = 0;
        RetailCall_0814224c((u32)temporary_words, 708,
                            ReadWord((const u8 *)0x0836d4b8, 0));
        actor_unit = UnitFromContext((u8 *)ReadWord(record, 0));
        actor_context = (u8 *)ReadWord(record, 0);
        target_context = RowUnitContext(row);
        special_result = RetailCall_080a39f8(
            (u32)temporary_words, (u32)actor_argument,
            (u32)lookup_argument, (u32)target_context,
            (u32)(s32)(s8)ReadByte(actor_unit, 246),
            (u32)(s32)(s8)ReadByte(actor_unit, 247), 0,
            amount_halfword, 4, 0, coordinate_argument,
            (u8)nested_flag);
        if (special_result == 1) {
            WriteHalfword(row, 14, 3);
            WriteHalfword(record, 4,
                          (u16)(ReadHalfword(record, 4) | 0x41));
            RetailCall_08134170((u32)UnitFromContext((u8 *)ReadWord(record, 0)),
                                (u32)UnitFromContext(RowUnitContext(row)));
            goto ordinary_action_done;
        }
        probability = (u8)RetailCall_0812ef94(
            (u32)UnitFromContext((u8 *)ReadWord(record, 0)),
            (u32)UnitFromContext(RowUnitContext(row)),
            ReadHalfword(record, 18), 0, 0);
        reaction_tag = 0;
    }

    if (reaction_tag == 9 && action == 0) {
        special_result = RetailCall_080ca7a4(ReadHalfword(record, 18), 3);
        if (special_result == 13 ||
            RetailCall_080ca7a4(ReadHalfword(record, 18), 3) == 14) {
            WriteHalfword(row, 14, 4);
            WriteHalfword(record, 4,
                          (u16)(ReadHalfword(record, 4) | 2));
            RetailCall_08134170((u32)UnitFromContext((u8 *)ReadWord(record, 0)),
                                (u32)UnitFromContext(RowUnitContext(row)));
            WriteHalfword(row, 12,
                          (u16)(ReadHalfword(row, 12) | 4));
            goto ordinary_action_done;
        }
    }

    target_unit = UnitFromContext(RowUnitContext(row));
    if ((u8)RetailCall_080c8280((u32)target_unit) != 0)
        probability = 100;
    actor_context = (u8 *)ReadWord(record, 0);
    if (actor_context != (u8 *)0) {
        signed_probability = (s8)probability;
        if (signed_probability > 0 &&
            (u8)RetailCall_080c8240(
                (u32)UnitFromContext((u8 *)ReadWord(record, 0))) == 0) {
            probability = (u8)(probability + 10);
            if ((s8)probability > 100)
                probability = 100;
        }
    }

    probability_result = RetailCall_0812f1dc(
        (u16)(s16)(s8)probability);
    if ((u8)probability_result == 0 && (u8)option != 2) {
        WriteHalfword(row, 14, 2);
        RetailCall_08134170((u32)UnitFromContext((u8 *)ReadWord(record, 0)),
                            (u32)UnitFromContext(RowUnitContext(row)));
        goto ordinary_action_done;
    }

    WriteHalfword(row, 12, (u16)(ReadHalfword(row, 12) | 0x80));
    WriteHalfword(row, 14, 1);
    if (mode == 4)
        reaction_tag = 8;
    else if (mode == 6)
        reaction_tag = 10;
    else if (reaction_tag == 4 || reaction_tag == 10)
        reaction_tag = 0;

    probability_result = RetailCall_0812e0fc(
        (u32)UnitFromContext((u8 *)ReadWord(record, 0)),
        (u32)UnitFromContext(RowUnitContext(row)));
    amount_result = RetailCall_08130200(
        (u32)UnitFromContext((u8 *)ReadWord(record, 0)),
        (u32)UnitFromContext(RowUnitContext(row)),
        0, ReadHalfword(record, 18), reaction_tag, 0);
    amount_halfword = (u16)amount_result;
    if (action == 223) {
        signed_amount = (s16)amount_halfword;
        if (signed_amount < 0)
            signed_amount = -signed_amount;
        if (signed_amount > 1)
            amount_halfword = (u16)((s16)amount_halfword >> 1);
    }

    probability_result = RetailCall_0812f1dc((u16)probability_result);
    signed_amount = (s16)amount_halfword;
    if ((u8)probability_result != 0 && signed_amount > 0) {
        amount_result = RetailCall_08130200(
            (u32)UnitFromContext((u8 *)ReadWord(record, 0)),
            (u32)UnitFromContext(RowUnitContext(row)),
            0, ReadHalfword(record, 18), reaction_tag, 1);
        amount_halfword = (u16)amount_result;
        if (action == 223) {
            signed_amount = (s16)amount_halfword;
            if (signed_amount < 0)
                signed_amount = -signed_amount;
            if (signed_amount > 1)
                amount_halfword = (u16)((s16)amount_halfword >> 1);
        }
        displacement_enabled = 1;
        if ((u8)option == 2) {
            current_option = 1;
            option = 1;
        }
    }

    if (displacement_enabled != 0) {
        destination_x = 0;
        destination_y = 0;
        target_context = RowUnitContext(row);
        special_result = RetailCall_0809aa94(
            (u32)(u8 *)ReadWord(record, 0), (u32)target_context,
            (u32)&destination_x, (u32)&destination_y);
        if ((u8)option != 2)
            WriteHalfword(row, 12,
                          (u16)(ReadHalfword(row, 12) | 0x20));
        if ((u8)special_result != 0 && (u8)option != 0) {
            target_context = RowUnitContext(row);
            target_unit = UnitFromContext(target_context);
            target_x = ReadByte(target_unit, 246);
            target_y = ReadByte(target_unit, 247);
            delta_x = (u8)(destination_x - target_x);
            delta_y = (u8)(destination_y - target_y);
            output_result = RetailCall_081302f8(
                (u32)UnitFromContext(RowUnitContext(row)),
                (u32)(s32)(s8)target_x, (u32)(s32)(s8)target_y,
                (u32)(s32)(s8)(u8)(target_x + delta_x),
                (u32)(s32)(s8)(u8)(target_y + delta_y));
            WriteHalfword(row, 28, (u16)output_result);
            target_context = RowUnitContext(row);
            direction = (u8)RetailCall_0809d6bc(
                (u32)(s32)(s8)delta_x, (u32)(s32)(s8)delta_y);
            output_result = RetailCall_0809d86c(
                (u32)target_context, direction,
                (u32)(s32)(s16)ReadHalfword(row, 28));
            WriteWord(row, 4, output_result);
            target_unit = UnitFromContext(RowUnitContext(row));
            WriteByte(target_unit, 246,
                      (u8)(ReadByte(target_unit, 246) + delta_x));
            target_unit = UnitFromContext(RowUnitContext(row));
            WriteByte(target_unit, 247,
                      (u8)(ReadByte(target_unit, 247) + delta_y));
            WriteHalfword(row, 12,
                          (u16)(ReadHalfword(row, 12) | 0x400));
            WriteHalfword(record, 4,
                          (u16)(ReadHalfword(record, 4) | 0x100));
        }
    }

    signed_amount = (s16)amount_halfword;
    target_context = RowUnitContext(row);
    target_unit = UnitFromContext(target_context);
    if (signed_amount < 0) {
        if ((u8)RetailCall_080c8280((u32)UnitFromContext(RowUnitContext(row))) == 0) {
            output_result = RetailCall_080a8968(
                (u32)RowUnitContext(row));
            WriteWord(row, 8, output_result);
        } else {
            amount_halfword = 0;
            signed_amount = 0;
        }
    }
    if (signed_amount > 0 &&
        (u8)RetailCall_08130868(
            (u32)UnitFromContext((u8 *)ReadWord(record, 0)),
            (u32)UnitFromContext(RowUnitContext(row))) != 0) {
        amount_halfword = 0;
        signed_amount = 0;
    }

    if (ReadHalfword(record, 18) != 0 &&
        (u8)RetailCall_08130654(ReadHalfword(record, 18)) != 0 &&
        (action == 0 || RetailCall_080ccd50(action, 3) != 0)) {
        WriteHalfword(record, 6,
                      (u16)(ReadHalfword(record, 6) - signed_amount));
    }

    target_property = 0;
    if (reaction_tag == 13)
        target_property = RetailCall_080c7ea4(
            (u32)UnitFromContext(RowUnitContext(row)), 21);
    if (reaction_tag == 13 && target_property != 0 && signed_amount >= 0) {
        WriteHalfword(row, 12,
                      (u16)(ReadHalfword(row, 12) | 2));
        WriteHalfword(row, 32, amount_halfword);
        target_unit = UnitFromContext(RowUnitContext(row));
        amount_word = (u32)ReadHalfword(target_unit, 28) - signed_amount;
        if ((s32)amount_word < 0)
            amount_word = 0;
        target_max_hp = ReadHalfword(target_unit, 30);
        if (amount_word > target_max_hp)
            amount_word = target_max_hp;
        WriteHalfword(target_unit, 28, (u16)amount_word);
        if (amount_halfword != 0)
            WriteWord(row, 16, ReadWord(row, 16) | 0x80);
    } else {
        WriteHalfword(row, 12,
                      (u16)(ReadHalfword(row, 12) | 1));
        WriteHalfword(row, 30, amount_halfword);
        MarkAmountClassification(row, (s16)ReadHalfword(row, 30));
        counter_enabled = (u8)RetailCall_080a8858((u32)row, 3);
        if (counter_enabled != 0) {
            UpdatePerTargetCounters(record, row);
            RetailCall_080a215c((u32)ReadWord(record, 0),
                                (u32)RowUnitContext(row));
        }
    }

    /* Retail joins both MP diversion and ordinary handling at the displacement tail. */
    if ((ReadHalfword(row, 12) & 0x400) != 0) {
        MarkAmountClassification(row, (s16)ReadHalfword(row, 28));
        if ((u8)RetailCall_080a8858((u32)row, 3) != 0) {
            UpdatePerTargetCounters(record, row);
            RetailCall_080a215c((u32)ReadWord(record, 0),
                                (u32)RowUnitContext(row));
        }
    }
    if ((s16)ReadHalfword(row, 30) != 0) {
        target_unit = UnitFromContext(RowUnitContext(row));
        RetailCall_08133bb4((u32)target_unit, 21);
        RetailCall_08130688(ReadHalfword(record, 18), action,
                            (u32)UnitFromContext(RowUnitContext(row)));
    }
    RetailCall_08131c58((u32)UnitFromContext(RowUnitContext(row)));
    (void)classification;
    (void)destination_x;
    (void)destination_y;
    (void)direction;
    (void)coordinate_argument;

ordinary_action_done:
                ;
            }
            continue;
        } else {
            if (RetailCall_080ccd50(ReadHalfword(record, 16), 18) != 0 &&
                current_reflection_gate == 1 &&
                (u8)RetailCall_0812f154((u32)UnitFromRow(row)) != 0) {
                WriteHalfword(row, 14, 5);
                WriteHalfword(row, 12, (u16)(ReadHalfword(row, 12) | 0x8000));
                result_accumulator = 1;
                RetailCall_08134170((u32)UnitFromContext((u8 *)ReadWord(record, 0)),
                                    (u32)UnitFromRow(row));
                continue;
            }
        }

        /* The full helper sequence for nonordinary records joins the same row passes. */
        target_unit = UnitFromRow(row);
        RetailCall_0812f2a4(ReadHalfword(record, 16), ReadHalfword(record, 18),
                            current_nested_flag);
        if ((u8)RetailCall_080c8240((u32)UnitFromContext((u8 *)ReadWord(record, 0))) != 0)
            result_byte = (u8)RetailCall_0809a740((u32)lookup_context);
        else
            result_byte = (u8)RetailCall_0809a77c((u32)lookup_context);
        *((volatile u8 *)0x0200f414) = result_byte;
        if ((u8)RetailCall_08133bc4((u32)UnitFromContext((u8 *)ReadWord(record, 0))) != 0) {
            amount_word = (u16)RetailCall_08133c00(ReadHalfword(record, 16));
            if ((u16)amount_word != 0)
                RetailCall_080ca9e8(amount_word, 1);
        }
        if (RetailCall_080ccd50(ReadHalfword(record, 16), 27) != 0 &&
            (u8)RetailCall_08133bc4((u32)UnitFromContext((u8 *)ReadWord(record, 0))) != 0)
            RetailCall_080ca9e8(ReadHalfword(record, 18), 1);
        RetailCall_0812f34c(0);

        for (pass_index = 0; pass_index < 3; ++pass_index) {
            u8 *global_status;
            u32 pass_mask;
            u32 current_unit_property;

            row_context = RowUnitContext(row);
            target_unit = UnitFromContext(row_context);
            actor_unit = UnitFromContext((u8 *)ReadWord(record, 0));
            *((volatile u32 *)0x0200f3f0) = (u32)actor_unit;
            *((volatile u32 *)0x0200f3f4) = (u32)target_unit;
            RetailCall_0812f328(pass_index);

            if (ReadByte(record, 9) == 11)
                goto pass_succeeded;
            if ((u8)RetailCall_08131024() != 6 &&
                (ReadHalfword(row, 12) & 0x40) != 0) {
                pass_mask = (pass_result_bits >> pass_index) & 1;
                if (pass_mask == 0)
                    goto pass_complete;
                RetailCall_0812f39c(pass_index);
                goto pass_complete;
            }
            if ((u8)RetailCall_08130fbc() == 0)
                goto pass_complete;

            WriteHalfword(row, 12, (u16)(ReadHalfword(row, 12) | 0x8000));
            if (RetailCall_080ccd50(ReadHalfword(record, 16), 27) != 0) {
                actor_unit = UnitFromContext((u8 *)ReadWord(record, 0));
                target_unit = UnitFromRow(row);
                if ((u8)RetailCall_080c8240((u32)actor_unit) ==
                    (u8)RetailCall_080c8240((u32)target_unit))
                    reaction_tag = 0;
                if (reaction_tag == 4) {
                    WriteHalfword(row, 14, 6);
                    if ((u8)RetailCall_08133bc4((u32)UnitFromRow(row)) != 0)
                        RetailCall_080ca900(ReadHalfword(record, 18), 1);
                    WriteHalfword(row, 42, ReadHalfword(record, 18));
            continue;
                }
            }

            status_result = (u8)RetailCall_08131378();
            actor_unit = (u8 *)ReadWord(record, 0);
            if (actor_unit != (u8 *)0 && (s8)status_result > 0 &&
                (u8)RetailCall_080c8240((u32)UnitFromContext(actor_unit)) == 0) {
                status_result = (u8)(status_result + 10);
                if ((s8)status_result > 100)
                    status_result = 100;
            }
            if ((u8)RetailCall_0812f1dc(status_result) == 0) {
                result_byte = (u8)RetailCall_08133bd4();
                if (result_byte == 49) {
                    target_unit = UnitFromRow(row);
                    status_result = RetailCall_081329ec((u32)target_unit);
                    if ((s8)status_result < 0)
                        goto pass_complete;
                    target_unit = UnitFromRow(row);
                    WriteHalfword(row, 40,
                                  ReadHalfword(target_unit, 42 + ((u32)(s8)status_result << 1)));
                } else if (result_byte >= 65 && result_byte <= 66) {
                    target_unit = UnitFromRow(row);
                    RetailCall_0812f0cc((u32)target_unit, (u32)&amount_halfword);
                    WriteHalfword(row, 40, amount_halfword);
                } else {
                    goto pass_complete;
                }
                goto pass_succeeded;
            }

pass_succeeded:
            pass_result_bits = (u8)(pass_result_bits | (1u << pass_index));
            target_unit = UnitFromRow(row);
            RetailCall_0812f34c((u32)target_unit);
            slot_value = RetailCall_08131b20();
            if (pass_index <= 1)
                *((volatile u16 *)(0x0200f410 + pass_index * 2)) = (u16)slot_value;
            type_selector = (u8)RetailCall_0812f358();
            target_unit = UnitFromRow(row);
            previous_equipment_value = RetailCall_080c7ea4((u32)target_unit, 19);

            if (type_selector == 1 && ReadHalfword(record, 18) != 0 &&
                (u8)RetailCall_08130654(ReadHalfword(record, 18)) != 0 &&
                ReadHalfword(record, 16) != 0 &&
                RetailCall_080ccd50(ReadHalfword(record, 16), 3) != 0) {
                WriteHalfword(record, 6,
                              (u16)(ReadHalfword(record, 6) - (s16)slot_value));
            }

            if (current_nested_flag != 0 &&
                (ReadHalfword(row, 12) & 0x40) == 0 &&
                RetailCall_080ccd50(ReadHalfword(record, 16), 17) == 0 &&
                reaction_tag == 13 && type_selector == 1 &&
                RetailCall_080c7ea4((u32)UnitFromRow(row), 21) != 0 &&
                (s32)slot_value >= 0) {
                type_selector = 2;
                if (slot_value != 0)
                    WriteWord(row, 16, ReadWord(row, 16) | 0x80);
            }

            if (type_selector < 1 || type_selector > 8)
                goto common_effect_tail;
            if (type_selector == 1) {
                WriteHalfword(row, 12, (u16)(ReadHalfword(row, 12) | 1));
                WriteHalfword(row, 30, (u16)slot_value);
                classification = (u8)RetailCall_080a2210(
                    (u32)UnitFromRow(row), (u32)(s32)(s16)slot_value);
                MarkClassification(row, (u8)classification);
                if ((u8)RetailCall_080a8858((u32)row, 3) != 0)
                    UpdateEffectCounters(record, row);
            } else if (type_selector == 2) {
                WriteHalfword(row, 12, (u16)(ReadHalfword(row, 12) | 2));
                WriteHalfword(row, 32, (u16)slot_value);
                target_unit = UnitFromRow(row);
                amount_word = (u32)ReadHalfword(target_unit, 28) -
                              (s32)(s16)slot_value;
                if ((s32)amount_word < 0)
                    amount_word = 0;
                amount_halfword = ReadHalfword(target_unit, 30);
                if (amount_word > amount_halfword)
                    amount_word = amount_halfword;
                WriteHalfword(target_unit, 28, (u16)amount_word);
            } else if (type_selector == 3) {
                if (slot_value != 0 && (s32)slot_value <= 1)
                    slot_value = 2;
                first_split = slot_value;
                if (slot_value != 0) {
                    random_halfword = (s16)RetailCall_08002804();
                    first_split = RetailCall_08142950(
                        (u32)(s32)(s16)random_halfword, slot_value);
                    if ((s32)first_split <= 1)
                        first_split = 1;
                } else {
                    first_split = 0;
                }
                WriteHalfword(row, 12, (u16)(ReadHalfword(row, 12) | 3));
                WriteHalfword(row, 30, (u16)first_split);
                WriteHalfword(row, 32, (u16)(slot_value - first_split));
                classification = (u8)RetailCall_080a2210(
                    (u32)UnitFromRow(row), (u32)(s32)(s16)first_split);
                MarkClassification(row, (u8)classification);
                if ((u8)RetailCall_080a8858((u32)row, 3) != 0)
                    UpdateEffectCounters(record, row);
                target_unit = UnitFromRow(row);
                amount_word = (u32)ReadHalfword(target_unit, 28) -
                              (s32)(s16)ReadHalfword(row, 32);
                if ((s32)amount_word < 0)
                    amount_word = 0;
                amount_halfword = ReadHalfword(target_unit, 30);
                if (amount_word > amount_halfword)
                    amount_word = amount_halfword;
                WriteHalfword(target_unit, 28, (u16)amount_word);
            } else if (type_selector == 4) {
                WriteHalfword(row, 12, (u16)(ReadHalfword(row, 12) | 4));
                target_unit = UnitFromRow(row);
                amount_word = (u32)ReadHalfword(target_unit, 214) - slot_value;
                if ((s32)amount_word < 0)
                    amount_word = 0;
                WriteHalfword(target_unit, 214, (u16)amount_word);
                WriteHalfword(row, 34, (u16)slot_value);
            } else if (type_selector == 6) {
                if (slot_value == 0)
                    goto pass_complete;
                WriteHalfword(row, 12, (u16)(ReadHalfword(row, 12) | 8));
                WriteHalfword(row, 36, (u16)slot_value);
            } else if (type_selector == 8) {
                target_unit = UnitFromRow(row);
                signed_amount = (s16)(ReadHalfword(target_unit, 24) -
                                      ReadHalfword(target_unit, 28));
                classification = (u8)RetailCall_080a2210(
                    (u32)UnitFromRow(row),
                    (u32)(s32)(s16)signed_amount);
                MarkClassification(row, (u8)classification);
                if ((u8)classification == 1 &&
                    (u8)RetailCall_080a8858((u32)row, 3) != 0)
                    UpdatePerTargetCounters(record, row);
                target_unit = UnitFromRow(row);
                amount_word = ReadHalfword(target_unit, 24);
                amount_halfword = ReadHalfword(target_unit, 30);
                if (amount_word > amount_halfword)
                    amount_word = amount_halfword;
                WriteHalfword(target_unit, 28, (u16)amount_word);
            }

common_effect_tail:
            classification = RetailCall_08133988();
            if ((s32)classification > 0)
                WriteWord(row, 16, ReadWord(row, 16) | 0x800);
            target_unit = UnitFromRow(row);
            reaction_tag = (u8)RetailCall_0812f17c((u32)target_unit);
            saved_reaction_tag = reaction_tag;
            target_unit = UnitFromRow(row);
            old_x = ReadByte(target_unit, 246);
            old_y = ReadByte(target_unit, 247);
            scratch = (u8 *)0x0200f400;
            /* 0x08142250 branches through r3 to the copied Thumb routine. */
            RetailCall_08142250((u32)scratch, (u32)(row + 20), 8,
                                ReadWord((const u8 *)0x0836d4bc, 0));
            *((volatile u16 *)(scratch + 8)) = 0;
            RetailCall_0813388c();
            RetailCall_08142250((u32)(row + 20), (u32)scratch, 8,
                                ReadWord((const u8 *)0x0836d4bc, 0));
            global_status = scratch;
            if ((ReadHalfword(global_status, 22) & 0x100) == 0) {
                WriteHalfword(row, 12, (u16)(ReadHalfword(row, 12) | 0x80));
                RetailCall_0812f39c(pass_index);
            }
            if ((ReadHalfword(global_status, 22) & 0x200) != 0)
                result_accumulator = (u8)(result_accumulator | 1);
            status_result = *((volatile u16 *)0x0200f408);
            if (status_result != 0) {
                WriteHalfword(row, 12, (u16)(ReadHalfword(row, 12) | 0x2000));
                WriteHalfword(row, 42, (u16)status_result);
                WriteHalfword(row, 40, (u16)status_result);
            }

            state_before = ReadHalfword((const u8 *)0x0200f3f0, 38);
            if ((state_before & 8) != 0) {
                WriteHalfword(row, 12, (u16)(ReadHalfword(row, 12) | 0x400));
                WriteHalfword(record, 4, (u16)(ReadHalfword(record, 4) | 0x100));
                target_unit = UnitFromRow(row);
                coordinate_x = (s8)ReadByte(target_unit, 246);
                coordinate_y = (s8)ReadByte(target_unit, 247);
                result = RetailCall_081302f8(
                    (u32)target_unit,
                    (u32)(s32)(s8)old_x, (u32)(s32)(s8)old_y,
                    (u32)coordinate_x, (u32)coordinate_y);
                WriteHalfword(row, 28, (u16)result);
                target_unit = UnitFromRow(row);
                delta_x = (s8)(u8)(ReadByte(target_unit, 246) - old_x);
                delta_y = (s8)(u8)(ReadByte(target_unit, 247) - old_y);
                direction = (u8)RetailCall_0809d6bc((u32)delta_x, (u32)delta_y);
                target_unit = UnitFromRow(row);
                post_status_x = ReadByte(target_unit, 246);
                post_status_y = ReadByte(target_unit, 247);
                WriteByte(target_unit, 246, old_x);
                WriteByte(target_unit, 247, old_y);
                result = RetailCall_0809d86c((u32)RowUnitContext(row), direction,
                                             (u32)(s32)(s16)ReadHalfword(row, 28));
                WriteWord(row, 4, result);
                target_unit = UnitFromRow(row);
                WriteByte(target_unit, 246, post_status_x);
                WriteByte(target_unit, 247, post_status_y);

                MarkAmountClassification(row, (s16)ReadHalfword(row, 28));
                if ((u8)RetailCall_080a8858((u32)row, 3) != 0)
                    UpdatePerTargetCounters(record, row);
            }

            /* These flags are consumed after movement, which can mutate the status word. */
            late_status = ReadHalfword((const u8 *)0x0200f3f0, 38);
            if ((late_status & 0x20) != 0)
                WriteWord(row, 16, ReadWord(row, 16) | 0x4000);
            if ((late_status & 0x40) != 0) {
                target_flags = ReadWord(row, 16) | 0x0800;
                WriteWord(row, 16, target_flags);
                target_unit = UnitFromRow(row);
                if (ReadHalfword(record, 16) == 91)
                    SaturateUnitCounter(target_unit, 244);
                else if (ReadHalfword(record, 16) == 181)
                    SaturateUnitCounter(target_unit, 245);
                else
                    SaturateUnitCounter(target_unit, 243);
            } else {
                target_unit = UnitFromRow(row);
                current_unit_property = RetailCall_080c7ea4((u32)target_unit, 19);
                if (current_unit_property != previous_equipment_value &&
                    RetailCall_080c7ea4((u32)UnitFromRow(row), 19) == 0) {
                    target_flags = ReadWord(row, 16) | 0x2000;
                    if ((u8)saved_reaction_tag != 0)
                        target_flags |= 0x1000;
                    WriteWord(row, 16, target_flags);
                    RetailCall_08099bac((u32)RowUnitContext(row));
                }
            }
            goto pass_complete;

pass_complete:
        ;
        }

row_advance:
        /* The three effect passes are row-major; this advances exactly one row. */
        target_unit = UnitFromRow(row);
        if ((u8)RetailCall_080a8858((u32)row, 3) != 0)
            RetailCall_080a215c(ReadWord(record, 0), (u32)RowUnitContext(row));
        if ((ReadHalfword(record, row_slot + 44) & 0x80) == 0)
            RetailCall_08134170((u32)UnitFromContext((u8 *)ReadWord(record, 0)),
                                (u32)UnitFromRow(row));
    }
    return (u8)result_accumulator;
}
