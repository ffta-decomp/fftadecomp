/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/08003D20.c
 * Original SHA-256: fe3ea2f68990744b21abbac22a32677df682d47fa5d02f6da822b2352ce73510
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
#include "abi/upstream/shubshub/ffta.h"

struct TransferState
{
    u8 unknown_000[2];
    u8 mode;
    u8 unknown_003[0x121];
    u16 status;
    u8 unknown_126[6];
    u16 completed;
    u16 unknown_12E;
    u16 groups;
    u16 unknown_132;
    u16 position;
    u16 unknown_136;
    u16 length;
    u8 unknown_13A[10];
    const void *source;
    void *destination;
};

extern struct TransferState data_030028A0;

/* Target [0x08003D20, 0x08003D9A): 122 bytes, 58 instructions. */
u32 func_08003D20(const void *source, void *destination, u16 length)
{
    struct TransferState *state = &data_030028A0;
    u8 *phase = (u8 *)&state->status;

    if (state->status != 0x101 || state->mode != 3)
        return 0;

    {
    unsigned int progress = 0;

    *phase = 2;
    state->source = source;
    state->destination = destination;
    state->groups = (length + 5) / 6;
    state->length = length;
    state->position = progress;
    state->completed = progress;
    *phase = 5;
    return 1;
    }
}
