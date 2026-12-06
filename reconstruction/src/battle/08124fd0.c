#include "abi/upstream/shubshub/headers-bad4d0d19d61/ffta.h" /* Imported from https://github.com/shubshub/fftadecomp; commit e1149cf7e771448e8d531abeded13923916237fc; src/08124FD0.c; SHA256 6cc7f76e28ae11477647668480160af981a428fad913d19e6ce61fd3b7a20028; upstream contributors; original notices retained; no additional license grant inferred. */

/* Complete [0x08124FD0, 0x081253CC): 1020 bytes, 422 instructions plus
 * literal pools and the six-entry jump table at 0x0812502C. */

enum SceneActorCueBindingKind {
    SCENE_CUE_NO_ARGUMENTS = 0,
    SCENE_CUE_OPTIONAL_ACTOR_PAIR = 1,
    SCENE_CUE_PRIMARY_AND_FILTERED_ACTORS = 2,
    SCENE_CUE_PRIMARY_OR_FALLBACK_ACTOR = 3,
    SCENE_CUE_THREE_ACTORS = 4,
    SCENE_CUE_SCENE_FIELD89C = 5,
};

enum SceneActorCueConstant {
    SCENE_CUE_ROSTER_COUNT = 24,
    SCENE_CUE_CURRENT_UNIT_SELECTOR = 255,
    SCENE_CUE_CURRENT_UNIT_MASK = 0x400,
    SCENE_CUE_ACTOR_LIST_BYTES = 0x34,
    SCENE_CUE_DEFINITION_BASE = 0x16B
};

typedef struct {
    u8 unknown_00[0x28];
    u16 flags;
    u8 unknown_2A[0xDE];
} SceneCueUnitRecord;

typedef struct {
    SceneCueUnitRecord *unit;
} SceneCueActorPrefix;

typedef struct {
    u8 binding_kind;
    u8 selectors[3];
} SceneActorCueBinding;

typedef void (*SceneCueBufferInitializer)(void *destination, u32 size);

extern SceneCueUnitRecord gSceneCueUnitRoster[SCENE_CUE_ROSTER_COUNT] __asm__("g_state_02000080");
extern const SceneActorCueBinding gSceneActorCueBindings[] __asm__("data_083A8194");
extern SceneCueBufferInitializer const gSceneCueClearCallbacks[] __asm__("g_callbacks_0836D4B8");
extern SceneCueActorPrefix **GetSceneActorScratchList(void) __asm__("func_08121DF8");
extern SceneCueUnitRecord *ResolveSceneUnitByEncodedId(u8 selector) __asm__("func_08121CB4");
extern SceneCueUnitRecord *FindUnitPoolRecordById(u8 unit_id) __asm__("func_080C83CC");
extern void *GetContentConsumerContext(void) __asm__("func_08096D7C");
extern SceneCueActorPrefix *FindPrimaryBattleActor(void *manager,
                                       SceneCueUnitRecord *unit) __asm__("func_08099560");
extern s32 CollectBattleUnitRecordAddresses(void *context, SceneCueActorPrefix **actors) __asm__("func_08099CDC");
extern u8 UnitField27HasBit15(SceneCueUnitRecord *unit) __asm__("func_080C8240");
extern u8 UnitField27HasBit13(SceneCueUnitRecord *unit) __asm__("func_080C8260");
extern u8 UnitField27HasBit12(SceneCueUnitRecord *unit) __asm__("func_080C8298");
extern void *AllocateSceneTaskBytes(u32 size) __asm__("func_08121B64");
extern void ReleaseSceneTaskAllocation(void *object) __asm__("func_08121B78");
extern void *GetSceneField89C(void) __asm__("func_08121DE4");
extern void *CreateSceneDefinitionTask(u16 id, void *first, void *second) __asm__("func_080D3818");
extern void SetSceneCommandTaskContext(void *task) __asm__("func_08121DA8");

/* The selector lookup of src/08125444.c and src/08125624.c, same text. */
static inline SceneCueUnitRecord *ResolveSceneCueUnit(u8 selector)
{
    SceneCueUnitRecord *unit;
    s32 index;

    if (selector == SCENE_CUE_CURRENT_UNIT_SELECTOR) {
        unit = gSceneCueUnitRoster;
        for (index = 0; index < SCENE_CUE_ROSTER_COUNT; index++, unit++) {
            if (unit->flags & SCENE_CUE_CURRENT_UNIT_MASK)
                return unit;
        }
        return 0;
    } else if ((s8)selector < 0) {
        return ResolveSceneUnitByEncodedId(selector);
    } else {
        return FindUnitPoolRecordById(selector);
    }
}

void StartIndexedSceneActorTask(u16 index) __asm__("func_08124FD0");
void StartIndexedSceneActorTask(u16 index)
{
    void *task = 0;
    const SceneActorCueBinding *cue = &gSceneActorCueBindings[index];
    SceneCueActorPrefix **actors = GetSceneActorScratchList();
    SceneCueActorPrefix **actor_list;
    SceneCueUnitRecord *unit;
    s32 count;
    s32 total;
    s32 i;

    gSceneCueClearCallbacks[0](actors, SCENE_CUE_ACTOR_LIST_BYTES);
    index += SCENE_CUE_DEFINITION_BASE;
    switch (cue->binding_kind) {
    case SCENE_CUE_NO_ARGUMENTS:
        task = CreateSceneDefinitionTask(index, 0, 0);
        break;
    case SCENE_CUE_OPTIONAL_ACTOR_PAIR:
        if (cue->selectors[0]) {
            unit = ResolveSceneCueUnit(cue->selectors[0]);
            actors[0] = FindPrimaryBattleActor(GetContentConsumerContext(), unit);
        }
        if (cue->selectors[1]) {
            unit = ResolveSceneCueUnit(cue->selectors[1]);
            actors[1] = FindPrimaryBattleActor(GetContentConsumerContext(), unit);
        }
        task = CreateSceneDefinitionTask(index, actors[0], actors[1]);
        break;
    case SCENE_CUE_PRIMARY_AND_FILTERED_ACTORS:
        /* count is 0 at the first store and still indexes it: movs r6,#0
         * (0x08125114, 0x08125156), adds r1,r6,r2 (0x08125166). */
        count = 0;
        unit = ResolveSceneCueUnit(cue->selectors[0]);
        actors[count++] = FindPrimaryBattleActor(GetContentConsumerContext(), unit);
        actor_list = AllocateSceneTaskBytes(SCENE_CUE_ACTOR_LIST_BYTES);
        gSceneCueClearCallbacks[0](actor_list, SCENE_CUE_ACTOR_LIST_BYTES);
        total = CollectBattleUnitRecordAddresses(GetContentConsumerContext(), actor_list);
        for (i = 0; i < total; i++) {
            if (actor_list[i] == 0 || actor_list[i] == actors[0])
                continue;
            unit = actor_list[i]->unit;
            if (UnitField27HasBit15(unit) && !UnitField27HasBit13(unit) &&
                !UnitField27HasBit12(unit))
                actors[count++] = actor_list[i];
        }
        task = CreateSceneDefinitionTask(index, actors, (void *)count);
        ReleaseSceneTaskAllocation(actor_list);
        break;
    case SCENE_CUE_PRIMARY_OR_FALLBACK_ACTOR:
        /* Each arm stores actors[0]: the ROM has one copy of that call and
         * store (0x0812528E-0x0812529A), reached from both selector paths,
         * and reloads actors[0] after it (0x0812529C-0x0812529E). */
        unit = ResolveSceneCueUnit(cue->selectors[0]);
        if (unit != 0) {
            actors[0] = FindPrimaryBattleActor(GetContentConsumerContext(), unit);
        } else {
            unit = ResolveSceneCueUnit(cue->selectors[1]);
            actors[0] = FindPrimaryBattleActor(GetContentConsumerContext(), unit);
        }
        task = CreateSceneDefinitionTask(index, actors[0], 0);
        break;
    case SCENE_CUE_THREE_ACTORS:
        unit = ResolveSceneCueUnit(cue->selectors[0]);
        actors[0] = FindPrimaryBattleActor(GetContentConsumerContext(), unit);
        unit = ResolveSceneCueUnit(cue->selectors[1]);
        actors[1] = FindPrimaryBattleActor(GetContentConsumerContext(), unit);
        unit = ResolveSceneCueUnit(cue->selectors[2]);
        actors[2] = FindPrimaryBattleActor(GetContentConsumerContext(), unit);
        task = CreateSceneDefinitionTask(index, actors, (void *)3);
        break;
    case SCENE_CUE_SCENE_FIELD89C:
        task = CreateSceneDefinitionTask(index, GetSceneField89C(), 0);
        break;
    }
    SetSceneCommandTaskContext(task);
}
