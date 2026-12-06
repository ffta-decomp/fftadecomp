/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/080D8A98.c
 * Original SHA-256: 14fd7b92250a0f25ce717685cda013925e9aa13cf8273d84a591b6667c6911d8
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
#include "abi/upstream/shubshub/ffta.h"

extern void func_0801E6F0(u16 *first, u16 *second);

/* Complete target: [0x080D8A98, 0x080D8ACA), 50 bytes. */
void func_080D8A98(u16 *first_output, u16 *second_output)
{
    u16 first, second;

    func_0801E6F0(&first, &second);
    *first_output = (first & 7) + 8;
    *second_output = (second & 7) + 0x30;
}
