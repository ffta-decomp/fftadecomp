/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/08111F60.c
 * Original SHA-256: d3c1596e7f2a5187775b79abf77c0bd5bf84ac991f5316dda53757da60953b99
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
#include "abi/upstream/shubshub/ffta.h"

typedef struct {
    s16 current, remaining, error, step, period, distance;
} InterpolationState;

struct Resource080D5CC0;
struct Struct08011058;
struct ListNode;

typedef struct {
    u16 phase;
    u16 unknown_02;
    Struct08011040 **owner;
} Descriptor;

typedef struct {
    u16 counter;
    u8 unknown_02[4];
    s16 owner_position_index;
    s16 even_position_index;
    s16 odd_position_index;
    s16 positions[8];
    Struct08011040 **owner;
    Struct08011040 *created_object;
} Payload;

extern u8 ReadDefinitionResourceCoordinates(Struct08011040 *, u16 *, u16 *, u16 *) __asm__("func_08011040");
extern const struct Resource080D5CC0 gStaggeredRemovalObjectResource __asm__("data_08504C6C");
/* Conditional coordinate ABI: the actual entries discard the upper 16 bits. */
extern u32 CreateDefinitionResourceObject(const struct Resource080D5CC0 *, u16, s16, s16,
                        u16, u8, u8, u8) __asm__("func_080D5CC0");
extern void SetDefinitionObjectSortKey(struct Struct08011058 *, s16) __asm__("func_08011058");
extern void InitializeDefinitionRamp(InterpolationState *, s16, s16, s16) __asm__("func_080E0608");
extern void AdvanceDefinitionRamp(InterpolationState *) __asm__("func_080E064C");
extern u8 IsDefinitionRampComplete(InterpolationState *) __asm__("func_080E0690");
extern void SetDefinitionResourceCoordinates(void *, u16, s16, u16) __asm__("func_080107D4");
extern void UnlinkDefinitionObjectListNode(struct ListNode *) __asm__("func_08011428");

enum StaggeredRemovalPhase {
    STAGGERED_REMOVAL_CAPTURE_OWNER = 0,
    STAGGERED_REMOVAL_IDLE = 1,
    STAGGERED_REMOVAL_BUILD_POSITIONS = 0x100,
    STAGGERED_REMOVAL_UPDATE = 0x101,
    STAGGERED_REMOVAL_COMPLETE = 2
};

/* 0x08111F60: complete 364-byte target, including its middle literal pool. */
u32 StepStaggeredDefinitionObjectRemoval(void *task, Descriptor *descriptor, Payload *payload) __asm__("func_08111F60");
u32 StepStaggeredDefinitionObjectRemoval(void *task, Descriptor *descriptor, Payload *payload)
{
    switch (descriptor->phase) {
    case STAGGERED_REMOVAL_CAPTURE_OWNER:
        payload->owner = descriptor->owner;
        break;
    case STAGGERED_REMOVAL_IDLE:
        break;
    case STAGGERED_REMOVAL_BUILD_POSITIONS: {
        InterpolationState motion;
        u16 x, y, z;
        u8 index;

        ReadDefinitionResourceCoordinates(*payload->owner, &x, &y, &z);
        payload->created_object = (Struct08011040 *)CreateDefinitionResourceObject(
            &gStaggeredRemovalObjectResource, 0, (s16)x, (s16)y, 0x38F, 6, 1, 0);
        SetDefinitionObjectSortKey((struct Struct08011058 *)payload->created_object, 1);
        InitializeDefinitionRamp(&motion, (s16)y, -64, 7);
        index = 0;
        payload->positions[index] = motion.current;
        do {
            index++;
            AdvanceDefinitionRamp(&motion);
            payload->positions[index] = motion.current;
        } while (!IsDefinitionRampComplete(&motion));
        payload->owner_position_index = 0;
        payload->even_position_index = -3;
        payload->odd_position_index = -6;
        descriptor->phase++;
        break;
    }
    case STAGGERED_REMOVAL_UPDATE: {
        s16 index;

        payload->owner_position_index++;
        payload->even_position_index++;
        payload->odd_position_index++;
        payload->counter++;
        if (payload->owner_position_index <= 7)
            SetDefinitionResourceCoordinates(*payload->owner, 120,
                payload->positions[payload->owner_position_index], 0);
        index = payload->even_position_index;
        if (payload->counter & 1)
            index = payload->odd_position_index;
        if ((u16)index <= 7)
            SetDefinitionResourceCoordinates(payload->created_object, 120, payload->positions[index], 0);
        if (payload->owner_position_index > 7 && payload->even_position_index > 7 &&
            payload->odd_position_index > 7) {
            UnlinkDefinitionObjectListNode((struct ListNode *)*payload->owner);
            *payload->owner = 0;
            UnlinkDefinitionObjectListNode((struct ListNode *)payload->created_object);
            payload->created_object = 0;
            descriptor->phase = STAGGERED_REMOVAL_COMPLETE;
        }
        break;
    }
    }
    return 0;
}
