/* Method-local interface declarations from the frozen build. */
#include "jobs/unit_field_access.h"
#include "ffta/unsigned_types.h"
typedef signed short s16;
typedef struct ProgressUnit {
    u8 prefix[10];
    u8 progress;
} ProgressUnit;
typedef struct ProgressNode {
    ProgressUnit *unit;
} ProgressNode;
typedef struct ProgressEntry {
    ProgressNode *node;
    u16 increment;
    u16 unknown_6;
} ProgressEntry;
typedef struct ProgressResult {
    ProgressNode *advanced_nodes[13];
    u16 advanced_count;
    u8 unknown_54[6];
    ProgressEntry *entries;
    u8 unknown_64;
    u8 processed_count;
    u8 remaining[74];
} ProgressResult;
#define OFFSET(T,M) ((u32)&(((T*)0)->M))
typedef char EntrySize[sizeof(ProgressEntry)==8?1:-1];
typedef char ResultSize[sizeof(ProgressResult)==140?1:-1];
typedef char ResultCount[OFFSET(ProgressResult,advanced_count)==52?1:-1];
typedef char ResultEntries[OFFSET(ProgressResult,entries)==60?1:-1];
typedef char ResultProcessed[OFFSET(ProgressResult,processed_count)==65?1:-1];
extern void *Allocate(u32);
extern void Release(void *);
extern void (*ClearMemory)(void *,u32);
extern void GatherProgress(ProgressResult *, void *, ProgressEntry *);
extern u32 ReadUnitField(const void *,u8);
extern u32 AdvanceUnitGrowth(ProgressUnit *);






















/* Gather progress from one or two inputs and retain each successfully advanced
 * node. Field sums narrow to signed16 before the threshold, never before addition. */
ProgressResult *BuildUnitProgressResults(void *first, void *second)
{
    ProgressResult *result = Allocate(140);
    ProgressEntry *entries;
    ProgressEntry *entry;
    int index;
    s16 progress;

    ClearMemory(result, 140);
    entries = Allocate(104);
    ClearMemory(entries, 104);
    GatherProgress(result, first, entries);
    if (second != 0)
        GatherProgress(result, second, entries);
    for (index = 0; index < 13 && entries[index].node != 0; index++) {
        entry = &entries[index];
        progress = ReadUnitExperience(entry->node->unit) + entry->increment;
        if (progress <= 99) {
            entry->node->unit->progress = progress;
        } else {
            entry->node->unit->progress = 0;
            if ((u8)AdvanceUnitGrowth(entry->node->unit))
                result->advanced_nodes[result->advanced_count++] = entry->node;
        }
    }
    result->processed_count = index;
    result->entries = entries;
    if (result->advanced_count == 0 && result->processed_count == 0) {
        Release(entries);
        Release(result);
        return 0;
    }
    return result;
}
