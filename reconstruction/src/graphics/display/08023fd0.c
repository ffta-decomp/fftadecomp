/* 0x08023FD0..0x08024108: complete 312-byte Thumb owner, 111 instructions
 * and the literal pools at 0x08024068 and 0x080240E8.
 * Screen set-up for the mode src/08023F00.c runs (its case 0): clears the
 * table's slots 0 and 1, zeroes both palettes unless flag 0x44 is set,
 * clears the 0x98-byte state, sets the display and blend registers,
 * zeroes the four layers' scroll offsets and three screen blocks, then
 * clears flag 0x44.
 *
 * Each fill is the SDK's CpuFill16 (pret include/gba/macro.h) written out,
 * as src/0810FD78.c writes it (src/0801F80C.c writes CpuFastFill the same
 * way): func_0814186C is CpuSet and 0x01000000 is CPU_SET_16BIT |
 * CPU_SET_SRC_FIXED.  The temporaries must be volatile: plain ones are 208
 * bytes off.
 */
#include "abi/upstream/shubshub/headers-d792c2fd6fe78c51-raw/ffta.h" /* Source reuse: shubshub/fftadecomp a36df49823c136dff16ff4dca748caa6d83a113d, src/08023FD0.c; original notices retained, no additional license grant. */
#include "abi/upstream/shubshub/headers-d792c2fd6fe78c51-raw/control_flags.h"

/* The layer records src/08022874.c fills in. */
typedef struct {
    u16 *control;
    u16 *horizontal_offset;
    u16 *vertical_offset;
} DisplayRecord;

typedef void (*BufferInitializer)(void *destination, u32 size);

extern Table data_03000880;
extern DisplayRecord data_03000E60;
extern DisplayRecord data_03000E80;
extern DisplayRecord data_030008B0;
extern DisplayRecord data_03000990;
extern u8 g_state_0200F390[];
extern BufferInitializer g_callbacks_0836D4B8[];

extern void func_08006B8C(Table *table, u8 index);
extern u8 func_080C9540(u16 flag);
extern void func_080C9574(u16 flag, u16 enabled);
extern void func_0814186C(const void *source, void *destination, u32 control);
extern void func_080294B0(void);
extern void func_0802B630(void);
extern void func_08060DB8(void);
extern void func_08022874(void);
extern void func_0800363C(void);
extern void func_08022A9C(void);

void func_08023FD0(void)
{
    func_08006B8C(&data_03000880, 0);
    func_08006B8C(&data_03000880, 1);
    if (!func_080C9540(0x44)) {
        {
            volatile u16 fill = 0;

            func_0814186C((const void *)&fill, (void *)0x05000000, 0x01000100);
        }
        {
            volatile u16 fill = 0;

            func_0814186C((const void *)&fill, (void *)0x05000200, 0x01000100);
        }
    }
    g_callbacks_0836D4B8[0](g_state_0200F390, 0x98);
    func_080294B0();
    func_0802B630();
    func_08060DB8();
    g_control_flags_03000940.display &= 0xF00;
    g_control_flags_03000940.display |= 0x40;
    func_08022874();
    if (func_080C9540(0x44)) {
        g_control_flags_03000940.bldcnt_lo = 0xBF;
        g_control_flags_03000940.bldcnt_hi = 0;
        g_control_flags_03000940.bldy_lo = 0x10;
    } else {
        func_0800363C();
    }
    *data_03000E60.horizontal_offset = *data_03000E60.vertical_offset = 0;
    *data_03000E80.horizontal_offset = *data_03000E80.vertical_offset = 0;
    *data_030008B0.horizontal_offset = *data_030008B0.vertical_offset = 0;
    *data_03000990.horizontal_offset = *data_03000990.vertical_offset = 0;
    {
        volatile u16 fill = 0;

        func_0814186C((const void *)&fill, (void *)0x06007000, 0x01000800);
    }
    {
        volatile u16 fill = 0;

        func_0814186C((const void *)&fill, (void *)0x06006000, 0x01000800);
    }
    {
        volatile u16 fill = 0;

        func_0814186C((const void *)&fill, (void *)0x0600E000, 0x01000800);
    }
    func_08022A9C();
    func_080C9574(0x44, 0);
}
