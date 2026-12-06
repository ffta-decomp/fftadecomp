/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/0813FB68.c
 * Original SHA-256: 76f2c09da8d6b8194f89862a1beb17062114606ddd6abbfac0ea049c4eb32f64
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
#include "abi/upstream/shubshub/ffta.h"

extern u16 data_03003860[];

/* Complete [0x0813FB68, 0x0813FB7C): 20 bytes, 7 reachable Thumb instructions.
 * 00040349c00b4018002101807047000060380003
 */
void func_0813FB68(u16 index)
{
    data_03003860[index] = 0;
}
