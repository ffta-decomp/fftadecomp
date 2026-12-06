#include "abi/upstream/shubshub/headers-6765b013491ac075-raw/ffta.h" /* Source reuse: shubshub/fftadecomp a36df49823c136dff16ff4dca748caa6d83a113d, Parked/080D9528/080D9528.c; original notices retained, no additional license grant. */

// Complete target: [0x080D9528, 0x080D963A), 274 bytes, including the
// literal pool.

enum {
    SCANLINE_COUNT = 160,
    SCANLINE_LAYOUT_ONE_COMPONENT = 0,
    SCANLINE_LAYOUT_TWO_COMPONENTS = 1,
    SCANLINE_LAYOUT_FOUR_COMPONENTS = 2,
};

enum {
    SCANLINE_FIXED_FILL_160_HALFWORDS = 0x010000A0,
    SCROLL_COMMAND_INITIALIZE = 0,
    SCROLL_COMMAND_RELEASE = 1,
    SCROLL_COMMAND_SUSPEND = 0x100,
    SCROLL_COMMAND_SUSPEND_FINISH = 0x101,
    SCROLL_COMMAND_IDLE = 2,
};

typedef struct {
    u16 *registers[8];
} ScrollRegisters;

typedef struct {
    s16 *shadows[8];
} ScrollShadows;

typedef struct {
    u16 state;
    u8 unknown_02[0x12];
    u16 layer;
    u16 axis;
    u16 mode;
} ScrollCommand;

typedef struct {
    u8 active;
    u8 unknown_01[3];
    void *object;
    u8 mode;
    u8 layer;
    u8 axis;
} ScrollCommandState;

extern const ScrollRegisters BackgroundScrollRegisters __asm__("data_08149AD4");
extern const ScrollShadows BackgroundScrollShadows __asm__("data_08149AF4");
extern void *CreateUniformScanlineTransfer(u8 mode, s16 value, u16 *reg) __asm__("func_0800CE08");
extern void *GetScanlineTransferComponent(void *object, u8 mode, u8 index) __asm__("func_0800DA48");
extern void FillScanlineHalfwords(const void *source, void *destination, u32 control) __asm__("func_0814186C");
extern void ReleaseBufferedScanlineTransfer(void *object) __asm__("func_0800C668");
extern void SuspendBufferedScanlineTransfer(void *object) __asm__("func_0800C6C0");

u32 UpdateBackgroundScanlineScrollCommand(void *task, ScrollCommand *command, ScrollCommandState *state) __asm__("func_080D9528");

u32 UpdateBackgroundScanlineScrollCommand(void *task, ScrollCommand *command, ScrollCommandState *state)
{
    switch (command->state) {
    case SCROLL_COMMAND_INITIALIZE: {
        ScrollRegisters registers = BackgroundScrollRegisters;
        ScrollShadows shadows = BackgroundScrollShadows;
        s16 *shadow;
        u8 index;
        u8 count;
        u8 i;
        u16 fill;

        state->layer = command->layer;
        state->axis = command->axis;
        state->mode = command->mode;
        index = state->layer << 1;
        index |= state->axis;
        shadow = shadows.shadows[index];
        state->object = CreateUniformScanlineTransfer(state->mode, *shadow,
                                      registers.registers[index]);
        if (state->mode == SCANLINE_LAYOUT_ONE_COMPONENT)
            break;
        count = 1;
        if (state->mode == SCANLINE_LAYOUT_FOUR_COMPONENTS)
            count = 3;
        for (i = 0; i < count; i++) {
            u8 part;
            void *destination;

            if (state->mode == SCANLINE_LAYOUT_TWO_COMPONENTS)
                part = 1;
            else if (i == 0)
                part = 1;
            else if (i == 1)
                part = 2;
            else
                part = 3;
            destination = GetScanlineTransferComponent(state->object, state->mode, part);
            fill = *shadows.shadows[index + i + 1];
            FillScanlineHalfwords(&fill, destination, SCANLINE_FIXED_FILL_160_HALFWORDS);
        }
        break;
    }
    case SCROLL_COMMAND_RELEASE:
        ReleaseBufferedScanlineTransfer(state->object);
        break;
    case SCROLL_COMMAND_SUSPEND:
        if (state->active) {
            SuspendBufferedScanlineTransfer(state->object);
            command->state++;
        }
        break;
    case SCROLL_COMMAND_SUSPEND_FINISH:
        command->state = SCROLL_COMMAND_IDLE;
        break;
    }
    return 0;
}
