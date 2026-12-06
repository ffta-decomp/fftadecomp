#include "abi/upstream/shubshub/headers-6765b013491ac075-raw/ffta.h" /* Source reuse: shubshub/fftadecomp a36df49823c136dff16ff4dca748caa6d83a113d, Parked/080BAB90/080BAB90.c; original notices retained, no additional license grant. */

// Complete [0x080BAB90, 0x080BACF0): 352 bytes, 176 instructions.

enum { BATTLE_GROUP_COLLECTION_CAPACITY = 13, BATTLE_GROUP_HISTORY_CAPACITY = 34 };

typedef struct {
    u8 unknown_00[0x30];
} BattleGroupUnitSource;

typedef struct {
    u16 count;
    u8 unknown_02[2];
    BattleGroupUnitSource *sources;
    u8 unknown_08[0x19];
    u8 source_index;
    u8 unknown_22[6];
} BattleActorGroupDefinition;

typedef struct {
    u8 unknown_00[4];
    u8 active;
    u8 unknown_05[0x23];
    u16 flags;
    u8 unknown_2A[0xCC];
    u8 x;
    u8 y;
    u8 field_f8;
    u8 unknown_f9[0x0F];
} BattleGroupUnitView;

typedef struct {
    u8 unknown_00[0x30];
    u32 flags;
} BattleGroupActorView;

typedef struct {
    void *record;
} BattleGroupUnitReference;

typedef struct {
    void *context;
    BattleActorGroupDefinition *group;
    void *object;
    u16 id;
    u8 unknown_0E[0xE];
    u16 current;
    u16 count;
    u16 history[BATTLE_GROUP_HISTORY_CAPACITY];
} BattleGroupActorSelectionState;

typedef void (*BufferInitializer)(void *destination, u32 size);

extern const BufferInitializer gBattleGroupStateClearCallbacks[] __asm__("g_callbacks_0836D4B8");
extern BattleActorGroupDefinition gBattleActorGroupDefinitions[] __asm__("data_0854CD54");
extern BattleGroupUnitView gBattleGroupUnitSlots[] __asm__("data_02002FC4");
extern BattleActorGroupDefinition gBattleGroupSourceDefinition __asm__("data_0854D1DC");
extern s32 CollectBattleUnitRecordAddresses(void *context, BattleGroupUnitReference **entries) __asm__("func_08099CDC");
extern u8 UnitField27HasBit12(const void *record) __asm__("func_080C8298");
extern u8 GroupSourceIndexIsNonzero(u16 index) __asm__("func_080BC7AC");
extern void InitializeUnitFromSource(BattleGroupUnitView *unit, BattleGroupUnitSource *source, u8 mode) __asm__("func_080C9644");
extern u8 ReadContentValue0(void) __asm__("func_080C84F4");
extern u8 ReadContentValue1(void) __asm__("func_080C8530");
extern BattleGroupActorView *FindOrCreateBattleActor(void *context, BattleGroupUnitView *unit) __asm__("func_08092440");

void InitializeBattleGroupActorSelectionState(BattleGroupActorSelectionState *state, void *context, u16 id) __asm__("func_080BAB90");
void InitializeBattleGroupActorSelectionState(BattleGroupActorSelectionState *state, void *context, u16 id)
{
    BattleGroupUnitReference *entries[BATTLE_GROUP_COLLECTION_CAPACITY];
    s32 found;
    s32 count;
    s32 i;

    gBattleGroupStateClearCallbacks[0](state, sizeof(*state));
    state->context = context;
    state->id = id;
    state->group = &gBattleActorGroupDefinitions[id];
    found = 0;
    count = CollectBattleUnitRecordAddresses(context, entries);
    for (i = 0; i < count; i++) {
        if (UnitField27HasBit12(entries[i]->record)) {
            found = 1;
            state->object = entries[i];
            break;
        }
    }
    if (found) {
        state->current = 8;
        state->history[state->count++] = state->current;
        state->current = 4;
        state->history[state->count++] = state->current;
        state->current = 0;
    } else if (!GroupSourceIndexIsNonzero(id)) {
        state->current = 8;
        state->history[state->count++] = state->current;
        state->current = 6;
    } else {
        BattleGroupUnitSource *source =
            &gBattleGroupSourceDefinition.sources[state->group->source_index - 1];
        BattleGroupUnitView *unit = gBattleGroupUnitSlots;
        BattleGroupActorView *object;

        while (unit->active != 0)
            unit++;
        InitializeUnitFromSource(unit, source, 0);
        unit->flags |= 0x1000;
        unit->field_f8 = 0;
        unit->x = ReadContentValue0();
        unit->y = ReadContentValue1();
        object = FindOrCreateBattleActor(state->context, unit);
        state->object = object;
        object->flags |= 5;
        state->current = 2;
        state->history[state->count++] = state->current;
        state->current = 0;
    }
}
