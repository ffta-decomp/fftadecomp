/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: b787571731c1d91846a29da77a5dae50e217db45
 * Original file: src/08022044.c
 * Original SHA-256: 74059b8468b074df68496747911cf43eee14770913a58b2ff74aa69b2370373f
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred.
 */
#include "abi/interfaces/08001fec_bindings.h"

typedef struct {
    u8 unknown_00[8];
    void *entries;
} Owner08022044;

int func_08022194(void *entry, u8 *result);
void func_080C7CC0(void *entries, int (*callback)(void *, u8 *), u8 *result);

/* 0x08022044: 36 bytes, including alignment and the callback literal. */
u8 func_08022044(Owner08022044 *owner)
{
    u8 result = 1;

    func_080C7CC0(owner->entries, func_08022194, &result);
    return result;
}
