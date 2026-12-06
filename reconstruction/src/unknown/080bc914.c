typedef unsigned short u16;
typedef unsigned int u32;
extern void *AllocateGlobalPoolBytes(u32 byte_count);
extern void InitializeBattlePhaseRecord(void *record, void *source, u16 value);


void *CreateBattlePhaseRecord(void *source, u16 value)
{
    void *record = AllocateGlobalPoolBytes(84);
    InitializeBattlePhaseRecord(record, source, value);
    return record;
}
