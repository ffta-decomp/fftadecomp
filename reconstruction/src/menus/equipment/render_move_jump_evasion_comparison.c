#include "abi/upstream/shubshub/headers-bad4d0d19d61/ffta.h" /* Imported from https://github.com/shubshub/fftadecomp; commit e1149cf7e771448e8d531abeded13923916237fc; src/08075FA8.c; SHA256 4eec61c6f5fe82167feffecb8206f2585057ceaa60bb46dd798239c9d3cd7f1e; upstream contributors; original notices retained; no additional license grant inferred. */
#include "menus/equipment/stat_access.h"

typedef struct {
    u8 unknown_00[0x18];
    u16 *first_plane;
    u16 *second_plane;
    u8 unknown_20[8];
    u8 stride;
    u8 unknown_29[0x23];
} TileRenderer;

typedef struct {
    u8 unknown_0000[0x1cec];
    s16 display_base_move;
    s16 display_base_jump;
    s16 display_base_evasion;
    s16 comparison_base_move;
    s16 comparison_base_jump;
    s16 comparison_base_evasion;
} ComparisonState;

extern TileRenderer data_030009E0[];
extern ComparisonState *data_03002818;
extern void RefreshEquipmentMovementCache(void *object);
extern u16 *func_0808B8E4(u32 index, u32 plane, s32 x, s32 y);
extern void func_080899AC(u32 address, u16 stride, u16 base, u16 value,
                          u16 digits, u16 alignment, u16 attributes);
extern s32 ReadDisplayedMove(void *object);
extern s32 ReadDisplayedJump(void *object);
extern s32 ReadDisplayedEvasion(void *object);

/* 0x08075FA8..0x0807614C: 420 bytes, 173 instructions.
 * comparison_base_move, comparison_base_jump and comparison_base_evasion are the halfwords func_08080DB4
 * (src/unknown/08080db4.c) stores from the same three functions called here.
 * Display bases at +0x1CEC..+0x1CF0 are written by src/engine/08075620.c
 * from those same move/jump/evasion getters. */
void RenderEquipmentMoveJumpEvasionComparison(void *object, s32 neutral) __asm__("func_08075FA8");

void RenderEquipmentMoveJumpEvasionComparison(void *object, s32 neutral)
{
    s16 change;
    u16 tile;

    RefreshEquipmentMovementCache(object);

    change = ReadDisplayedMove(object) - data_03002818->comparison_base_move;
    if (neutral)
        tile = 0xd000;
    else if (change < 0)
        tile = 0xa000;
    else if (change > 0)
        tile = 0x8000;
    else
        tile = 0xd000;
    func_080899AC((u32)func_0808B8E4(3, 1, 6, 1), data_030009E0[3].stride, 100,
                  change + data_03002818->display_base_move, 1, 0, tile);

    change = ReadDisplayedJump(object) - data_03002818->comparison_base_jump;
    if (neutral)
        tile = 0xd000;
    else if (change < 0)
        tile = 0xa000;
    else if (change > 0)
        tile = 0x8000;
    else
        tile = 0xd000;
    func_080899AC((u32)func_0808B8E4(0, 1, 6, 9), 0x20, 120,
                  change + data_03002818->display_base_jump, 1, 0, tile);

    change = ReadDisplayedEvasion(object) - data_03002818->comparison_base_evasion;
    if (neutral)
        tile = 0xd000;
    else if (change < 0)
        tile = 0xa000;
    else if (change > 0)
        tile = 0x8000;
    else
        tile = 0xd000;
    func_080899AC((u32)func_0808B8E4(3, 1, 12, 2), data_030009E0[3].stride, 120,
                  change + data_03002818->display_base_evasion, 3, 0, tile);
}
