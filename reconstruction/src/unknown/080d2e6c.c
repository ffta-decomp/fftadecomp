void ClearMissionRecordBit5(volatile unsigned char *record) asm("CoreDependency29_000D2E6C");
void ClearMissionRecordBit5(volatile unsigned char *record)
{
    unsigned int value;
    int mask;
    value = record[2];
    mask = 33;
    asm("" : "+r"(mask));
    record[2] = value & -mask;
}
