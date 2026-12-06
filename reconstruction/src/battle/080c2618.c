/* Method-local interface declarations from the frozen build. */
#include "ffta/unsigned_types.h"


extern u32 SummarizeBattleActionEffects(u32 first_unit, u32 second_unit,
                             u32 first_value, u32 second_value,
                             u32 output_04, u32 output_0c,
                             u32 output_0e, u32 output_11,
                             u32 third_value) __asm__("BuildRecordFields");
extern u32 GetBattleCandidateChance(u32 unit, u32 first_value) __asm__("ReadRecordByte16");
extern u32 GetContentConsumerContext(void) __asm__("GetCurrentContentContext");
extern u32 FindContentEntryWithUnitFlag12(u32 content_context) __asm__("FindContentRecord");
extern u32 CanBattleUnitTakeTurn(u32 unit) __asm__("TestContentRecord");
extern u32 UnitStateE8HasBit7(u32 unit);
extern u32 UnitField27HasBit14(u32 unit) __asm__("TestUnitState");
extern u32 FindMatchingSelectionRuleIndex(u32 first_unit, u32 second_unit,
                           u32 first_value, u32 zero) __asm__("TestInteraction");

/* The result keeps the original three halfword kind outputs and two scalar
 * halfword outputs; the helper receives their actual record addresses. */
struct InteractionUnitView { u8 unknown_00[248]; u8 component_f8; };
struct InteractionActorView { struct InteractionUnitView *unit; };
struct UnitInteractionRecord {
    u16 first_value;
    u16 second_value;
    u16 kinds[3];
    u16 summary_result;
    u16 total;
    u16 raw;
    u8 candidate_chance;
    u8 flags;
};

typedef char InteractionUnitComponentOffset[
    ((u32)&((struct InteractionUnitView *)0)->component_f8 == 248) ? 1 : -1];
typedef char InteractionRecordFlagsOffset[
    ((u32)&((struct UnitInteractionRecord *)0)->flags == 17) ? 1 : -1];
/* Only the first 18 bytes are observed here; no total allocation is claimed. */
typedef char InteractionRecordObservedExtent[
    ((u32)&((struct UnitInteractionRecord *)0)->flags + 1 == 18) ? 1 : -1];

void BuildUnitInteractionRecord(struct UnitInteractionRecord *output,
                             struct InteractionActorView *first_context,
                             struct InteractionActorView *second_context,
                             u32 first_arg, u32 second_arg, u32 third_arg)
{
    u16 first_value = (u16)first_arg;
    u16 second_value = (u16)second_arg;
    u16 third_value = (u16)third_arg;
    u8 saved_unit_byte;
    u32 result;
    u32 content_context;
    u32 content_record;

    output->first_value = first_value;
    output->second_value = second_value;
    saved_unit_byte = first_context->unit->component_f8;
    first_context->unit->component_f8 = second_context->unit->component_f8;

    result = SummarizeBattleActionEffects((u32)first_context->unit,
                               (u32)second_context->unit,
                               first_value, second_value,
                               (u32)&output->kinds[0], (u32)&output->total,
                               (u32)&output->raw, (u32)&output->flags,
                               third_value);
    output->summary_result = (u8)result;
    first_context->unit->component_f8 = saved_unit_byte;
    if (output->summary_result == 0)
        return;

    output->candidate_chance = (u8)GetBattleCandidateChance((u32)first_context->unit, first_value);
    content_context = GetContentConsumerContext();
    content_record = FindContentEntryWithUnitFlag12(content_context);
    if (content_record == 0)
        return;
    if ((u8)CanBattleUnitTakeTurn((u32)((struct InteractionActorView *)content_record)->unit) == 0)
        return;
    if ((u8)UnitStateE8HasBit7((u32)first_context->unit) != 0)
        return;
    if ((u8)UnitField27HasBit14((u32)first_context->unit) != 0)
        return;
    if ((u8)FindMatchingSelectionRuleIndex((u32)first_context->unit,
                            (u32)second_context->unit, first_value, 0) != 0)
        output->flags |= 2;
}
