#include "abi/upstream/shubshub/headers-bad4d0d19d61/ffta.h" /* Imported from https://github.com/shubshub/fftadecomp; commit e1149cf7e771448e8d531abeded13923916237fc; src/080B4DE8.c; SHA256 37bf9ef00334ebeda385aa9559765829634444550fe81c6008dd4dd5c040d2bd; upstream contributors; original notices retained; no additional license grant inferred. */

/* CollectEligibleBattleTargetEntries: complete target [0x080B4DE8, 0x080B4FF8), 528 bytes,
 * 255 instructions.
 * Fills the selection with the items standing on a list of points: looked up
 * in source->world and kept only when TestBattleActionTargetEligibility accepts them, or looked up
 * in world unfiltered when selected_x is 0xFF.  The item on (selected_x,
 * selected_y) becomes the selection.  When the ability is 0 or
 * GetAbilityProperty(ability, 0x10) is non-zero, the items whose UnitField27HasBit15 unit_bit15
 * differs from the source's are moved to the front and the source is swapped
 * to the end.  Ends with SelectBattleTargetAtTile on the selected tile and each item's
 * ReadActorPaletteIndex palette_indices. */

typedef struct {
    void *unit;
    u8 unknown_04[4];
    s16 x;
    u8 unknown_0A[2];
    s16 y;
    u8 unknown_0E[0x72];
    void *world;
} BattleTargetEntry;

typedef struct {
    s8 x;
    s8 y;
    u8 unknown_02[2];
} BattleTargetPoint;

typedef struct {
    void *world;
    BattleTargetEntry *items[13];
    u8 palette_indices[13];
    u8 directions[16];
    s8 selected;
    s8 count;
    u8 reset_selection;
} BattleTargetSelection;

extern BattleTargetEntry *FindBattleActorAtRecordPosition(void *world, s8 x, s8 y) __asm__("func_0809961C");
extern u8 TestBattleActionTargetEligibility(void *source, void *destination, u16 ability,
                        u16 parameter) __asm__("func_080B4C90");
extern u32 GetAbilityProperty(u16 ability, u8 selector) __asm__("func_080CCD50");
extern u8 UnitField27HasBit15(void *unit) __asm__("func_080C8240");
extern void SelectBattleTargetAtTile(BattleTargetSelection *selection, s8 x, s8 y) __asm__("func_080B4D70");
extern u8 ReadActorPaletteIndex(const BattleTargetEntry *item) __asm__("func_08099C10");

/* Moves to the front of the list the items whose unit gives
 * UnitField27HasBit15() == unit_bit15.  No out-of-line copy exists in the ROM, but the
 * call's argument binding is there: the count is read at 0x080B4EF2, before
 * the UnitField27HasBit15 call that computes the unit_bit15, and copied into the loop's
 * register at 0x080B4F0C after it. */
static inline void order_by_unit_bit15(BattleTargetEntry **items, s32 count, u8 unit_bit15)
{
    s32 last = count - 1;
    s32 outer;
    s32 inner;

    for (outer = 0; outer < last; outer++) {
        for (inner = outer + 1; inner < count; inner++) {
            if (UnitField27HasBit15(items[inner]->unit) == unit_bit15) {
                BattleTargetEntry *item = items[outer];

                items[outer] = items[inner];
                items[inner] = item;
                break;
            }
        }
    }
}

void CollectEligibleBattleTargetEntries(void *world, BattleTargetEntry *source, BattleTargetSelection *selection,
                   const BattleTargetPoint *points, s32 point_count, u16 ability,
                   u16 parameter, u8 selected_x, u8 selected_y) __asm__("func_080B4DE8");
void CollectEligibleBattleTargetEntries(void *world, BattleTargetEntry *source, BattleTargetSelection *selection,
                   const BattleTargetPoint *points, s32 point_count, u16 ability,
                   u16 parameter, u8 selected_x, u8 selected_y)
{
    s32 i;

    selection->count = 0;
    selection->world = world;
    for (i = 0; i < point_count; i++, points++) {
        BattleTargetEntry *entry;

        if (selected_x != 0xFF) {
            BattleTargetEntry *candidate =
                FindBattleActorAtRecordPosition(source->world, points->x, points->y);

            if (candidate != 0 &&
                TestBattleActionTargetEligibility(source->unit, candidate->unit, ability,
                              parameter))
                entry = candidate;
            else
                entry = 0;
        } else {
            entry = FindBattleActorAtRecordPosition(world, points->x, points->y);
        }
        if (entry != 0) {
            if ((entry->x >> 5) == selected_x && (entry->y >> 5) == selected_y)
                selection->selected = selection->count;
            selection->items[selection->count] = entry;
            selection->count++;
        }
    }
    selection->reset_selection = GetAbilityProperty(ability, 0x10);
    if (ability == 0 || GetAbilityProperty(ability, 0x10) != 0) {
        s32 source_index;

        order_by_unit_bit15(selection->items, selection->count,
                      !UnitField27HasBit15(source->unit));
        for (source_index = 0; source_index < selection->count;
             source_index++) {
            if (selection->items[source_index] == source) {
                selection->items[source_index] =
                    selection->items[selection->count - 1];
                selection->items[selection->count - 1] = source;
                break;
            }
        }
    }
    SelectBattleTargetAtTile(selection, selected_x, selected_y);
    for (i = 0; i < selection->count; i++)
        selection->palette_indices[i] = ReadActorPaletteIndex(selection->items[i]);
}
