#include "ffta/unsigned_types.h"
/* Cleared span only; later controller fields retain provisional meanings. */
struct BattleActionSubmission {
    void *record;
    u8 intervening[96];
    u16 state;
    u8 remaining[70];
};
typedef char SubmissionSize[sizeof(struct BattleActionSubmission) == 172 ? 1 : -1];
typedef char StateOffset[(u32)&((struct BattleActionSubmission *)0)->state == 100 ? 1 : -1];
extern struct BattleActionSubmission gBattleActionSubmission;
extern void (*const ClearBattleActionMemory)(void *destination, u32 bytes);

void InitializeBattleActionSubmission(void *record)
{
    ClearBattleActionMemory(&gBattleActionSubmission, 172);
    gBattleActionSubmission.record = record;
    gBattleActionSubmission.state = 2;
}
