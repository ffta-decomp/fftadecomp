/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/08111DE8.c
 * Original SHA-256: ae29fa1699d169c1a3cd004e79a0d0071bc97c837d3324fcd25814111c5b31c4
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
// Target: complete [0x08111DE8, 0x08111F60), 376 bytes.
#include "abi/upstream/shubshub/control_flags.h"

typedef struct {
    s16 current, remaining, error, step, period, distance;
} InterpolationState;

typedef struct {
    u16 phase;
    u16 unknown_02;
    void *object;
} Descriptor;

typedef struct {
    void *first;
    void *second;
} ObjectPair;

typedef struct {
    u16 second_delay;
    u8 unknown_02[6];
    InterpolationState first_center_y;
    InterpolationState second_center_y;
    InterpolationState first_width;
    InterpolationState second_width;
    void *auxiliary_task;
    ObjectPair *pair;
} Payload;

extern const u8 gEllipseTransitionAuxiliarySequence[] __asm__("data_0894DBB0");
extern void *CreateDefinitionAuxiliaryTask(const void *resource, void *parent) __asm__("func_080D3E9C");
extern void *PollAndReleaseDefinitionAuxiliaryTask(void *auxiliary_task) __asm__("func_080D3F08");
extern void InitializeDefinitionRamp(InterpolationState *, s16, s16, s16) __asm__("func_080E0608");
extern void AdvanceDefinitionRamp(InterpolationState *) __asm__("func_080E064C");
extern u8 IsDefinitionRampComplete(InterpolationState *) __asm__("func_080E0690");
extern void ClearEllipseWindowDrawingBuffer(void *) __asm__("func_080DADFC");
extern void DrawEllipseWindowMask(void *, s16, s16, u16, u16) __asm__("func_080DAC80");

enum EllipseTransitionPhase {
    ELLIPSE_TRANSITION_INITIALIZE = 0,
    ELLIPSE_TRANSITION_IDLE = 1,
    ELLIPSE_TRANSITION_UPDATE = 0x100,
    ELLIPSE_TRANSITION_COMPLETE = 2
};

u32 StepStaggeredEllipseWindowTransition(void *parent, Descriptor *descriptor, Payload *payload) __asm__("func_08111DE8");
u32 StepStaggeredEllipseWindowTransition(void *parent, Descriptor *descriptor, Payload *payload)
{
    switch (descriptor->phase) {
    case ELLIPSE_TRANSITION_INITIALIZE:
        payload->pair = descriptor->object;
        g_control_flags_03000940.winin_lo = 0x1F;
        g_control_flags_03000940.winin_hi = 0x3F;
        g_control_flags_03000940.winout_lo = 0x1F;
        g_control_flags_03000940.display |= 0x6000;
        payload->auxiliary_task = CreateDefinitionAuxiliaryTask(gEllipseTransitionAuxiliarySequence, parent);
        InitializeDefinitionRamp(&payload->first_center_y, 0x7C, 0x7C, 0x27);
        InitializeDefinitionRamp(&payload->first_width, 4, 0x78, 0x27);
        payload->second_delay = 8;
        InitializeDefinitionRamp(&payload->second_center_y, 0x7C, 0x7F, 0x23);
        InitializeDefinitionRamp(&payload->second_width, 4, 0x78, 0x23);
        break;
    case ELLIPSE_TRANSITION_IDLE:
        break;
    case ELLIPSE_TRANSITION_UPDATE:
        if (payload->second_delay != 0)
            payload->second_delay--;
        ClearEllipseWindowDrawingBuffer(payload->pair->first);
        if (payload->second_delay == 0)
            ClearEllipseWindowDrawingBuffer(payload->pair->second);
        DrawEllipseWindowMask(payload->pair->first, 0x78, payload->first_center_y.current,
                      payload->first_width.current,
                      (u16)(payload->first_width.current >> 2));
        if (payload->second_delay == 0)
            DrawEllipseWindowMask(payload->pair->second, 0x78, payload->second_center_y.current,
                          payload->second_width.current,
                          (u16)(payload->second_width.current >> 2));
        AdvanceDefinitionRamp(&payload->first_center_y);
        AdvanceDefinitionRamp(&payload->first_width);
        if (payload->second_delay == 0) {
            AdvanceDefinitionRamp(&payload->second_center_y);
            AdvanceDefinitionRamp(&payload->second_width);
        }
        payload->auxiliary_task = PollAndReleaseDefinitionAuxiliaryTask(payload->auxiliary_task);
        if (payload->auxiliary_task == 0 && IsDefinitionRampComplete(&payload->first_width) &&
            IsDefinitionRampComplete(&payload->second_width)) {
            g_control_flags_03000940.bldcnt_lo = 0;
            g_control_flags_03000940.display &= 0x9FFF;
            descriptor->phase = ELLIPSE_TRANSITION_COMPLETE;
        }
        break;
    }
    return 0;
}
