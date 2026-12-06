/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ece7856b4816550174d46a7e6e9b246a5a70a54c
 * Original file: src/08061F54.c
 * Original SHA-256: b955e47ea16eb8c1a9f8adbea1f441d0d3072883eca31e4ed5f689e9a0ea8ab1
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred. Local verification recorded in data/upstream-imports.json.
 */
#include "abi/interfaces/08001fec_bindings.h"
#include "jobs/definition_properties.h"

enum { ROSTER_SELECTION_UNIT_COUNT = 24 };

typedef struct {
    const void *definition;
    u8 unknown_04[2];
    u8 race;
    u8 unknown_07[0x39];
    u8 ability_states[0xB6];
    u8 x;
    u8 y;
    u8 unknown_F8;
    u8 unknown_f9;
    u8 unknown_fa;
    u8 unknown_FB[0xD];
} RosterSelectionUnitView;

typedef struct {
    u8 unknown_00[0x5C];
    RosterSelectionUnitView *source;
    RosterSelectionUnitView *destination;
} RosterSelectionControllerView;

typedef struct {
    u8 unknown_00[6];
    u8 type;
    u8 required_points;
} RosterJobUnlockAbilityView;

extern RosterSelectionControllerView *gRosterSelectionController __asm__("data_0200F450");
extern RosterSelectionUnitView gRosterSelectionUnits[ROSTER_SELECTION_UNIT_COUNT] __asm__("g_state_02000080");
extern void (*gRosterSelectionClearCallbacks[])(void *destination, u32 bytes) __asm__("g_callbacks_0836D4B8");
extern void (*gRosterSelectionCopyCallback)(void *destination, const void *source, u32 bytes) __asm__("data_0836D4BC");
extern const u8 gRosterJobUnlockRequirements[][2][2] __asm__("data_085231A4");
extern void ClearUnitEquipmentForJobChange(void *unit) __asm__("func_080CB4C0");
extern const void *ResolveUnitReferenceFromOriginal(const void *unit) __asm__("func_080CA1BC");
extern u32 GetJobProperty(u8 first, u8 second, u8 selector) __asm__("func_080C8570");
extern u8 GetGameFlag(u16 flag) __asm__("func_080C9540");
extern void SetGameFlag(u16 flag, u16 enabled) __asm__("func_080C9574");
extern const RosterJobUnlockAbilityView *GetAbilityListEntry(u8 race, u8 ability) __asm__("func_080CD480");

/* 0x08061F54..0x0806216A: 534 bytes, 238 instructions. */
void ApplyRosterSelectionAndJobUnlocks(u8 enabled) __asm__("func_08061F54");
void ApplyRosterSelectionAndJobUnlocks(u8 enabled)
{
    s32 found = 0;
    RosterSelectionUnitView *destination = gRosterSelectionController->destination;
    RosterSelectionUnitView *source = gRosterSelectionController->source;
    RosterSelectionUnitView *unit;
    s32 i;
    s32 job;
    s32 flag;
    u8 required;
    u8 satisfied;

    if (!enabled) {
        for (unit = gRosterSelectionUnits, i = 0; i < ROSTER_SELECTION_UNIT_COUNT; i++, unit++) {
            if (destination == unit) {
                ClearUnitEquipmentForJobChange(unit);
                gRosterSelectionClearCallbacks[0](unit, sizeof(*unit));
                break;
            }
        }
        return;
    }
    for (unit = gRosterSelectionUnits, i = 0; i < ROSTER_SELECTION_UNIT_COUNT; i++, unit++) {
        if (destination == unit) {
            found = 1;
            break;
        }
    }
    if (!found)
        return;

    SetGameFlag(0x3E, 1);
    ClearUnitEquipmentForJobChange(source);
    SetGameFlag(0x3E, 0);
    gRosterSelectionCopyCallback(unit, source, sizeof(*unit));
    unit->y = 0;
    unit->x = 0;
    unit->unknown_fa = 0;
    unit->unknown_f9 = 0;
    unit->definition = ResolveUnitReferenceFromOriginal(unit);

    for (job = 0x2B, flag = 0x2E; job > 1; job--, flag--) {
        u8 race = GetJobProperty(job, job, JOB_PROPERTY_RACE_ID);
        const u8 (*requirements)[2];
        s32 index;

        if (race != unit->race)
            continue;
        if (GetGameFlag(flag))
            continue;
        requirements = gRosterJobUnlockRequirements[GetJobProperty(job, job, 0x27)];
        required = 0;
        satisfied = 0;
        for (index = 0; index < 2; index++) {
            if (requirements[index][0] != 0)
                required++;
        }
        if (required == 0) {
            SetGameFlag(flag, 1);
        } else {
            for (index = 0; index < 2; index++) {
                u8 prerequisite = requirements[index][0];
                u8 first;
                u8 last;
                s32 mastered;
                s32 ability;

                if (prerequisite == 0)
                    break;
                first = GetJobProperty(prerequisite, prerequisite, JOB_PROPERTY_ABILITY_FIRST_INDEX);
                last = GetJobProperty(prerequisite, prerequisite, JOB_PROPERTY_ABILITY_LAST_INDEX);
                mastered = 0;
                for (ability = first; ability <= last; ability++) {
                    if (GetAbilityListEntry(unit->race, ability)->type == 1) {
                        u8 points = unit->ability_states[ability] & 0x7F;
                        if (points >= GetAbilityListEntry(unit->race, ability)->required_points)
                            mastered++;
                    }
                }
                if (mastered >= requirements[index][1])
                    satisfied++;
                else
                    break;
            }
            if (required != 0 && required == satisfied)
                SetGameFlag(flag, 1);
        }
    }
}
