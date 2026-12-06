/* Source reuse: shubshub/fftadecomp aac1e1343862fc1cfc96148120ca2c6e1336334b, src/080C01D0.c.
 * No independent-authorship claim or additional license grant; original notices retained. */
#include "abi/upstream/shubshub/headers-abf21d825bd8-aac1e134/battle_position_search.h"

typedef void (*Clear)(void *, u32);
extern Clear const g_callbacks_0836D4B8[];
extern void *func_08022840(u32 size);
struct SceneObject08099544;
extern struct SceneObject08099544 *FindContentEntryWithUnitFlag12(struct ObjectContext08099544 *context) __asm__("func_08099544");
extern u8 IsUnitStateE8Bit7Set(Unit *unit) __asm__("func_080CD944");
extern u32 GetAbilityProperty(u16 action, u8 field) __asm__("func_080CCD50");
extern s32 CollectBattleUnitEquipmentItems(const void *unit, u16 *items) __asm__("func_0812F0D8");
extern u8 SelectUnitItemCategory(void *unit, u16 item) __asm__("func_0812EE98");
enum PositionSearchInputFlag {
    POSITION_SEARCH_USES_EQUIPMENT = 1,
    POSITION_SEARCH_ALTERNATE_INPUT = 4
};

extern u32 AdvanceRankedBattlePositionSearch(PositionSearch *, void *)
    __asm__("func_080BEF28");

/* Complete [0x080C01D0, 0x080C034C), 380 bytes. */
PositionEvaluator InitializeBattlePositionSearchAndSelectEvaluator(
    PositionSearch *state, BattleUnit *source, BattleUnit *target,
    void *group, void *other_group, BattleAction *selection,
    u8 side, u8 *map, u8 alternate) __asm__("func_080C01D0");
PositionEvaluator InitializeBattlePositionSearchAndSelectEvaluator(
    PositionSearch *state, BattleUnit *source, BattleUnit *target,
    void *group, void *other_group, BattleAction *selection,
    u8 side, u8 *map, u8 alternate)
{
    u16 items[2];
    s32 uses_equipment;

    g_callbacks_0836D4B8[0](state, sizeof(*state));
    state->actor = source;
    state->target = target;
    state->action = selection->action;
    state->unit_value = selection->parameter;
    state->selection = selection;
    state->map = map;
    state->group = group;
    state->other_group = other_group;
    state->side = side;
    state->positions = func_08022840(1024);
    state->small_buffer = func_08022840(256);
    if (alternate)
        state->flags |= POSITION_SEARCH_ALTERNATE_INPUT;
    if (FindContentEntryWithUnitFlag12(source->collection) && !IsUnitStateE8Bit7Set(&source->unit->flag_record))
        state->flags |= 2;

    uses_equipment = 0;
    if (state->action) {
        if (state->action == 0x109)
            return func_080BF5A4;
        if (GetAbilityProperty(state->action, 4) & 0x80)
            uses_equipment = 1;
        if (!uses_equipment)
            goto ability;
    }
    state->flags |= POSITION_SEARCH_USES_EQUIPMENT;
    CollectBattleUnitEquipmentItems(source->unit, items);
    switch (SelectUnitItemCategory(source->unit, items[0])) {
    case 13:
    case 14:
    case 19:
        return func_080BF7C4;
    default:
        return func_080BFDB0;
    }
ability:
    switch (GetAbilityProperty(state->action, 6)) {
    case 4:
    case 6:
    case 7:
        return func_080BFDB0;
    }
    if (GetAbilityProperty(state->action, 4) & 0x40)
        return func_080BFDB0;
    if (source == target)
        return func_080BEAC8;
    return AdvanceRankedBattlePositionSearch;
}
