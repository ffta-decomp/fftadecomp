/* Method-local interface declarations from the frozen build. */
typedef unsigned char u8;
typedef unsigned int u32;
struct UnitRecord { const void *unit; };
extern const u32 gClearMemory;
extern void *GetSceneActionContextBase(void);
extern const struct UnitRecord *GetSelectedUnitRecord(void *context);
extern u8 CheckUnitEligibility(const void *unit);
extern u8 *AllocateScratch(u32 size);
extern void FreeScratch(void *scratch);
extern void CallR2Trampoline(void *destination, u32 size, u32 routine);
extern void PopulateScratch(u8 *scratch, const void *value, u8 first, u8 second);


u32 EvaluateSelectedUnitScratchRule(const void *value, u8 first, u8 second)
{
    const struct UnitRecord *record = GetSelectedUnitRecord(GetSceneActionContextBase());
    u8 *scratch;
    u32 result;
    if (!record || !CheckUnitEligibility(record->unit))
        return 0;
    scratch = AllocateScratch(192);
    CallR2Trampoline(scratch, 192, gClearMemory);
    PopulateScratch(scratch, value, first, second);
    result = scratch[110] != 0;
    FreeScratch(scratch);
    return result;
}
