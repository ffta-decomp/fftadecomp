/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/0812D398.c
 * Original SHA-256: 48a2d1fb40b65a5df7a46ec03eee786da21dcef51cd3b98904b11e7faecc3f94
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
#include "abi/upstream/shubshub/ffta.h"

/* Target: [0x0812D398, 0x0812D424), 140 bytes. */
typedef struct {
    u8 unknown_00[0x28];
    u16 flags;
} Unit;

extern u32 GetUnitProperty(void *unit, u32 selector) __asm__("func_080C92F0");
extern s32 ReadUnitField(const void *unit, u32 selector) __asm__("func_080C7EA4");

enum HpThresholdRuleField {
    HP_THRESHOLD_CURRENT_HP = 19,
    HP_THRESHOLD_MAX_HP = 20
};

s32 CalculateTargetHpThresholdDeficitPercent(Unit *source, Unit *target,
                                            s32 mode_value) __asm__("func_0812D398");
s32 CalculateTargetHpThresholdDeficitPercent(Unit *source, Unit *target, s32 mode_value)
{
    s32 threshold_percent;
    s32 threshold_hp;
    s32 value;

    value = GetUnitProperty(target, 0x16);
    if ((value & 0x80) || (target->flags & 0x6000) || mode_value <= 1)
        return 0;
    threshold_percent = ReadUnitField(source, 0x3C) * 10 + (50 - ReadUnitField(source, 0x39));
    if (threshold_percent <= 0)
        threshold_percent = 1;
    threshold_hp = (u32)(ReadUnitField(target, HP_THRESHOLD_MAX_HP) * threshold_percent) / 100;
    value = 100 - (threshold_hp - ReadUnitField(target, HP_THRESHOLD_CURRENT_HP)) * 100 / threshold_hp;
    if (value < 0)
        value = 0;
    if (value > 100)
        value = 100;
    return 100 - value;
}
