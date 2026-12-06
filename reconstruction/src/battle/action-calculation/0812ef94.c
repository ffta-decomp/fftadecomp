/* Method-local interface declarations from the frozen build. */
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
struct PositionedTargetRuleUnitView { u8 prefix[246]; s8 components[3]; };
extern int ComputePositionedAvoidanceComplement(struct PositionedTargetRuleUnitView *source, struct PositionedTargetRuleUnitView *target, u16 item_id, int sourceFirst, int sourceSecond, int targetFirst, int targetSecond, int targetThird, u8 mode, u8 option) __asm__("CoreRegion_0012C7F4");
extern u8 UnitStateEAHasBit1(struct PositionedTargetRuleUnitView *unit);


/* Components are signed bytes; their spatial interpretation remains tentative. */
int CalculateTargetComponentRule(struct PositionedTargetRuleUnitView *source, struct PositionedTargetRuleUnitView *target, u16 item_id, u8 mode, u8 option)
{
    int sourceFirst = source->components[0];
    int result = ComputePositionedAvoidanceComplement(source, target, item_id, sourceFirst,
        source->components[1], target->components[0], target->components[1],
        target->components[2], mode, option);
    if (result != 0 && UnitStateEAHasBit1(target))
        result = 100;
    return result;
}
