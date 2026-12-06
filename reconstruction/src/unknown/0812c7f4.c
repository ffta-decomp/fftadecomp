typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
extern u8 CanTargetEvade(void *target);
extern u8 CheckTargetFacing(void *target, s8 x, s8 y);
extern u8 CheckAbilityAvoidance(void *target, u16 ability, u8 mode);
extern int ReadTargetAvoidance(void *target);
extern int ClassifyRelativeFacing(s8 sourceX, s8 sourceY, s8 targetX, s8 targetY, s8 targetHeight);
extern int ReadPairAvoidanceAdjustment(void *source, void *target);
extern int ReadSourceAbilityAdjustment(void *source);
extern int ClampAvoidance(int value);
extern s8 gFacingDivisors[];

int CoreRegion_0012C7F4(void *source, void *target, u16 ability,
    u8 sourceX, u8 sourceY, u8 targetX, u8 targetY, u8 targetHeight,
    int enableAbilityGate, u8 abilityMode)
{
    int avoidance;
    if (!CanTargetEvade(target))
        return 100;
    if (enableAbilityGate != 0 &&
        CheckTargetFacing(target, (s8)targetX, (s8)targetY) &&
        CheckAbilityAvoidance(target, ability, abilityMode))
        return 0;
    avoidance = ReadTargetAvoidance(target);
    avoidance /= gFacingDivisors[ClassifyRelativeFacing((s8)sourceX,
        (s8)sourceY, (s8)targetX, (s8)targetY, (s8)targetHeight)];
    avoidance += ReadPairAvoidanceAdjustment(source, target);
    avoidance += ReadSourceAbilityAdjustment(source);
    avoidance = ClampAvoidance(avoidance);
    return 100 - avoidance;
}
