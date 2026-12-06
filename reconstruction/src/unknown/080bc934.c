typedef unsigned char u8;
typedef unsigned int u32;
extern u32 AdvanceBattlePhaseRecord(void *record);


u8 PollBattlePhaseRecord(void *record)
{
    return (u8)AdvanceBattlePhaseRecord(record);
}
