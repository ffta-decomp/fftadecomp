typedef unsigned char u8;
typedef unsigned int u32;
struct BattleChoice;
extern u32 AdvanceBattleChoiceMode(struct BattleChoice *choice);

u32 PollBattleChoiceMode(struct BattleChoice *choice)
{
    return (u8)AdvanceBattleChoiceMode(choice);
}
