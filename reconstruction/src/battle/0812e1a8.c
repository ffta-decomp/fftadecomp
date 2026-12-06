#include "abi/upstream/shubshub/headers-bad4d0d19d61/ffta.h" /* Imported from https://github.com/shubshub/fftadecomp; commit e1149cf7e771448e8d531abeded13923916237fc; src/0812E1A8.c; SHA256 ce6cacdb4dda8b037bc84b15bced986b6dda1e3c946b1ffe6aea56d85e3be68b; upstream contributors; original notices retained; no additional license grant inferred. */

extern u8 ReadMapCellPrimaryByte(u8 column, u8 row) __asm__("func_0801CC18");
extern s32 ReadBoundedAbilityRuleValue(const void *unit, const void *unused, u32 options) __asm__("func_0812E130");
extern u8 ReadAbilitySlotCRangeLimit(const void *selection) __asm__("func_0812E3B0");
extern u8 SelectUnitItemCategory(void *unit, u16 entry) __asm__("func_0812EE98");
extern u8 SelectUnitItemProperty5(void *unit, u16 entry) __asm__("func_0812EED0");
extern s32 abs(s32 value);

/* Complete target: 0x0812E1A8..0x0812E366, 446 bytes, 216 instructions.
 *
 * abs is the compiler builtin: the ROM has it expanded in line at every use.
 * The ROM evaluates the distance between the two positions afresh at each of
 * the five tests below (twice in the equipment_category 15 block), so it is written out at
 * each one instead of being held in a local.
 */
s32 EvaluateBattleTargetGeometry(void *unit, u8 from_x, u8 from_y, u8 to_x, u8 to_y,
                                 u16 item, u8 flags) __asm__("func_0812E1A8");
s32 EvaluateBattleTargetGeometry(void *unit, u8 from_x, u8 from_y, u8 to_x, u8 to_y,
                                 u16 item, u8 flags)
{
    u8 from_height = ReadMapCellPrimaryByte(from_x, from_y);
    s32 height_delta = ReadMapCellPrimaryByte(to_x, to_y) - from_height;
    u8 equipment_category;

    if (flags & 8)
    {
        if (!ReadBoundedAbilityRuleValue(unit, 0, 4))
            return 0;
        if (abs(to_x - from_x) + abs(to_y - from_y) <= ReadAbilitySlotCRangeLimit(unit))
            return 1;
        return 0;
    }
    if (flags & 2)
        return -1;

    equipment_category = SelectUnitItemCategory(unit, item);
    if (equipment_category == 15)
    {
        if (abs(to_x - from_x) + abs(to_y - from_y) <= 1)
        {
            if (height_delta >= -4 && height_delta <= 3)
                return 1;
        }
        else if (abs(to_x - from_x) + abs(to_y - from_y) <= 2)
        {
            s32 middle_x;
            s32 middle_y;
            s32 middle_delta;

            if (from_x != to_x && from_y != to_y)
                return 0;

            if (from_x == to_x)
            {
                middle_x = from_x;
                middle_y = (to_y + from_y) / 2;
            }
            else
            {
                middle_x = (to_x + from_x) / 2;
                middle_y = to_y;
            }

            middle_delta = ReadMapCellPrimaryByte(middle_x, middle_y) - from_height;
            if (middle_delta < 0)
            {
                if (height_delta >= -3 && height_delta <= 2)
                    return 1;
            }
            else if (middle_delta < 1)
            {
                if (height_delta >= -2 && height_delta <= 2)
                    return 1;
            }
            else if (middle_delta < 2)
            {
                if (height_delta >= -1 && height_delta <= 2)
                    return 1;
            }
            else if (middle_delta < 3)
            {
                if (height_delta >= 1 && height_delta <= 2)
                    return 1;
            }
            else if (middle_delta < 4)
            {
                if (height_delta == 2)
                    return 1;
            }
        }
        return 0;
    }
    if (equipment_category == 19 || equipment_category == 14 || equipment_category == 13)
    {
        if (abs(to_x - from_x) + abs(to_y - from_y)
            <= SelectUnitItemProperty5(unit, item))
            return 1;
        return 0;
    }
    if (abs(to_x - from_x) + abs(to_y - from_y) <= 1)
    {
        if (height_delta >= -3 && height_delta <= 2)
            return 1;
    }
    return 0;
}
