/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/08006970.c
 * Original SHA-256: 29e276476b6d3deb1079e0bbc2af3d34857224d4e2f1caff5f28b2789d3f413d
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
/* 0x08006970: 64 target bytes, including the callback literal at 0x080069AC. */
#include "abi/upstream/shubshub/ffta.h"

typedef struct TransitionEvent {
    u16 state;
    u8 unknown_02[0x12];
    u16 initial;
    u16 target;
    s16 duration;
} TransitionEvent;

typedef struct TransitionPayload TransitionPayload;
typedef u32 (*TaskCallback)(void *task, void *descriptor, void *payload);

u32 func_0800664C(void *task, TransitionEvent *event, TransitionPayload *payload);
void *func_08005B6C(TaskCallback callback, u16 payload_size,
                  void *descriptor, void *parent);

void *func_08006970(u8 initial_first, u8 initial_second,
                  u8 target_first, u8 target_second, u16 duration, void *parent)
{
    TransitionEvent descriptor;

    descriptor.initial = (initial_first << 8) | initial_second;
    descriptor.target = (target_first << 8) | target_second;
    descriptor.duration = duration;
    return func_08005B6C((TaskCallback)func_0800664C, 0x38, &descriptor, parent);
}
