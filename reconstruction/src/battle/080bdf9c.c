/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 11946243ba373da48154ed04cb3bb31e52dad97b
 * Original file: src/080BDF9C.c
 * Original SHA-256: f85b41162c1fc3a5a992b9d4694601514f2c3b50543a195fb9bf892d7e56d862
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred.
 */
#include "abi/interfaces/08001fec_bindings.h"

/* 0x080BDF9C: 216 bytes. */
typedef struct {
    u16 id;
    u8 unknown_02[0xA];
    s16 total_value;
    u8 unknown_0E[6];
} BattleActionValueResult;

typedef struct {
    void *object;
    BattleActionValueResult actions[40];
    u16 count;
    u16 unknown_326;
} BattleTargetValueGroup;

typedef struct {
    BattleTargetValueGroup groups[13];
    u16 count;
} BattleTargetValueCollection;

typedef struct {
    void *source;
    void *target;
    u16 ability_id;
    u16 unknown_0A;
    BattleTargetValueCollection *first;
    BattleTargetValueCollection *second;
    u8 unknown_14[0x14];
    u8 require_nonpositive;
} BattleActionValueQuery;

extern u32 GetAbilityProperty(u16 ability_id, u8 selector) __asm__("func_080CCD50");

static inline BattleTargetValueGroup *FindTargetValueGroup(BattleTargetValueCollection *collection, void *object)
{
    s32 i;

    for (i = 0; i < collection->count; i++) {
        if (collection->groups[i].object == object)
            return &collection->groups[i];
    }
    return 0;
}

static inline BattleActionValueResult *FindAbilityValueResult(BattleTargetValueGroup *group, u16 ability_id)
{
    s32 i;

    for (i = 0; i < group->count; i++) {
        if (group->actions[i].id == ability_id)
            return &group->actions[i];
    }
    return 0;
}

s32 BattleCandidatePassesTargetAndValueSign(BattleActionValueQuery *context) __asm__("func_080BDF9C");
s32 BattleCandidatePassesTargetAndValueSign(BattleActionValueQuery *context)
{
    BattleTargetValueGroup *group;
    BattleActionValueResult *action;

    if (context->ability_id == 0 || !GetAbilityProperty(context->ability_id, 11)) {
        if (context->source == context->target)
            return 0;
    }

    group = FindTargetValueGroup(context->first, context->target);
    if (group == 0)
        group = FindTargetValueGroup(context->second, context->target);
    action = FindAbilityValueResult(group, context->ability_id);
    if (action == 0)
        return 0;

    if (context->require_nonpositive) {
        if (action->total_value > 0)
            return 0;
    } else {
        if (action->total_value < 0)
            return 0;
    }
    return 1;
}
