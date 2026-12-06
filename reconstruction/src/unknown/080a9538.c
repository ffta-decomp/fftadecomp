#define ADDRESS_0200FFC8 0x0200ffc8

/* Battle C09 transition adapter. The callee owns the position reset effects. */
extern void ResetBattlePositionRecord(void *record);


void ResetGlobalBattlePosition(void) __asm__("CoreFrontier_000A9538");
void ResetGlobalBattlePosition(void)
{
    ResetBattlePositionRecord((void *)ADDRESS_0200FFC8);
}
