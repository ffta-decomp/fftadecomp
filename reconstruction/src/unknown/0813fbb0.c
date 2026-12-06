/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 11946243ba373da48154ed04cb3bb31e52dad97b
 * Original file: src/0813FBB0.c
 * Original SHA-256: 8e7f39d801382b00a3bb0c4da9467b75ca0b7e3ff907cf066f4c67430648d712
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred.
 */
#include "abi/interfaces/08001fec_bindings.h"

/* The complete wrapper passes R0-R2 to SWI 0x0B.  This conditional call
 * view does not assert BIOS effects or destination bounds. */
extern void func_0814186C(const void *source, void *destination, u32 control);

/* 0813FBB0: complete 36-byte target, 15 instructions and one literal. */
void func_0813FBB0(void *destination, u16 value, u16 bank)
{
    u16 fill = value | (bank << 12);
    func_0814186C(&fill, destination, 0x01000400);
}
