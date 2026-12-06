/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/0812EA44.c
 * Original SHA-256: 28ec2e00e143811e3e49488759c8fa8dd1ad7e588acbb582c7ee794cd2ce8cda
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
#include "abi/upstream/shubshub/ffta.h"

/* 0x0812EA44..0x0812EACA: 134 bytes, 63 reachable instructions. */
typedef struct {
    u8 unknown_00[0xF6];
    u8 x;
    u8 y;
    u8 unknown_F8[5];
    u8 terrain_movement_mode;
} Unit;

extern u16 GetEligibleUnitReactionRule(const Unit *) __asm__("func_0812E6A4");
extern u8 IsBattleGridCellPopulated(u8, u8) __asm__("func_0801CC7C");
extern u32 ReadBattleGridCellHighByte(u8, u8) __asm__("func_0801CD08");
extern u8 CanApplyBattleReaction(const Unit *, const Unit *, u16, u16) __asm__("func_0812E6E0");

static inline u8 IsReactionUnitGridPositionEligible(const Unit *unit)
{
    u32 x = unit->x;
    u32 y = unit->y;

    if (!IsBattleGridCellPopulated(x, y) ||
        (unit->terrain_movement_mode == 2 && (ReadBattleGridCellHighByte(x, y) & 2)))
        return 0;
    else
        return 1;
}

u16 GetApplicableTargetReactionRule(const Unit *source, const Unit *target,
                                    u16 action_id) __asm__("func_0812EA44");
u16 GetApplicableTargetReactionRule(const Unit *source, const Unit *target, u16 action_id)
{
    u16 reaction_rule_id = GetEligibleUnitReactionRule(target);

    if (reaction_rule_id && IsReactionUnitGridPositionEligible(target) &&
        CanApplyBattleReaction(source, target, action_id, reaction_rule_id))
        return reaction_rule_id;
    return 0;
}
