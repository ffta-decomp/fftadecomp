/* Method-local interface declarations from the frozen build. */
typedef unsigned char u8;
typedef unsigned int u32;
struct UnitPositionView {
    u8 unknown00[246];
    u8 x;
    u8 y;
};
/* The actor's first word is the unit pointer in all three mode providers. */
struct BattlePositionActorView {
    struct UnitPositionView *unit;
};
struct BattleChoiceView {
    struct BattlePositionActorView *actor;
    u8 unknown04[20];
    u8 x;
    u8 y;
    u8 direction;
    u8 flags;
    u8 mode;
};

enum {
    BATTLE_POSITION_MODE_CURRENT = 0,
    BATTLE_POSITION_MODE_TARGET_DISTANCE = 1,
    BATTLE_POSITION_MODE_GROUP_CENTROIDS = 4,
    BATTLE_POSITION_MODE_AWAY_FROM_CLUSTER = 5
};
extern u32 UnitByteEBHasMask40(const struct UnitPositionView *) __asm__("RetailCall_080cdb84");
extern u32 StepTargetDistanceBattlePositionChoice(struct BattleChoiceView *) __asm__("RetailCall_080c4b20");
extern u32 ChooseBattlePositionFromGroupCentroids(struct BattleChoiceView *) __asm__("RetailCall_080c50ec");
extern u32 ChooseBattlePositionAwayFromUnitCluster(struct BattleChoiceView *) __asm__("RetailCall_080c4e78");


u32 AdvanceBattleChoiceMode(struct BattleChoiceView *choice)
{
    if ((u8)UnitByteEBHasMask40(choice->actor->unit))
        choice->mode=BATTLE_POSITION_MODE_CURRENT;
    switch (choice->mode) {
    case BATTLE_POSITION_MODE_TARGET_DISTANCE: return (u8)StepTargetDistanceBattlePositionChoice(choice);
    case BATTLE_POSITION_MODE_GROUP_CENTROIDS: return (u8)ChooseBattlePositionFromGroupCentroids(choice);
    case BATTLE_POSITION_MODE_AWAY_FROM_CLUSTER: return (u8)ChooseBattlePositionAwayFromUnitCluster(choice);
    default:
        choice->x=(choice->actor->unit)->x;
        choice->y=(choice->actor->unit)->y;
        break;
    case 2:
    case 3:
        break;
    }
    return 0;
}
