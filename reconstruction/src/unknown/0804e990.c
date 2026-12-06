/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/0804E990.c
 * Original SHA-256: b0616555a2fe0e6ce1941a3a691e47930c1bd6c417ae4ab924366a7fdcf3d4b1
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
#include "abi/upstream/shubshub/ffta.h"

extern u8 *data_0201F548;

/* 0804E990..0804E9A0: 02 48 01 68 01 20 08 70 70 47 00 00 48 F5 01 02. */
void func_0804E990(void)
{
    *data_0201F548 = 1;
}
