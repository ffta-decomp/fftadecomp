#include "engine/tasks/task_group.h"
typedef unsigned char u8;
typedef unsigned int u32;
struct AbilityUnitPrefix { u8 unknown_prefix[6]; u8 kind; };
struct AbilityCandidateList;
struct AbilitySelectionContext {
    u8 unknown_prefix[0x1131];
    u8 category;
    u8 candidate_count;
    u8 selection_result;
    u8 unknown_1134[0x1d0c - 0x1134];
    struct AbilityUnitPrefix *current_unit;
    u8 unknown_1d10[0x2d50 - 0x1d10];
    struct AbilityCandidateList *candidate_list;
};
struct AbilitySelectionWindow { u8 state; u8 unknown_tail[75]; };
typedef char AbilityCategoryOffset[((u32)&((struct AbilitySelectionContext*)0)->category == 0x1131) ? 1 : -1];
typedef char AbilityResultOffset[((u32)&((struct AbilitySelectionContext*)0)->selection_result == 0x1133) ? 1 : -1];
typedef char AbilityUnitOffset[((u32)&((struct AbilitySelectionContext*)0)->current_unit == 0x1d0c) ? 1 : -1];
typedef char AbilityListOffset[((u32)&((struct AbilitySelectionContext*)0)->candidate_list == 0x2d50) ? 1 : -1];
typedef char AbilityWindowSize[(sizeof(struct AbilitySelectionWindow) == 76) ? 1 : -1];
typedef char AbilityTaskStatesOffset[((u32)&((struct TaskGroup*)0)->slot_state == 12) ? 1 : -1];
extern struct AbilitySelectionContext *gAbilitySelection;
extern struct TaskGroup gAbilityChoiceTasks;
extern struct AbilitySelectionWindow gAbilitySelectionWindows[];
extern u8 gAbilityWaitWindowIndex, gAbilityWaitContinuation;
extern u32 PrepareAbilityCategory(u32 category, u8 unit_kind, struct AbilityCandidateList *list);
extern void ResetAbilitySelectionDisplay(void);
extern u32 BeginAbilityWindowOperation(u32 index, unsigned short operation);
extern void AttachAbilityChoiceCallback(struct TaskGroup*, u8, TaskCallback);
extern void StepAbilityCategoryChoices(u8 slot, u8 *state);


