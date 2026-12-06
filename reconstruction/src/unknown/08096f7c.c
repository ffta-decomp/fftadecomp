typedef unsigned int u32;
struct CoordinateTransition;
extern struct CoordinateTransition gBattleCoordinateTransition;
extern u32 AdvanceCoordinateTransition(struct CoordinateTransition *);
u32 PollBattleCoordinateTransition(void)
{
    return AdvanceCoordinateTransition(&gBattleCoordinateTransition);
}
