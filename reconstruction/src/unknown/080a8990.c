extern void ReleaseGlobalPoolAllocation(void *allocation);


void ReleaseUnitContinuationRecord(void *record)
    __asm__("CoreFrontier_000A8990");
void ReleaseUnitContinuationRecord(void *record)
{
    ReleaseGlobalPoolAllocation(record);
}
