#include "abi/upstream/shubshub/headers-6765b013491ac075-raw/ffta.h" /* Source reuse: shubshub/fftadecomp a36df49823c136dff16ff4dca748caa6d83a113d, Parked/08004F34/08004F34.c; original notices retained, no additional license grant. */

// Complete target [0x08004F34, 0x08004FF4): 192 bytes, 85 instructions,
// four literal words.

typedef struct {
    u16 unknown_00[2];
    u32 payload[4];
} Packet08004F34;

typedef struct {
    u8 unknown_00[2];
    u8 field_02;
    u8 field_03;
    u8 unknown_04[0x4C];
    Packet08004F34 *packets[2];
} State08004F34;

extern State08004F34 data_030028A0;
/* The copied ready probe is ARM code at an even IWRAM entry. */
extern const u8 SerialReceiveReadyProbeCode[] __asm__("data_03002B70");
typedef u32 (*ReadyProbe08004F34)(void);
extern void func_0814186C(const void *source, void *destination, u32 control);

u8 ReadSerialPacketPayloads(u32 (*destination)[4]) __asm__("func_08004F34");

u8 ReadSerialPacketPayloads(u32 (*destination)[4])
{
    u8 ready[4];
    u32 zero;
    s32 i;
    u32 j;
    u32 sum;

    ReadyProbe08004F34 probe = (ReadyProbe08004F34)SerialReceiveReadyProbeCode;

    /* Preserve the runtime ARM entry as an indirect interworking call. */
    __asm__("" : "+r" (probe));
    *(u32 *)ready = probe();
    data_030028A0.field_03 = 0;
    for (i = 0; i < 2; i++) {
        sum = 0;
        for (j = 0; j < 10; j++)
            sum += ((const u16 *)data_030028A0.packets[i])[j];
        if (ready[i] != 0 && (s16)sum == -1) {
            func_0814186C(data_030028A0.packets[i]->payload, destination[i], 0x04000004);
            data_030028A0.field_03 |= 1 << i;
        }
        zero = 0;
        func_0814186C(&zero, data_030028A0.packets[i]->payload, 0x05000004);
    }
    data_030028A0.field_02 |= data_030028A0.field_03;
    return data_030028A0.field_03;
}
