#include "ffta/unsigned_types.h"
typedef signed int s32;
struct FollowupUnit;
struct FollowupRecord { struct FollowupUnit *unit; };
struct FollowupContext;
struct BattleFollowupState {
    u8 unknown_000[96];
    struct FollowupContext *context;
    struct FollowupUnit *selected_units[2];
    u8 unknown_108[13];
    u8 selected_count;
    u8 unknown_122[2];
    u16 phase;
    u16 phase_depth;
    u16 phase_stack[34];
};
typedef char FollowupSize[(sizeof(struct BattleFollowupState)==196)?1:-1];
typedef char FollowupCountOffset[((u32)&((struct BattleFollowupState*)0)->selected_count==121)?1:-1];
extern void (*const ClearFollowupMemory)(void *, s32);
extern s32 CollectFollowupRecords(struct FollowupContext *, struct FollowupRecord **);
extern u32 IsFollowupUnitInRoster(struct FollowupUnit *);
