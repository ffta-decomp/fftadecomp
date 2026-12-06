#include "ffta/unsigned_types.h"
struct BattlePhaseControllerContextPrefix;
struct BattleOptionalActor;
struct BattleMovementInputState;
struct BattleFrameInput {
    u8 unknown_00[20];
    u16 held;
    u16 pressed;
};
extern struct BattlePhaseControllerContextPrefix *gBattleFrameContext;
extern struct BattleOptionalActor *gBattleFrameOptionalActor;
extern struct BattleFrameInput gBattleFrameInput;
extern struct BattleMovementInputState gBattleFrameMovement;
extern void ResetBattleFrameCounters(void);
extern u32 AdvanceExistingBattlePhase(struct BattlePhaseControllerContextPrefix *, u32, u32);
extern void UpdateExistingBattleFrameDisplay(void);
extern void UpdateExistingBattleFrameOverlay(void);
extern void UpdateExistingOptionalActor(struct BattleOptionalActor *);
extern void UpdateExistingBattleMovement(struct BattleMovementInputState *);
