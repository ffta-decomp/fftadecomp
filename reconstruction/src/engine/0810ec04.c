// Target: complete [0x0810EC04, 0x0810EF0C), 776 bytes, including literal pools:
// f0b557464e464546e0b48eb082468946171c09880648814200d1dbe081420edc012900d167e1
// 012904dc00291ad062e1010100008020400081425fd05be10848814200d12ce1814200da13e1
// 0130814200d135e10130814200d149e14be100000301000049464868786004a800210922c023
// d1f7c7fc07ad281c00210e22c023d1f7c0fc0aac201c00211922c023d1f7b9fc00262c23db19
// 99460da8824604a9884604a8d1f7d0fc281cd1f7cdfc201cd1f7cafc72004a44298849014346
// 188801432088800201431180701c0004060cc02ee6d30749081c53461880d62040003918054a
// 504632f0bffd79680020087001e10000c9650000a0000001314c211c4031201c1022082339f0
// 04fb2e4b102000900e200190201c211c102239f0a8fa2a498846cb26b6000096072001900125
// 0295002403944046002178220023c6f7bdfff860009609200190029503944046002180220023
// c6f7b1ff3861f8680121494202f777f93869012102f7d3f93869012102f7c3f916485146c5f7
// 8df8b8600021ff22c5f7fcf8381c1430902464000021221c6c23d1f735fc381c20300021221c
// 8a23d1f72efcbb239b00f818c02120225023d1f726fcd621490078180ef779ff90e0403b0003
// c9650000e44b500890d6940801253c1c1434201cd1f756fc000600280ad1201cd1f72efcf868
// 14217a5e7821002301f7ebfc00253c1c2034201cd1f743fc000600280ad1201cd1f71bfc3869
// 2023fa5e7821002301f7d8fc00253888002806d10320f4f6bbfb104a11888143118038880130
// 38800004000c272858d9bb2080003c18201cd1f7fcfb0021605e40002c3038180ef72bff201c
// d1f714fc0006002845d0002d43d03ae040090003b868c5f745f8041cbc60002c39d1f86802f7
// cefafc60386902f7cafa3c6179680120087049460888013029e078680078022826d1bb239b00
// f818202100223823d1f7a6fb49460888013019e0bb239b00fc18201cd1f7befb0021605e4000
// 2c3038180ef7edfe201cd1f7d6fb0006002807d04b4618880130188002e00220494608800020
// 0eb038bc9846a146aa46f0bc02bc0847
//
// Task callback: builds a 192-line backdrop gradient, fades OBJ palette 7
// toward 0x65C9, slides two sprites in and scrolls the gradient up the
// screen, then waits for the status byte the descriptor points at to reach
// 2 and scrolls it the rest of the way.

#include "abi/upstream/shubshub/headers-abf21d825bd8-a36df498/ffta.h" /* Imported from https://github.com/shubshub/fftadecomp, commit a36df49823c136dff16ff4dca748caa6d83a113d; src/0810EC04.c; SHA256 725609805ce2be135fff6c2ac92c26535f57552f77a09212227f3374270f87bd; original notices retained. */
#include "abi/upstream/shubshub/headers-abf21d825bd8-a36df498/control_flags.h"

typedef struct {
    u16 phase;
    u8 unknown_02[2];
    u8 *status;
} Descriptor;

typedef struct {
    s16 current;
    s16 remaining;
    s16 error;
    s16 step;
    s16 period;
    s16 distance;
} InterpolationState;

typedef struct {
    u16 counter;
    u8 unknown_02[2];
    u8 *status;
    void *script_task;
    void *upper;
    void *lower;
    InterpolationState upper_motion;
    InterpolationState lower_motion;
    u16 gradient[0xC0];
    u16 backdrop[0xA0];
    InterpolationState scroll;
} Payload;

extern u16 data_03003A60[][16];
extern const u8 data_08504BE4[];
extern const u8 data_0894D690[];

extern void func_080E0608(InterpolationState *, s16, s16, s16);
extern void func_080E064C(InterpolationState *);
extern u8 func_080E0690(InterpolationState *);
extern void func_0814186C(const void *, void *, u32);
extern void func_08148318(const u16 *, u16 *, u16, u8);
extern void func_08148274(const u16 *, u16 *, u16, u16, u8, u8);
extern void *func_080D5CC0(const void *, u16, s16, s16, s16, u8, u8, u8);
extern void func_08011058(void *, s16);
extern void func_08011118(void *, u8);
extern void func_08011100(void *, u8);
extern void *func_080D3E9C(const void *, void *);
extern void func_080D3F84(void *, u8, u8);
extern void *func_080D3F08(void *);
extern void func_08011428(void *);
/* Signed coordinates, as most callers declare it: the ROM passes the ldrsh
 * value unextended.  The merged definition's u16 view is 280 bytes off. */
extern void func_080107D4(void *, s16, s16, u8);
extern void func_0801DCB8(const u16 *);
extern u16 func_080035A8(u8);

u32 func_0810EC04(void *task, Descriptor *descriptor, Payload *payload)
{
    switch (descriptor->phase) {
    case 0: {
        InterpolationState red, green, blue;
        u16 i;
        u16 count = 0xC0;   /* a variable: the literal is 2 bytes off */

        payload->status = descriptor->status;
        func_080E0608(&red, 0, 9, count);
        func_080E0608(&green, 0, 14, count);
        func_080E0608(&blue, 0, 25, count);
        for (i = 0; i < count; i++) {
            func_080E064C(&red);
            func_080E064C(&green);
            func_080E064C(&blue);
            payload->gradient[i] = red.current | (green.current << 5) | (blue.current << 10);
        }
        {
            /* CpuFill16: one halfword source for all 160 transfers.  The ROM
             * loads 0x65C9 into r1 and copies it to r0 for the store
             * (0x0810ECD8-0x0810ECDE). */
            volatile u16 fill = 0x65C9;
            func_0814186C((const void *)&fill, payload->backdrop, 0x010000A0);
        }
        *payload->status = 0;
        break;
    }
    case 1:
        break;
    case 0x100:
        func_08148318(data_03003A60[7], data_03003A60[9], 16, 8);
        func_08148274(data_03003A60[7], data_03003A60[7], 16, 0x65C9, 16, 14);
        payload->upper = func_080D5CC0(data_08504BE4, 0, 0x78, 0, 0x32C, 7, 1, 0);
        payload->lower = func_080D5CC0(data_08504BE4, 0, 0x80, 0, 0x32C, 9, 1, 0);
        func_08011058(payload->upper, -1);
        func_08011118(payload->lower, 1);
        func_08011100(payload->lower, 1);
        payload->script_task = func_080D3E9C(data_0894D690, task);
        func_080D3F84(payload->script_task, 0, 0xFF);
        func_080E0608(&payload->upper_motion, 0, 0x120, 0x6C);
        func_080E0608(&payload->lower_motion, 0, 0x120, 0x8A);
        func_080E0608(&payload->scroll, 0xC0, 0x20, 0x50);
        func_0801DCB8(payload->backdrop);
        descriptor->phase++;
        break;
    case 0x101: {
        u8 done = 1;

        if (!func_080E0690(&payload->upper_motion)) {
            func_080E064C(&payload->upper_motion);
            func_080107D4(payload->upper, 0x78, payload->upper_motion.current, 0);
            done = 0;
        }
        if (!func_080E0690(&payload->lower_motion)) {
            func_080E064C(&payload->lower_motion);
            func_080107D4(payload->lower, 0x78, payload->lower_motion.current, 0);
            done = 0;
        }
        if (payload->counter == 0)
            g_control_flags_03000940.display &= ~func_080035A8(3);
        if (++payload->counter > 0x27) {
            func_080E064C(&payload->scroll);
            func_0801DCB8(&payload->gradient[payload->scroll.current]);
            if (func_080E0690(&payload->scroll) && done)
                descriptor->phase++;
        }
        break;
    }
    case 0x102:
        payload->script_task = func_080D3F08(payload->script_task);
        if (payload->script_task)
            break;
        func_08011428(payload->upper);
        payload->upper = 0;
        func_08011428(payload->lower);
        payload->lower = 0;
        *payload->status = 1;
        descriptor->phase++;
        break;
    case 0x103:
        if (*payload->status == 2) {
            func_080E0608(&payload->scroll, 0x20, 0, 0x38);
            descriptor->phase++;
        }
        break;
    case 0x104:
        func_080E064C(&payload->scroll);
        func_0801DCB8(&payload->gradient[payload->scroll.current]);
        if (func_080E0690(&payload->scroll))
            descriptor->phase++;
        break;
    case 0x105:
        descriptor->phase = 2;
        break;
    }
    return 0;
}
