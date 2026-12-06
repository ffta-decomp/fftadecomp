/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/080D9914.c
 * Original SHA-256: 590556428c114acd5542d478c4082f69886e4abcfdc5e1b97b7cc1a5fc1f92a0
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
#include "abi/upstream/shubshub/ffta.h"

/* 080D9914 .. 080D993C: 40 bytes, including the callback literal. */
typedef u32 (*TaskCallback)(void *task, void *descriptor, void *payload);

extern u32 func_080D9488(void *task, void *descriptor, void *payload);
extern void *func_08005B6C(TaskCallback callback, u16 payload_size,
                         void *descriptor, void *parent);

void *func_080D9914(u8 first, u8 second, void *parent)
{
    u16 descriptor[14];

    descriptor[10] = first;
    descriptor[11] = second;
    return func_08005B6C(func_080D9488, 0xC, descriptor, parent);
}
