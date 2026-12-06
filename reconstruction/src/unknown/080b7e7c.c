typedef unsigned int u32;
typedef void (*MemoryRoutine)(void *destination, u32 byte_count);
extern MemoryRoutine const gClearBytesRoutine;
extern void CallMemoryRoutine(void *destination, u32 byte_count, MemoryRoutine routine);
extern void ReleaseGlobalPoolAllocation(void *allocation);


void ClearAndReleaseBattleRecord(void *record)
{
    MemoryRoutine const *routine_cell = &gClearBytesRoutine;
    CallMemoryRoutine(record, 4448, *routine_cell);
    ReleaseGlobalPoolAllocation(record);
}
