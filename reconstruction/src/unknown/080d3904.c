/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/080D3904.c
 * Original SHA-256: 788d51441f4f36218ba7169e73f8d6a168e154ce532628c2abeda01ebb3ff480
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
#include "abi/upstream/shubshub/ffta.h"

extern void *data_020159C0;
extern void *func_08005BFC(void *task);

/* 0x080D3904..0x080D3918: 20 bytes, including the global-pointer literal. */
void *func_080D3904(void)
{
    return (u8 *)func_08005BFC(data_020159C0) + 12;
}
