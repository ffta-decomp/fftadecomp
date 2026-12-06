#include "abi/upstream/shubshub/headers-bad4d0d19d61/ffta.h" /* Imported from https://github.com/shubshub/fftadecomp; commit e1149cf7e771448e8d531abeded13923916237fc; src/080A7A80.c; SHA256 50e6a2adf8225ebe0c8669ce3e9b0c3c742bd7d8db88a1a84438461f5b4c8d5d; upstream contributors; original notices retained; no additional license grant inferred. */

/* 0x080A7A80..0x080A7C9C: 540 bytes, 252 instructions, including both
 * literal words (0x000026BD at 0x080A7AF0, gBattleOutcomeLookupWords at 0x080A7C98). */
enum { OUTCOME_GROUP_STORAGE = 14, OUTCOME_TARGET_STORAGE = 15, OUTCOME_OUTPUT_STORAGE = 16 };

typedef struct {
    u8 unknown_00[6];
    u8 race;
    u8 unknown_07[0x39];
    u8 ability_states[0xB6];
} BattleOutcomeUnitView;

typedef struct {
    BattleOutcomeUnitView *unit;
} BattleOutcomeActorView;

typedef struct {
    BattleOutcomeActorView *object;
    u8 unknown_04[8];
    u16 flags;
    u16 kind;
    u8 unknown_10[0x1C];
} BattleOutcomeTargetEntry;

typedef struct {
    BattleOutcomeActorView *object;
    u8 unknown_04[0xC];
    u16 ability_id;
    u8 unknown_12[0xE];
    BattleOutcomeTargetEntry children[OUTCOME_TARGET_STORAGE];
    u8 unknown_2B4[0xC];
    u8 child_count;
    u8 unknown_2C1[3];
} BattleOutcomeSourceGroup;

typedef struct {
    BattleOutcomeSourceGroup groups[OUTCOME_GROUP_STORAGE];
    u8 unknown_26B8[5];
    u8 count;
} BattleOutcomeSourceList;

typedef struct {
    BattleOutcomeActorView *object;
    u16 kind;
    u16 amount;
    u32 data;
} BattleOutcomeEntry;

typedef struct {
    BattleOutcomeEntry entries[OUTCOME_OUTPUT_STORAGE];
    u8 unknown_C0;
    u8 count;
} BattleOutcomeEntryList;

typedef struct {
    u8 unknown_00[7];
    u8 required_points;
} BattleOutcomeAbilityRequirement;

extern const u32 gBattleOutcomeLookupWords[] __asm__("g_table_08526680");

extern u8 BuildBattleOutcomeEntry(BattleOutcomeEntry *result, BattleOutcomeSourceGroup *source, BattleOutcomeTargetEntry *target, u8 mode) __asm__("func_080A780C");
extern u32 GetAbilityProperty(u16 index, u8 selector) __asm__("func_080CCD50");
extern u8 UnitField19IsZero(const void *object) __asm__("func_080C8280");
extern u8 ReadAbilitySlotBValue(BattleOutcomeUnitView *unit) __asm__("func_080CD50C");
extern u8 UnitField27HasBit15(void *data) __asm__("func_080C8240");
extern u16 FindUnitAbilityValueIndex(const BattleOutcomeUnitView *object, u16 key) __asm__("func_081340F8");
extern const BattleOutcomeAbilityRequirement *GetAbilityListEntry(u8 race, u8 ability) __asm__("func_080CD480");
extern u32 MapUnitKindToEffectCode(const void *object) __asm__("func_0812EDF0");
extern s32 GetItemProperty(u16 entry, u8 selector) __asm__("func_080CA7A4");

/* An inlined copy of func_080A880C (src/080A880C.c). */
static inline void *GetBattleOutcomeSource(void *record)
{
    return record;
}

/* An inlined copy of func_080A8810 (src/080A8810.c). */
static inline BattleOutcomeTargetEntry *GetBattleOutcomeTargetEntry(BattleOutcomeSourceGroup *group, s32 index)
{
    if (group->child_count < index)
        return 0;
    return &group->children[index];
}

void AppendBattleOutcomeEntries(BattleOutcomeSourceList *source, BattleOutcomeEntryList *output) __asm__("func_080A7A80");
void AppendBattleOutcomeEntries(BattleOutcomeSourceList *source, BattleOutcomeEntryList *output)
{
    s32 group_count = source->count;
    s32 group_index;
    s32 child_count;
    s32 child_index;

    for (group_index = 0; group_index < group_count; ++group_index) {
        BattleOutcomeSourceGroup *group = &source->groups[group_index];
        BattleOutcomeSourceGroup *record = GetBattleOutcomeSource(group);

        if (record->ability_id == 0x146 || record->ability_id == 0x15A) {
            if (BuildBattleOutcomeEntry(&output->entries[output->count], record, 0, 0))
                ++output->count;
            continue;
        }

        child_count = group->child_count;
        for (child_index = 0; child_index < child_count; ++child_index) {
            BattleOutcomeTargetEntry *child = GetBattleOutcomeTargetEntry(group, child_index);

            if (child->kind == 6) {
                if (BuildBattleOutcomeEntry(&output->entries[output->count], record, child, 2))
                    ++output->count;
            }

            if (child->flags & 0x80) {
                BattleOutcomeEntry *entry;

                if (GetAbilityProperty(record->ability_id, 0x16)) {
                    u8 state = UnitField19IsZero(child->object->unit);
                    u8 category = ReadAbilitySlotBValue(child->object->unit);

                    if (state == 0 && category == 12 &&
                        UnitField27HasBit15(record->object->unit) !=
                        UnitField27HasBit15(child->object->unit)) {
                        u16 ability = FindUnitAbilityValueIndex(child->object->unit, record->ability_id);
                        u8 points = child->object->unit->ability_states[ability] & 0x7F;

                        if (points < GetAbilityListEntry(child->object->unit->race,
                                                   (u8)ability)->required_points) {
                            child->object->unit->ability_states[ability] = 0xE4;
                            if (BuildBattleOutcomeEntry(&output->entries[output->count],
                                               record, child, 1))
                                ++output->count;
                        }
                    }
                }

                entry = &output->entries[output->count];
                if (BuildBattleOutcomeEntry(entry, record, child, 0)) {
                    ++output->count;
                    if (entry->kind == 10) {
                        u16 identifier;

                        entry = &output->entries[output->count];
                        identifier = MapUnitKindToEffectCode(child->object->unit);
                        entry->kind = 0x2A;
                        entry->object = 0;
                        entry->amount = 0;
                        entry->data = gBattleOutcomeLookupWords[GetItemProperty(identifier, 0)];
                        ++output->count;
                    }
                }
            }
        }
    }
}
