/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ece7856b4816550174d46a7e6e9b246a5a70a54c
 * Original file: src/0805D13C.c
 * Original SHA-256: 5d07a760f3bce725225a03ed08fb96aa2587ce73ff1eee05a89af9a6aa1c794e
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred. Local verification recorded in data/upstream-imports.json.
 */
#include "abi/interfaces/08001fec_bindings.h"

/* 0x0805D13C..0x0805D174: 56 bytes. */
typedef struct {
    u8 unknown_00[0x145C];
    u16 entries[16];
} MissionOperationResultSet;

extern MissionOperationResultSet *gMissionOperationResults __asm__("data_0200F448");

void RemoveMissionOperationResult(u16 mission_id) __asm__("func_0805D13C");

/* The insertion peer uses the same 16 entries at mission context +0x145C.
 * Remove only the first nonzero match; a zero ID leaves the set unchanged. */
void RemoveMissionOperationResult(u16 mission_id)
{
    s32 index;

    for (index = 0; index < 16; index++) {
        if (gMissionOperationResults->entries[index] != 0 && gMissionOperationResults->entries[index] == mission_id) {
            gMissionOperationResults->entries[index] = 0;
            break;
        }
    }
}
