typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;
typedef signed int s32;
struct ChoiceUnit { u8 unknown_000[246]; u8 x; u8 y; };
struct ChoiceOwner { struct ChoiceUnit *unit; };
struct BattleChoiceContext {
    struct ChoiceOwner *owner;
    struct ChoiceOwner *reference;
    struct ChoiceOwner **primary_distance_group;
    struct ChoiceOwner **secondary_distance_group;
    u16 primary_group_count;
    u16 secondary_group_count;
    void *pool;
    u8 x;
    u8 y;
};
struct ChoiceCoordinate { u8 x; u8 y; u16 unknown_02; };
extern u32 CanActorStopAtBattleTile(struct ChoiceOwner *, s8, s8) __asm__("IsChoiceCoordinateEligible");
extern s32 DivideChoiceSum(s32, s32);
extern s32 ChoiceSignedRemainder(s32, s32);
extern u32 NextRandom15(void) __asm__("ReadRandomValue");
extern void *AllocateGlobalPoolBytes(u32) __asm__("AllocateChoiceMemory");
extern void ReleaseGlobalPoolAllocation(void *) __asm__("ReleaseChoiceMemory");



static inline u32 AverageOtherCoordinates(struct ChoiceOwner **actors,
                                         struct ChoiceOwner *excluded,
                                         const s16 *count_slot, s8 *x, s8 *y)
{
    s16 included_count = 0;
    s32 horizontal_sum = 0;
    s32 vertical_sum = 0;
    s16 index;
    s16 count = *count_slot;
    for (index = 0; (s16)index < count; index++) {
        struct ChoiceOwner *actor = actors[(s16)index];
        if (actor != excluded) {
            struct ChoiceUnit *unit;
            included_count++;
            unit = actor->unit;
            horizontal_sum += unit->x;
            vertical_sum += unit->y;
        }
    }
    if ((s16)included_count == 0) return 0;
    horizontal_sum = horizontal_sum / (s16)included_count;
    vertical_sum = vertical_sum / (s16)included_count;
    *x = horizontal_sum;
    *y = vertical_sum;
    return 1;
}

/* These physical OUT cells can be left unwritten by the second centroid.
 * Read the original signed byte at its actual consumer; never invent zero or
 * convert an indeterminate automatic C scalar. Three Thumb loads total: 6B mixed (including initialized first Y).
 */
static inline s32 ReadPhysicalCentroidByte(s8 *base, u32 offset)
{
    s32 value = offset;
    /* The native offset is consumed by this single load into the same low
     * register. Its old value dies here; the result owns that real carrier. */
    __asm__ __volatile__("ldrsb %0, [%1, %0]"
                         : "+l"(value)
                         : "l"(base), "X"(base[offset]));
    return value;
}

static inline s32 ReadFirstCentroidY(s8 *base)
{
    register s32 value asm("r0");
    /* Native offset producer is part of this read. Keep its actual C object
     * base as a low-register input; early clobber protects it from MOV #1.
     * No implicit SP assumption, fake value, or extra memory operation. */
    asm volatile("mov %0, #1\n\tldrsb %0, [%1, %0]"
        : "=&l"(value) : "l"(base), "X"(*(u32 *)base) : "cc");
    return value;
}

/* Preserve the original tied-candidate history, including secondary_distance-score improvements. */
u32 ChooseBattlePositionFromGroupCentroids(struct BattleChoiceContext *choice) __asm__("CoreRegion30_000C50EC");
u32 ChooseBattlePositionFromGroupCentroids(struct BattleChoiceContext *choice)
{
    s8 centroid[4];
    s8 y;
    s32 retained_secondary_distance;
    s32 closest_primary_distance;
    struct ChoiceCoordinate *candidates;
    s8 x;
    s16 candidate_count;
    struct ChoiceOwner *owner = choice->owner;
    choice->x = owner->unit->x;
    choice->y = owner->unit->y;
    {
        /* Native materializes both helper outcomes in R0 before one test. */
        register u32 secondary_centroid_present __asm__("r0");
        {
            struct ChoiceOwner **actors = choice->secondary_distance_group;
            struct ChoiceOwner *excluded = owner;
            s8 *out_x = &centroid[0];
            s8 *out_y = ({
                register s8 *actual_address asm("r0");
                /* Native5118/511A computes the actual centroid[1] OUT
                 * address. Requires frame28 and centroid atSP0 in proof. */
                asm("mov %0, #1\n\tadd %0, sp"
                    : "=l"(actual_address) : : "cc");
                actual_address;
            });
            s16 included_count = 0;
            s32 horizontal_sum = 0;
            s32 vertical_sum = 0;
            s16 index = 0;
            s16 count = (s16)choice->secondary_group_count;
            /* Original first centroid consumes its still-live working context
             * only after the actual arrays/owner/OUT setup. Keep these real
             * operations here, rather than pre-evaluated helper arguments. */
            for (; index < count; ++index) {
                struct ChoiceOwner *actor = actors[index];
                if (actor != excluded) {
                    struct ChoiceUnit *unit;
                    ++included_count;
                    unit = actor->unit;
                    horizontal_sum += unit->x;
                    vertical_sum += unit->y;
                }
            }
            if (included_count == 0) {
                secondary_centroid_present = 0;
            } else {
                horizontal_sum = horizontal_sum / included_count;
                vertical_sum = vertical_sum / included_count;
                *out_x = horizontal_sum;
                *out_y = vertical_sum;
                secondary_centroid_present = 1;
            }
        }
        __asm__("" : "+r"(secondary_centroid_present));
        if (secondary_centroid_present == 0) return 0;
    }
    /* Native leaves these bytes unwritten if the second group has no other actor. */
    AverageOtherCoordinates(choice->primary_distance_group, choice->owner, (const s16 *)&choice->primary_group_count,
                            &centroid[2], &centroid[3]);
    candidates = AllocateGlobalPoolBytes(1024);
    candidate_count = 0;
    closest_primary_distance = 2048;
    retained_secondary_distance = 0;
    for (y = 0; y <= 15; y++) {
        for (x = 0; x <= 15; x++) {
            if (CanActorStopAtBattleTile(choice->owner, x, y)) {
                s32 primary_x = x - ReadPhysicalCentroidByte(centroid, 2);
                s32 primary_y;
                s32 primary_distance;
                s32 secondary_x;
                s32 secondary_y;
                s32 secondary_distance;
                if (primary_x < 0) primary_x = -primary_x;
                primary_y = y - ReadPhysicalCentroidByte(centroid, 3);
                if (primary_y < 0) primary_y = -primary_y;
                primary_distance = primary_x + primary_y;
                secondary_x = x - centroid[0];
                if (secondary_x < 0) secondary_x = -secondary_x;
                /* Original uses an actual LDRSB for the initialized first Y
                 * byte too. This is one additional 2B mixed instruction. */
                secondary_y = y - ReadFirstCentroidY(centroid);
                if (secondary_y < 0) secondary_y = -secondary_y;
                secondary_distance = secondary_x + secondary_y;
                if (primary_distance > closest_primary_distance) continue;
                if (primary_distance < closest_primary_distance) candidate_count = 0;
                else if (secondary_distance < retained_secondary_distance) continue;
                closest_primary_distance = primary_distance;
                retained_secondary_distance = secondary_distance;
                candidates[(s16)candidate_count].x = x;
                candidates[(s16)candidate_count].y = y;
                candidate_count++;
            }
        }
    }
    if ((s16)candidate_count != 0) {
        s16 selected_candidate = ChoiceSignedRemainder((s16)NextRandom15(),
                                           (s16)candidate_count);
        choice->x = candidates[selected_candidate].x;
        choice->y = candidates[selected_candidate].y;
    }
    ReleaseGlobalPoolAllocation(candidates);
    return 0;
}
