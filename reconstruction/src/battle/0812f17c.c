/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ece7856b4816550174d46a7e6e9b246a5a70a54c
 * Original file: src/0812F17C.c
 * Original SHA-256: a2fd7a5f8e1ae1c48ac41e7d8f7de5decfb26fb42d45d6538d605bca45103c67
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred. Local verification recorded in data/upstream-imports.json.
 */
#include "abi/interfaces/08001fec_bindings.h"

extern u8 IsUnitStateE8Bit2Set(void *unit) __asm__("func_080CD8CC");

/* The callee tests bit 2 at unit +0xE8; no wider state meaning is assumed. */
u8 ReadNormalizedUnitStateE8Bit2(void *unit) __asm__("func_0812F17C");
u8 ReadNormalizedUnitStateE8Bit2(void *unit)
{
    if (IsUnitStateE8Bit2Set(unit) != 0)
        return 1;
    return 0;
}
