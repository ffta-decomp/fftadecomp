/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/080D8DC0.c
 * Original SHA-256: 4963ba1186490db79521640fd931b9543fc4517ae9dbe557f7a367331523e3a1
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
#include "abi/upstream/shubshub/ffta.h"

extern void func_08141570(u32 mode, u16 id);
extern void func_08141520(u16 id);

/* Complete [0x080D8DC0, 0x080D8E00): 64 bytes, 30 instructions. */
void func_080D8DC0(u16 flags)
{
    u32 mode = 0;

    if (flags & 1)
        return;
    if (flags & 2)
        mode = 1;
    else if (flags & 4)
        mode = 2;
    if (mode != 0)
        func_08141570(mode, 0x8D);
    else
        func_08141520(0x8D);
}
