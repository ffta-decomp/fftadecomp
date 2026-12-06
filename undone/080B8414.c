#include "abi/interfaces/080b8414_bindings.h"

/* O1 public prologue: push {r4,r5,lr} (12 bytes), then 16 local bytes.
 * The restoration leaf has no frame. Protected inputs start below entry SP-42. */
#define SELECTION_PUBLIC_ENTRY_SP_DELTA 28

static void RestoreLegacyMetadata(selection_u32 entry_sp,
    const SelectionOpaqueEntryMetadata *metadata);

selection_u32 AdvanceBattleSceneRecord(void *record,
    selection_u32 input_1, selection_u32 input_2)
{
    selection_u32 current_sp, entry_sp, result;
    SelectionOpaqueEntryMetadata metadata;

    __asm__ volatile("mov %0, sp" : "=l"(current_sp));
    entry_sp = current_sp + SELECTION_PUBLIC_ENTRY_SP_DELTA;
    metadata.y_high_state9 = *(volatile selection_u16 *)(entry_sp - 98);
    metadata.y_high_state13_existing = *(volatile selection_u16 *)(entry_sp - 90);
    metadata.y_high_state13_created = *(volatile selection_u16 *)(entry_sp - 82);
    metadata.y_high_state15 = *(volatile selection_u16 *)(entry_sp - 66);
    metadata.y_high_state18 = *(volatile selection_u16 *)(entry_sp - 58);
    metadata.y_high_state20 = *(volatile selection_u16 *)(entry_sp - 42);
    metadata.search_x = *(volatile selection_u8 *)(entry_sp - 108);
    metadata.search_y = *(volatile selection_u8 *)(entry_sp - 107);
    result = AdvanceBattleSceneRecordBody(record, input_1, input_2, &metadata);
    RestoreLegacyMetadata(entry_sp, &metadata);
    return result;
}

/* Keep restoration as a small leaf: its measured frame must also remain
 * above every protected slot until all old inputs have been restored. */
static void RestoreLegacyMetadata(selection_u32 entry_sp,
    const SelectionOpaqueEntryMetadata *metadata)
{
    *(volatile selection_u16 *)(entry_sp - 98) = metadata->y_high_state9;
    *(volatile selection_u16 *)(entry_sp - 90) = metadata->y_high_state13_existing;
    *(volatile selection_u16 *)(entry_sp - 82) = metadata->y_high_state13_created;
    *(volatile selection_u16 *)(entry_sp - 66) = metadata->y_high_state15;
    *(volatile selection_u16 *)(entry_sp - 58) = metadata->y_high_state18;
    *(volatile selection_u16 *)(entry_sp - 42) = metadata->y_high_state20;
    *(volatile selection_u8 *)(entry_sp - 108) = metadata->search_x;
    *(volatile selection_u8 *)(entry_sp - 107) = metadata->search_y;
}
