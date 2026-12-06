/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/08142124.c
 * Original SHA-256: a18f2291b381d384dd048ae491f43863a68b704286af0d325aab65bbe6396745
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
#include "abi/upstream/shubshub/ffta.h"

/* 0x08142124: complete 36-byte leading-FF budget scan. */
typedef struct {
    u32 unknown_00;
    u32 budget;
} ScanBudget08142124;

extern const ScanBudget08142124 *data_0200F370;

u32 func_08142124(const u8 *bytes)
{
    u32 remaining = data_0200F370->budget;

    while (remaining != 0 && *bytes++ == 0xFF)
        remaining--;
    return remaining;
}
