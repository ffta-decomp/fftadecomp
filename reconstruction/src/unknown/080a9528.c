#define ADDRESS_0200FFC8 0x0200ffc8

struct BattlePositionRecord;
extern void ResetBattlePositionRecord(struct BattlePositionRecord *record);


/* Pass the fixed record address itself, preserving the real reset transition. */
void ResetGlobalBattlePositionRecord(void) __asm__("CoreConsumer_000A9528");
void ResetGlobalBattlePositionRecord(void)
{
    ResetBattlePositionRecord((struct BattlePositionRecord *)ADDRESS_0200FFC8);
}
