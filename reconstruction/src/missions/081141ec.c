/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/081141EC.c
 * Original SHA-256: 40d3d10b36aa3f0f9cf36b280dbbfc912d2cda1a3cdc8c424986b376d85ba457
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
// Target: complete [0x081141EC, 0x0811435C), 368 bytes.
#include "abi/upstream/shubshub/control_flags.h"

struct Descriptor {
    u16 phase;
    u8 unknown_02[2];
    void **first;
    void **second;
};

struct InterpolationState {
    s16 current;
    s16 remaining;
    s16 error;
    s16 step;
    s16 period;
    s16 distance;
};

struct Payload {
    u8 unknown_00[8];
    void **first;
    void **second;
    struct InterpolationState first_x_motion;
    struct InterpolationState second_x_motion;
};

extern const u8 gPairedSlideFirstObjectResource[] __asm__("data_08506970");
extern const u8 gPairedSlideSecondObjectResource[] __asm__("data_085070E4");
extern void *CreateDefinitionResourceObject(const void *, u16, s16, s16, u16, u8, u8, u32) __asm__("func_080D5CC0");
extern void SetDefinitionObjectSortKey(void *, s16) __asm__("func_08011058");
extern void InitializeDefinitionRamp(struct InterpolationState *, s16, s16, s16) __asm__("func_080E0608");
extern void AdvanceDefinitionRamp(struct InterpolationState *) __asm__("func_080E064C");
extern u8 IsDefinitionRampComplete(struct InterpolationState *) __asm__("func_080E0690");
extern void SetDefinitionResourceCoordinates(void *, s16, s16, u8) __asm__("func_080107D4");

enum PairedObjectSlidePhase {
    PAIRED_OBJECT_SLIDE_CAPTURE = 0,
    PAIRED_OBJECT_SLIDE_INITIALIZE = 0x100,
    PAIRED_OBJECT_SLIDE_UPDATE = 0x101,
    PAIRED_OBJECT_SLIDE_FINISH = 0x102,
    PAIRED_OBJECT_SLIDE_COMPLETE = 2
};

u32 StepPairedDefinitionObjectHorizontalSlide(void *task, struct Descriptor *descriptor, struct Payload *payload) __asm__("func_081141EC");
u32 StepPairedDefinitionObjectHorizontalSlide(void *task, struct Descriptor *descriptor, struct Payload *payload)
{
    switch (descriptor->phase) {
    case PAIRED_OBJECT_SLIDE_CAPTURE:
        payload->first = descriptor->first;
        payload->second = descriptor->second;
        break;
    case PAIRED_OBJECT_SLIDE_INITIALIZE:
        *payload->first = CreateDefinitionResourceObject(gPairedSlideFirstObjectResource, 0, 352, 160, 930, 6, 1, 0);
        *payload->second = CreateDefinitionResourceObject(gPairedSlideSecondObjectResource, 0, 352, 160, 650, 6, 1, 0);
        SetDefinitionObjectSortKey(*payload->second, -1);
        InitializeDefinitionRamp(&payload->first_x_motion, 360, 240, 40);
        InitializeDefinitionRamp(&payload->second_x_motion, 352, 240, 40);
        g_control_flags_03000940.win0h_hi = 0;
        g_control_flags_03000940.win0h_lo = 120;
        g_control_flags_03000940.win0v_hi = 0;
        g_control_flags_03000940.win0v_lo = 160;
        g_control_flags_03000940.winin_lo = 47;
        g_control_flags_03000940.winout_lo = 63;
        g_control_flags_03000940.display |= 0x2000;
        descriptor->phase++;
        break;
    case PAIRED_OBJECT_SLIDE_UPDATE:
        AdvanceDefinitionRamp(&payload->first_x_motion);
        AdvanceDefinitionRamp(&payload->second_x_motion);
        SetDefinitionResourceCoordinates(*payload->first, payload->first_x_motion.current, 160, 0);
        SetDefinitionResourceCoordinates(*payload->second, payload->second_x_motion.current, 160, 0);
        if (IsDefinitionRampComplete(&payload->first_x_motion)) {
            g_control_flags_03000940.display &= 0xdfff;
            descriptor->phase++;
        }
        break;
    case PAIRED_OBJECT_SLIDE_FINISH:
        descriptor->phase = PAIRED_OBJECT_SLIDE_COMPLETE;
        break;
    }
    return 0;
}
