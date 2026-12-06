/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/08142750.c
 * Original SHA-256: b3e6aca510107a6ac121caa4b164da938d1190be7fb556feb6e319cb4b1f34a8
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
#include "abi/upstream/shubshub/ffta.h"

/* Complete [0x08142750, 0x0814278A): 58 bytes, 20 instructions. */
extern long long __fixunsdfdi(double value);

long long func_08142750(double value)
{
    if (value < 0)
        return -__fixunsdfdi(-value);
    return __fixunsdfdi(value);
}
