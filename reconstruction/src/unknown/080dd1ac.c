/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/080DD1AC.c
 * Original SHA-256: 6eb208c415115c181caf7a674f044826bc224616c8625c3e3d9943d7a5205d01
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
#include "abi/upstream/shubshub/ffta.h"

typedef struct SchedulerPayload080DCAD4 {
    void *unknown_00;
    u8 unknown_04;
    u8 unknown_05;
    u16 unknown_06;
    u16 unknown_08;
} SchedulerPayload080DCAD4;

typedef struct SchedulerDescriptor080DCAD4 {
    u8 unknown_00[4];
    SchedulerPayload080DCAD4 *payload;
    u8 unknown_08[12];
    u16 unknown_14;
    u8 unknown_16[6];
} SchedulerDescriptor080DCAD4;

typedef u32 (*SchedulerCallback080DCAD4)(void *task, void *descriptor,
                                         void *payload);

u32 func_080DCAD4(void *task, SchedulerDescriptor080DCAD4 *descriptor,
                  void *payload);
void *func_08005B6C(SchedulerCallback080DCAD4 callback, u16 payload_size,
                    void *descriptor, void *parent);

/* 0x080DD1AC: 52 target bytes, including the callback literal.
 * f0b58ab00f9e109d119f07ac07902171e2806371258168468682019404480c216a463b1c28f7ccfc0ab0f0bc02bc0847d5ca0d08
 */
void *func_080DD1AC(void *value, u8 arg1, u16 arg2, u8 arg3, u16 arg4,
                    u16 arg5, void *parent)
{
    SchedulerDescriptor080DCAD4 descriptor;
    SchedulerPayload080DCAD4 payload;

    payload.unknown_00 = value;
    payload.unknown_04 = arg1;
    payload.unknown_06 = arg2;
    payload.unknown_05 = arg3;
    payload.unknown_08 = arg5;
    descriptor.unknown_14 = arg4;
    descriptor.payload = &payload;
    return func_08005B6C((SchedulerCallback080DCAD4)func_080DCAD4, 0xC,
                         &descriptor, parent);
}
