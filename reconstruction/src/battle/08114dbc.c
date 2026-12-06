/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/08114DBC.c
 * Original SHA-256: aaa10e9af9ba1b40aad5aabfa5c698b4595ac2f4ebbb9b30ed2a4e2976cddbed
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
#include "abi/upstream/shubshub/control_flags.h"

struct Descriptor {
    u16 phase;
    u8 unknown_02[0x12];
    u16 x;
    u16 y;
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
    u16 unknown_00;
    u16 x;
    u16 y;
    u16 unknown_06;
    struct InterpolationState x_motion;
    struct InterpolationState y_motion;
};

extern u8 gBackgroundSlideTiles[] __asm__("data_06008000");
extern u8 gBackgroundSlideTilemap[] __asm__("data_06007000");

extern void ConfigureBackgroundLayerControlAndOffsets(u8, u8, u8, s16, s16, void *, void *) __asm__("func_080D74E0");
extern void InitializeDefinitionRamp(struct InterpolationState *, s16, s16, s16) __asm__("func_080E0608");
extern void AdvanceDefinitionRamp(struct InterpolationState *) __asm__("func_080E064C");
extern u8 IsDefinitionRampComplete(struct InterpolationState *) __asm__("func_080E0690");
extern u16 GetBackgroundWindowBitMask(u8) __asm__("func_080035D0");
extern u16 GetDisplayShadowHighBitMask(u8) __asm__("func_080035A8");
extern void SetBackgroundHorizontalOffset(s16, u8) __asm__("func_08003508");
extern void SetBackgroundVerticalOffset(s16, u8) __asm__("func_08003558");

/* Complete target [0x08114DBC, 0x08114F1A), 350 bytes, 153 instructions.
 * Observed offset views; original complete object extents are unknown.
 * Target bytes:
 * f0b583b00e1c141c318880204000814213d0814202dc00290ad09be003488142
 * 5ad00130814200d192e093e001010000b08a6080f08aa0808ce0638858331b04
 * 1b14a088e8380004001400901f4801901f480290012002210122c2f763fb201c
 * 08305821494278221e23cbf7effb201c1430e82170221e23cbf7e8fb154d291c
 * 3b310878002008702a1c3a3211781070053211781070291c3e310878a0200870
 * 043108783f243f2008700120eef6b2fb8443281c443001780470298880229201
 * 101c084328803088013042e00080000600700006400900030120eef687fb1a4d
 * 298801432980271c0837381ccbf7d0fb201c1430cbf7ccfb21890822a05e0028
 * 05dda27888182a1c3a321178107060882189401a000400140121eef617fba088
 * a18a401a000400140121eef637fb381ccbf7d0fb000600280cd0288803490140
 * 29803088013004e040090003ffdf000002203080002003b0f0bc02bc0847
 */
enum BackgroundSlidePhase {
    BACKGROUND_SLIDE_CAPTURE = 0,
    BACKGROUND_SLIDE_INITIALIZE = 0x100,
    BACKGROUND_SLIDE_UPDATE = 0x101,
    BACKGROUND_SLIDE_FINISH = 0x102,
    BACKGROUND_SLIDE_COMPLETE = 2
};

u32 StepWindowedBackgroundSlide(void *task, struct Descriptor *descriptor,
                  struct Payload *payload) __asm__("func_08114DBC");
u32 StepWindowedBackgroundSlide(void *task, struct Descriptor *descriptor,
                  struct Payload *payload)
{
    switch (descriptor->phase) {
    case BACKGROUND_SLIDE_CAPTURE:
        payload->x = descriptor->x;
        payload->y = descriptor->y;
        break;
    case BACKGROUND_SLIDE_INITIALIZE:
        ConfigureBackgroundLayerControlAndOffsets(1, 2, 1, (s16)(payload->x + 88),
                       (s16)(payload->y - 232),
                       gBackgroundSlideTiles, gBackgroundSlideTilemap);
        InitializeDefinitionRamp(&payload->x_motion, -88, 120, 30);
        InitializeDefinitionRamp(&payload->y_motion, 232, 112, 30);
        g_control_flags_03000940.win0h_hi = 0;
        g_control_flags_03000940.win0h_lo = 0;
        g_control_flags_03000940.win0v_hi = 0;
        g_control_flags_03000940.win0v_lo = 160;
        g_control_flags_03000940.winin_lo = 0x3f;
        g_control_flags_03000940.winout_lo =
            0x3f & ~GetBackgroundWindowBitMask(1);
        g_control_flags_03000940.display |= 0x2000;
        descriptor->phase++;
        break;
    case BACKGROUND_SLIDE_UPDATE:
        g_control_flags_03000940.display |= GetDisplayShadowHighBitMask(1);
        AdvanceDefinitionRamp(&payload->x_motion);
        AdvanceDefinitionRamp(&payload->y_motion);
        if (payload->x_motion.current > 0)
            g_control_flags_03000940.win0h_lo =
                payload->x_motion.current + (u8)payload->x;
        SetBackgroundHorizontalOffset((s16)(payload->x - payload->x_motion.current), 1);
        SetBackgroundVerticalOffset((s16)(payload->y - payload->y_motion.current), 1);
        if (IsDefinitionRampComplete(&payload->x_motion)) {
            g_control_flags_03000940.display &= 0xdfff;
            descriptor->phase++;
        }
        break;
    case BACKGROUND_SLIDE_FINISH:
        descriptor->phase = BACKGROUND_SLIDE_COMPLETE;
        break;
    }
    return 0;
}
