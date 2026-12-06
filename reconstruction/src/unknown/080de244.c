typedef unsigned char u8;
typedef unsigned int u32;
struct Actor;
extern u32 HasPendingFlag(struct Actor *);
extern u32 PollBattleRecordHandles(struct Actor *);

u32 RemainingBand43_000DE244(struct Actor *actor)
{
 if((u8)HasPendingFlag(actor) != 0) return 0;
 return (u8)PollBattleRecordHandles(actor);
}
