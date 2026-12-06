#include "abi/upstream/shubshub/headers-abf21d825bd8/ffta.h" /* Imported from https://github.com/shubshub/fftadecomp, commit ce9961e68f9b1895829cf0e982d911f5959c1cd2; src/081352CC.c; SHA256 43fb6cf513de55591f16b0a4d73f4613d3b12644ca5bbc5cf955bbd1f629522d; original notices retained. */

/* BattleTargetsHaveMatchingDefinitionRule: complete target [0x081352CC, 0x0813554E), 642 bytes,
 * 300 instructions, including the literal 0x149 at 0x08135470.
 * Returns 1 as soon as FindFirstMatchingDefinitionRule accepts one of the collection's
 * children.  First every group's leading child is offered with the running
 * total of the amounts seen so far; then the first group's rule_selector decides
 * between offering its children paired with the second group's (actions 0
 * and 0xDF) and offering the children of every group that shares its base
 * object. */

enum BattleRuleTargetFlag {
    BATTLE_RULE_TARGET_HAS_AMOUNT = 1,
    BATTLE_RULE_TARGET_SKIPPED = 0x40,
    BATTLE_RULE_TARGET_ELIGIBLE = 0x80
};

enum BattleRuleSourceFlag {
    BATTLE_RULE_SOURCE_SELECT_E9 = 0x2000,
    BATTLE_RULE_SOURCE_SELECT_149 = 0x4000,
    BATTLE_RULE_SOURCE_SELECTOR_MASK = 0x6000
};

typedef struct {
    void *data;
} BattleRuleObjectReference;

typedef struct {
    BattleRuleObjectReference *object;
    u16 flags;
    u8 unknown_06[3];
    u8 kind;
    u8 unknown_0A[6];
    u16 ability_id;
} BattleRuleSourcePrefix;

typedef struct {
    BattleRuleObjectReference *object;
    u8 unknown_04[8];
    u16 flags;
    u8 unknown_0E[6];
    u8 options[10];
    s16 amount;
} BattleRuleTargetPrefix;

typedef struct BattleRuleTargetList BattleRuleTargetList;
typedef struct BattleRuleCollection BattleRuleCollection;

extern u8 ReadBattleActionTargetListCount(BattleRuleCollection *collection) __asm__("func_080A88E0");
extern BattleRuleTargetList *GetBattleActionTargetList(BattleRuleCollection *collection, s32 index) __asm__("func_080A88EC");
extern BattleRuleSourcePrefix *GetBattleRuleSourcePrefix(BattleRuleTargetList *group) __asm__("func_080A880C");
extern BattleRuleTargetPrefix *FindBattleActionTargetRow(BattleRuleTargetList *group, s32 index) __asm__("func_080A8810");
extern s32 ReadBattleTargetRowCount(BattleRuleTargetList *group) __asm__("func_080A8830");
/* The amount is passed sign-extended at all three calls (0x08135332,
 * 0x08135444, 0x0813550E), so this caller saw a signed halfword. */
extern u8 FindFirstMatchingDefinitionRule(void *source, void *target, u16 entry, u8 mode,
                        s16 amount, const void *options) __asm__("func_0813522C");

u8 BattleTargetsHaveMatchingDefinitionRule(BattleRuleCollection *collection, u32 unused, u8 override_mode) __asm__("func_081352CC");
u8 BattleTargetsHaveMatchingDefinitionRule(BattleRuleCollection *collection, u32 unused, u8 override_mode)
{
    u8 count;
    u16 rule_selector;
    void *base;
    BattleRuleTargetList *paired;
    BattleRuleTargetList *group;
    BattleRuleSourcePrefix *info;
    BattleRuleTargetPrefix *child;
    BattleRuleTargetPrefix *paired_child;
    void *target;
    s16 amount;
    s32 i;

    count = ReadBattleActionTargetListCount(collection);
    amount = 0;
    for (i = 0; i < count; i++) {
        group = GetBattleActionTargetList(collection, i);
        info = GetBattleRuleSourcePrefix(group);
        child = FindBattleActionTargetRow(group, 0);
        if (child->flags & BATTLE_RULE_TARGET_HAS_AMOUNT)
            amount += child->amount;
        if (info->kind == 2) {
            base = info->object->data;
            target = child->object->data;
            if (FindFirstMatchingDefinitionRule(base, target, 0, 1, amount, child->options))
                return 1;
        }
    }

    group = GetBattleActionTargetList(collection, 0);
    info = GetBattleRuleSourcePrefix(group);
    base = info->object->data;
    if (info->flags & BATTLE_RULE_SOURCE_SELECT_E9)
        rule_selector = 0xE9;
    else if (info->flags & BATTLE_RULE_SOURCE_SELECT_149)
        rule_selector = 0x149;
    else
        rule_selector = info->ability_id;

    paired = 0;
    if ((rule_selector == 0 || rule_selector == 0xDF) && count > 1) {
        paired = GetBattleActionTargetList(collection, 1);
        if (GetBattleRuleSourcePrefix(paired)->object->data != base)
            paired = 0;
    }

    /* Kept at 0x081353C4: the paired loop's entry test compares
     * children against this zero (0x081353DC). */
    amount = 0;
    if (rule_selector == 0 || rule_selector == 0xDF) {
        s32 children;
        s32 j;
        u8 active;

        children = ReadBattleTargetRowCount(group);
        for (j = 0; j < children; j++) {
            active = 0;
            child = FindBattleActionTargetRow(group, j);
            amount = 0;
            target = 0;
            if (child->flags & BATTLE_RULE_TARGET_SKIPPED)
                continue;
            if (child->flags & BATTLE_RULE_TARGET_HAS_AMOUNT) {
                active = 1;
                amount = child->amount;
                target = child->object->data;
            }
            if (paired) {
                paired_child = FindBattleActionTargetRow(paired, j);
                if (paired_child->flags & BATTLE_RULE_TARGET_HAS_AMOUNT) {
                    active = 1;
                    amount += paired_child->amount;
                    target = child->object->data;
                }
            }
            if (active && FindFirstMatchingDefinitionRule(base, target, rule_selector, 0, amount,
                                        child->options))
                return 1;
        }
    } else {
        s32 children;
        s32 j;
        s32 k;

        for (j = 0; j < count; j++) {
            group = GetBattleActionTargetList(collection, j);
            children = ReadBattleTargetRowCount(group);
            info = GetBattleRuleSourcePrefix(group);
            if (!(info->flags & BATTLE_RULE_SOURCE_SELECTOR_MASK) && info->ability_id != rule_selector)
                continue;
            if (info->object == 0)
                continue;
            if (info->object->data != base)
                continue;
            if (info->kind == 9)
                continue;
            if (info->kind == 11 || info->kind == 12)
                continue;
            if (override_mode)
                rule_selector = 0x21;
            for (k = 0; k < children; k++) {
                child = FindBattleActionTargetRow(group, k);
                if (child->object == 0)
                    continue;
                target = child->object->data;
                if (child->flags & BATTLE_RULE_TARGET_SKIPPED)
                    continue;
                if (!(child->flags & BATTLE_RULE_TARGET_ELIGIBLE))
                    continue;
                amount = 0;
                if (child->flags & BATTLE_RULE_TARGET_HAS_AMOUNT)
                    amount = child->amount;
                if (FindFirstMatchingDefinitionRule(base, target, rule_selector, 0, amount,
                                  child->options))
                    return 1;
            }
        }
    }
    return 0;
}
