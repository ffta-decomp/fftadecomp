/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 11946243ba373da48154ed04cb3bb31e52dad97b
 * Original file: src/080586E0.c
 * Original SHA-256: 3c55a019161fe1a461fb82d980bdbb0a53351d9229f988ac00c3cd42f851418d
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred.
 */
#include "abi/interfaces/08001fec_bindings.h"

extern void func_0814186C(const void *source, void *destination, u32 control);
extern void func_0802ACA0(u16 *entries, u16 first, u8 palette, u16 count);

/* Complete target: 080586E0..0805871C, 60 bytes including the literal. */
void func_080586E0(u16 *entries)
{
    u16 zero;
    u16 *source = &zero;

    *source = 0;
    func_0814186C(source, entries, 0x01000014);
    func_0802ACA0(entries, 0xC0, 8, 10);
    func_0802ACA0(entries + 10, 0xCA, 8, 10);
}
