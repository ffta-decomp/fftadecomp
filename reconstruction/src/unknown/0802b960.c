#include "ffta/unsigned_types.h"
struct BattleRegistry;
struct RecordOwner;
struct RecordGroup;
struct RecordState {
    void *backing;
    void *pool;
    struct RecordOwner *owner;
    u32 unobserved12;
    struct RecordGroup *group;
    u8 phase;
};
struct UnitTaskContext {
    u8 unaccessed_prefix[916];
    struct RecordState records;
};
extern struct UnitTaskContext *gUnitTaskContext;
extern void PrepareUnitTaskTransfer(void *, u16, u8);
extern u32 ComputeBattleRecordPoolBytes(u32);
extern void *AllocateGlobalPoolBytes(u32);
extern void *InitializePool(void *, u32);
extern struct BattleRegistry *GetContentConsumerContext(void);
extern struct RecordOwner *GetBattleRegistryContextAt8(struct BattleRegistry *);
extern struct RecordGroup *CreateBattleRecordGroup(struct RecordOwner *);
typedef char RecordStateOffset[(u32)&((struct UnitTaskContext *)0)->records == 916 ? 1 : -1];
/* Reload the root once after preparation; later helpers use this captured state. */
void InitializeUnitTaskRecordState(void)
{
    struct RecordState *state;
    struct RecordOwner *owner;
    u32 bytes;
    PrepareUnitTaskTransfer((u8 *)gUnitTaskContext + 8188, 288, 1);
    state = &gUnitTaskContext->records;
    bytes = ComputeBattleRecordPoolBytes(1);
    state->backing = AllocateGlobalPoolBytes(bytes);
    state->pool = InitializePool(state->backing, bytes);
    owner = GetBattleRegistryContextAt8(GetContentConsumerContext());
    state->owner = owner;
    state->group = CreateBattleRecordGroup(owner);
    state->phase = 0;
}
