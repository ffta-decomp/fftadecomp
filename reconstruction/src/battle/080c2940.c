#include "abi/upstream/shubshub/headers-d50b4fb21d3fa8cf-raw/ffta.h" /* Imported from https://github.com/shubshub/fftadecomp, commit ba4956759124c4504c321204a19d0050a76bead9; src/080C2940.c; SHA256 f9d2ac57708aa4c99f535b069069bd9a76522688dc90ede721524d342f2cdd81; original notices retained. */

/* Complete target: [0x080C2940, 0x080C32BE), 2430 bytes, 1085 instructions,
   including the jump tables at 0x080C29FC and 0x080C2AC4 (8 entries each)
   and the literal pools.
   Builds the ordered target list of one of the two result groups of the
   object func_080C47A8 (src/080C47A8.c) allocates: every entry with results
   is keyed by one unit statistic (or a derived score) chosen by MODE and
   inserted into a ContainerCreate tree, each entry's results are reordered,
   and the entries are copied into OUT in the order TreeCollectInOrder (bit 0x80
   of MODE set) or TreeCollectReverseInOrder walks the tree.  Mode 8 first draws the mode
   from the object's choice list.  Its only caller is func_080C045C (bl at 0x080C077C and 0x080C078A:
   modes 8 and 0x87). */

typedef struct {
    void *unit;
} BattleTargetOwnerView;

/* The 0x14-byte result that func_080C2618 (src/080C2618.c) fills.  The
   halfwords at +4 are read as a list whose length is the halfword at +0xA
   (the loops at 0x080C2D78, 0x080C2DD2 and 0x080C2EC8). */
typedef struct {
    u16 ability_id;
    u16 equipment_id;
    u16 effects[3];
    u16 effect_count;
    s16 total_value;
    s16 raw_value;
    s8 candidate_chance;
    u8 flags;
    u8 unknown_12[2];
} BattleTargetCandidateResult;

/* As src/080C26EC.c lays out its group: 13 entries of 0x328 bytes, the
   count at +0x2908, 0x290C bytes in all (the size cleared at 0x080C2964). */
typedef struct {
    BattleTargetOwnerView *owner;
    BattleTargetCandidateResult results[40];
    u16 result_count;
} BattleTargetCandidateEntry;

typedef struct {
    BattleTargetCandidateEntry entries[13];
    u16 count;
} BattleTargetCandidateGroup;

/* The 0x5684-byte object of src/080C47A8.c: the two groups at +0x5C and
   +0x2968 (src/080C486C.c and src/080C4830.c count them at +0x2964 and
   +0x5270), then the choice list func_080C1C38 fills at +0x5276 and its
   length at +0x527E. */
typedef struct {
    u32 unknown_00;
    BattleTargetOwnerView *actor_owner;
    u8 unknown_08[0x54];
    BattleTargetCandidateGroup groups[2];
    u8 unknown_5274[2];
    u8 choices[8];
    u8 choice_count;
} BattleTargetRankingContext;

typedef struct {
    u8 unknown_00[0x19];
    u8 category;
    u8 unknown_1A[2];
} TargetRankingAbilityView;

typedef void (*TargetGroupBufferInitializer)(void *destination, u32 size);
typedef void (*TargetGroupBufferCopier)(void *destination, const void *source,
                                     u32 size);

extern TargetGroupBufferInitializer gTargetGroupClearCallbacks[] __asm__("g_callbacks_0836D4B8");
extern TargetGroupBufferCopier gTargetGroupCopyCallbacks[] __asm__("data_0836D4BC");
extern const TargetRankingAbilityView gTargetRankingAbilityDefinitions[] __asm__("data_0855187C");

/* The ability record, as the siblings take it (`&gTargetRankingAbilityDefinitions[id]`,
   src/0813413C.c): the index is scaled before the table address is loaded
   (0x080C2F2E-0x080C2F36). */
#define ABILITY(id) (&gTargetRankingAbilityDefinitions[id])

extern void *AllocateGlobalPoolBytes(u32 size) __asm__("func_08022840");
extern void ReleaseGlobalPoolAllocation(void *allocation) __asm__("func_08022854");
extern void *GetSharedAllocationPool(void) __asm__("func_08022868");
extern u32 NextRandom15(void) __asm__("func_08002804");
extern void *ContainerCreate(void *owner) __asm__("func_080C799C");
extern void *InsertContainerTreeNode(void *tree, void *value, s32 key) __asm__("func_080C7AB4");
extern s32 TreeCollectInOrder(void *tree, void **nodes) __asm__("func_080C7B9C");
extern s32 TreeCollectReverseInOrder(void *tree, void **nodes) __asm__("func_080C7BC8");
extern void ReadTreeNodePayloadAndKey(const void *node, BattleTargetCandidateEntry **value, s32 *key) __asm__("func_080C7B78");
extern void *DestroyTreeContainer(void *tree) __asm__("func_080C7908");
extern u32 ReadUnitField(const void *object, u32 selector) __asm__("func_080C7EA4");
extern u8 UnitStateE8HasBit4(const void *unit) __asm__("func_080CD8FC");
extern u8 UnitStateE9HasBit4(const void *unit) __asm__("func_080CD9BC");
extern u8 UnitStateE9HasBit5(const void *unit) __asm__("func_080CD9D4");
extern u8 UnitStateE9HasBit6(const void *unit) __asm__("func_080CD9EC");
extern u8 UnitStateE9HasBit7(const void *unit) __asm__("func_080CDA04");
extern u8 UnitStateEAHasBit3(const void *unit) __asm__("func_080CDBCC");
extern u8 UnitStateEAHasBit5(const void *unit) __asm__("func_080CDAAC");
extern u8 UnitStateECHasBit1(const void *unit) __asm__("func_080CDA4C");
extern u8 UnitStateEDHasBit3(const void *unit) __asm__("func_080CDCA4");
extern u8 ReadEffectCategory(u8 kind) __asm__("func_08133970");
extern u16 SelectUnitPrimaryOrFallbackCandidateCode(const void *unit) __asm__("func_080C13C8");

/* Whether RESULT lists EFFECT.  Inlined at 0x080C2D66 and 0x080C2D98 (the
   0/1 result is still tested at 0x080C2D88 and 0x080C2DB4). */
static inline u8 CandidateHasEffectKind(const BattleTargetCandidateResult *result, u16 effect)
{
    s32 n;

    for (n = 0; n < result->effect_count; n++)
        if (result->effects[n] == effect)
            return 1;
    return 0;
}

/* Whether RESULT heals HP: it lists an effect of mode 1 (ReadEffectCategory, the
   HP mode) and its total is negative, the game's sign for healing (as in
   docs/bugs/080C2314).  Inlined four times: 0x080C2DC4, 0x080C2DFC, 0x080C2E60
   and 0x080C2EE8. */
static inline u8 CandidateHealsHp(const BattleTargetCandidateResult *result)
{
    s32 n;

    for (n = 0; n < result->effect_count; n++)
        if (ReadEffectCategory(result->effects[n]) == 1 && result->total_value < 0)
            return 1;
    return 0;
}

/* Whether RESULT heals with effect 0x27 or 0x44 (both mode 1, sign -1 in
   data_083A87B0): it lists one and its total is negative (0x080C2EB6). */
static inline u8 CandidateHealsWithEffect27Or44(const BattleTargetCandidateResult *result)
{
    s32 n;

    for (n = 0; n < result->effect_count; n++)
        if ((result->effects[n] == 0x27 || result->effects[n] == 0x44) &&
            result->total_value < 0)
            return 1;
    return 0;
}

/* The first result with no ability_id, or -1 (0x080C3004; the found block was
   moved out of the loop to 0x080C2C94). */
static inline s32 FindFirstCandidateWithNoAbility(const BattleTargetCandidateEntry *entry)
{
    s32 n;

    for (n = 0; n < entry->result_count; n++)
        if (entry->results[n].ability_id == 0)
            return n;
    return -1;
}

/* SelectUnitPrimaryOrFallbackCandidateCode's answer as 0 or 1, tested again at 0x080C3146: the same body
   as chooses_action in src/080C32C0.c. */
static inline u8 UnitHasSelectedCandidateCode(const void *unit)
{
    if (!SelectUnitPrimaryOrFallbackCandidateCode(unit))
        return 0;
    return 1;
}

/* OBJECT is the opaque object pointer the module passes around, as in
   src/080C486C.c and src/080C4830.c; its copy is stored after the other
   parameters (0x080C295A) and spilled after them (+0x28). */
void BuildOrderedBattleTargetGroup(void *object, u8 mode, u8 side, BattleTargetCandidateGroup *out) __asm__("func_080C2940");
void BuildOrderedBattleTargetGroup(void *object, u8 mode, u8 side, BattleTargetCandidateGroup *out)
{
    BattleTargetRankingContext *context = object;
    void **nodes;
    BattleTargetCandidateGroup *group;
    void *tree;
    s32 j;
    s32 k;
    s32 i;
    s32 count;
    s32 last;
    BattleTargetCandidateResult swap;
    BattleTargetCandidateEntry *entry;
    s32 key;

    gTargetGroupClearCallbacks[0](out, sizeof(*out));
    nodes = AllocateGlobalPoolBytes(13 * sizeof(*nodes));
    if (side)
        group = &context->groups[1];
    else
        group = &context->groups[0];
    tree = ContainerCreate(GetSharedAllocationPool());

    if (mode == 8) {
        u8 n;

        side = 0x80;
        for (n = 0; n < context->choice_count; n++) {
            if (n >= context->choice_count - 1 ||
                (s16)((s16)NextRandom15() % 101) > 50) {
                switch (context->choices[n]) {
                case 0:
                    mode = 0x80;
                    break;
                case 1:
                    if ((s16)((s16)NextRandom15() % 101) <= 50)
                        mode = 0x80;
                    else
                        mode = 0x81;
                    break;
                case 2:
                    if ((s16)((s16)NextRandom15() % 101) <= 50)
                        mode = 0x80;
                    else
                        mode = 0x82;
                    break;
                case 3:
                    mode = 3;
                    break;
                case 4:
                    mode = 0x83;
                    break;
                case 5:
                    mode = 4;
                    break;
                case 6:
                    mode = 5;
                    break;
                case 7:
                    mode = 0;
                    break;
                }
                break;
            }
        }
    }

    for (i = 0; i < group->count; i++) {
        if (group->entries[i].result_count == 0)
            continue;

        switch (mode & 0x7F) {
        case 0:
            InsertContainerTreeNode(tree, &group->entries[i],
                          ReadUnitField(group->entries[i].owner->unit, 0x13));
            break;
        case 3:
            InsertContainerTreeNode(tree, &group->entries[i],
                          ReadUnitField(group->entries[i].owner->unit, 0x15));
            /* BUG: no break: case 3 runs on into case 1 (0x080C2B1A falls
             * into 0x080C2B1E), so every entry is inserted twice.  With more
             * than six entries the tree then holds more nodes than the
             * 13-slot NODES buffer and OUT have room for. */
#ifdef BUGFIX
            break;
#endif
        case 1:
            InsertContainerTreeNode(tree, &group->entries[i],
                          ReadUnitField(group->entries[i].owner->unit, 0x18));
            break;
        case 2:
            InsertContainerTreeNode(tree, &group->entries[i],
                          ReadUnitField(group->entries[i].owner->unit, 0x1A));
            break;
        case 5:
            InsertContainerTreeNode(tree, &group->entries[i],
                          ReadUnitField(group->entries[i].owner->unit, 0x23));
            break;
        case 4: {
            s32 statuses = 0;

            if (UnitStateE8HasBit4(group->entries[i].owner->unit))
                statuses++;
            if (UnitStateE9HasBit4(group->entries[i].owner->unit))
                statuses++;
            if (UnitStateE9HasBit5(group->entries[i].owner->unit))
                statuses++;
            if (UnitStateE9HasBit6(group->entries[i].owner->unit))
                statuses++;
            if (UnitStateE9HasBit7(group->entries[i].owner->unit))
                statuses++;
            if (UnitStateEAHasBit3(group->entries[i].owner->unit))
                statuses++;
            if (UnitStateEAHasBit5(group->entries[i].owner->unit))
                statuses++;
            if (UnitStateECHasBit1(group->entries[i].owner->unit))
                statuses++;
            if (UnitStateEDHasBit3(group->entries[i].owner->unit))
                statuses++;
            InsertContainerTreeNode(tree, &group->entries[i], statuses);
            break;
        }
        case 7: {
            s32 third = ReadUnitField(group->entries[i].owner->unit, 0x14) / 3;
            s32 hp = ReadUnitField(group->entries[i].owner->unit, 0x13);

            if (hp <= third)
                InsertContainerTreeNode(tree, &group->entries[i], hp);
            else
                InsertContainerTreeNode(tree, &group->entries[i],
                              (s16)((s16)NextRandom15() % 0x201) + 0x10000);
            break;
        }
        case 6: {
            s32 best = -0x10000;
            s32 n;

            for (n = 0; n < group->entries[i].result_count; n++)
                if (best <= group->entries[i].results[n].raw_value)
                    best = group->entries[i].results[n].raw_value;
            InsertContainerTreeNode(tree, &group->entries[i], best);
            break;
        }
        }

        /* The ROM keeps result_count - 1 in its own frame word, sp+0x34: stored
           at 0x080C2CEC and reloaded for the outer bottom test at 0x080C2FE0. */
        last = group->entries[i].result_count - 1;
        for (j = 0; j < last; j++) {
            for (k = j + 1; k < group->entries[i].result_count; k++) {
                s32 first = group->entries[i].results[j].total_value;
                s32 second = group->entries[i].results[k].total_value;

                if (side == 0) {
                    /* BUG: tests result I of the entry (I * 0x33C at
                     * 0x080C2D5C) where the other tests read result J. */
#ifdef BUGFIX
                    if (CandidateHasEffectKind(&group->entries[i].results[j], 0x10))
                        continue;
#else
                    if (CandidateHasEffectKind(&group->entries[i].results[i], 0x10))
                        continue;
#endif
                    if (!CandidateHasEffectKind(&group->entries[i].results[k], 0x10)) {
                        if (second > 0)
                            continue;
                        if (first < 0) {
                            if (CandidateHealsHp(&group->entries[i].results[j])) {
                                if (!CandidateHealsHp(&group->entries[i].results[k]))
                                    continue;
                            } else {
                                if (!CandidateHealsHp(&group->entries[i].results[k]) &&
                                    (s16)((s16)NextRandom15() % 101) > 49)
                                    continue;
                            }
                        }
                        if (!CandidateHealsWithEffect27Or44(&group->entries[i].results[j]) &&
                            !CandidateHealsHp(&group->entries[i].results[k]))
                            continue;
                    }
                } else {
                    if (group->entries[i].results[j].ability_id != 0 &&
                        ABILITY(group->entries[i].results[j].ability_id)->category == 3 &&
                        group->entries[i].results[k].ability_id != 0 &&
                        ABILITY(group->entries[i].results[k].ability_id)->category != 3)
                        break;
                    if (second < 0)
                        continue;
                    if (first > 0) {
                        if (group->entries[i].results[j].candidate_chance <
                            group->entries[i].results[k].candidate_chance)
                            continue;
                        if (group->entries[i].results[j].candidate_chance ==
                                group->entries[i].results[k].candidate_chance &&
                            (s16)((s16)NextRandom15() % 101) > 49)
                            continue;
                    }
                }
                gTargetGroupCopyCallbacks[0](&swap, &group->entries[i].results[j], sizeof(swap));
                gTargetGroupCopyCallbacks[0](&group->entries[i].results[j],
                                 &group->entries[i].results[k], sizeof(swap));
                gTargetGroupCopyCallbacks[0](&group->entries[i].results[k], &swap, sizeof(swap));
            }
        }

        if (side && group->entries[i].result_count > 10) {
            s32 unused = FindFirstCandidateWithNoAbility(&group->entries[i]);

            group->entries[i].result_count = 10;
            if (unused >= 10) {
                if (unused > 10)
                    gTargetGroupCopyCallbacks[0](&group->entries[i].results[10],
                                     &group->entries[i].results[unused],
                                     sizeof(BattleTargetCandidateResult));
                group->entries[i].result_count++;
            }
        }
    }

    if (mode & 0x80)
        count = TreeCollectInOrder(tree, nodes);
    else
        count = TreeCollectReverseInOrder(tree, nodes);

    for (i = 0; i < count; i++) {
        ReadTreeNodePayloadAndKey(nodes[i], &entry, &key);
        out->entries[out->count].owner = entry->owner;
        out->entries[out->count].result_count = entry->result_count;
        gTargetGroupCopyCallbacks[0](out->entries[out->count].results, entry->results,
                         entry->result_count * sizeof(BattleTargetCandidateResult));
        out->count++;
    }

    if (side == 0) {
        s16 third = ReadUnitField(context->actor_owner->unit, 0x14) / 3;

        if (UnitHasSelectedCandidateCode(context->actor_owner->unit) ||
            third >= (s16)ReadUnitField(context->actor_owner->unit, 0x13)) {
            s32 pos = -1;

            for (i = 0; i < out->count; i++) {
                if (out->entries[i].owner == context->actor_owner) {
                    pos = i;
                    break;
                }
            }
            if (pos > 0) {
                BattleTargetCandidateEntry *saved = AllocateGlobalPoolBytes(sizeof(BattleTargetCandidateEntry));

                gTargetGroupCopyCallbacks[0](saved, &out->entries[0], sizeof(BattleTargetCandidateEntry));
                gTargetGroupCopyCallbacks[0](&out->entries[0], &out->entries[pos],
                                 sizeof(BattleTargetCandidateEntry));
                gTargetGroupCopyCallbacks[0](&out->entries[pos], saved,
                                 sizeof(BattleTargetCandidateEntry));
                ReleaseGlobalPoolAllocation(saved);
            }
        }
    }

    for (i = 0; i < out->count; i++) {
        if (out->entries[i].result_count != 0) {
            s32 end = 0;
            s32 sign = out->entries[i].results[0].total_value;

            /* Only a positive first result reaches the loop, so its
             * `sign == 0` and `sign < 0` tests (0x080C3236, 0x080C3250)
             * never pass; the ROM keeps both. */
            if (sign > 0) {
                for (j = 1; j < out->entries[i].result_count; j++) {
                    s32 value = out->entries[i].results[j].total_value;

                    if (sign == 0) {
                        sign = value;
                        end = j;
                    } else if (value != 0) {
                        if ((value < 0 && sign < 0) || (value > 0 && sign > 0)) {
                            end = j;
                        } else {
                            out->entries[i].results[end].candidate_chance = 100;
                            break;
                        }
                    }
                }
            }
            out->entries[i].results[out->entries[i].result_count - 1].candidate_chance = 100;
        }
    }

    DestroyTreeContainer(tree);
    ReleaseGlobalPoolAllocation(nodes);
}
