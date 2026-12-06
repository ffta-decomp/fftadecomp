/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/080DE0E0.c
 * Original SHA-256: 737e8ae50d9b2899d375503dc2b696e5c5fbdca9dd8161a5ea6fbe14bcb7706c
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
/* 0x080DE0E0: complete 44-byte caller, including the callback literal.
 * 10b587b0099c1206120e0190029168468282c38204480c216a46231c27f736fd07b010bc02bc0847add90d08
 */
#include "abi/upstream/shubshub/ffta.h"

typedef struct SchedulerDescriptor080DE0E0 {
    u8 unknown_00[4];
    void *first_value;
    void *second_value;
    u8 unknown_0C[8];
    u16 first;
    u16 second;
    u8 unknown_18[4];
} SchedulerDescriptor080DE0E0;

typedef u32 (*TaskCallback)(void *task, void *descriptor, void *payload);

u32 func_080DD9AC(void *task, SchedulerDescriptor080DE0E0 *descriptor,
                  void *payload);
void *func_08005B6C(TaskCallback callback, u16 payload_size,
                  void *descriptor, void *parent);

void *func_080DE0E0(void *first_value, void *second_value, u8 first,
                    u16 second, void *parent)
{
    SchedulerDescriptor080DE0E0 descriptor;

    descriptor.first_value = first_value;
    descriptor.second_value = second_value;
    descriptor.first = first;
    descriptor.second = second;
    return func_08005B6C((TaskCallback)func_080DD9AC, 0xC, &descriptor, parent);
}
