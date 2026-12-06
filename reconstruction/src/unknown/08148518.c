/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/08148518.c
 * Original SHA-256: 4345d999510f5e7831e88ab78abd28e7d31f60875e76efcf2bbddd2b9a6d8cf9
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
#include "abi/upstream/shubshub/ffta.h"

void func_08148518(u16 *state)
{
    if (*state == 1)
        *state = 2;
}
