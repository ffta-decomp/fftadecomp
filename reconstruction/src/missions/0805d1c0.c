/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/0805D1C0.c
 * Original SHA-256: c066038e1622bb33bcc4496f81773ee0b887e6c5c212345647cbecdd2333b696
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
#include "abi/upstream/shubshub/ffta.h"

/* 0x0805D1C0..0x0805D23C: 124 bytes. */
typedef struct {
    u8 record_id;
    u8 flags;
    u16 mission_id;
} MissionStatusRecord;

typedef struct {
    u8 unknown_00[0x11AA];
    u8 status_count;
    u8 unknown_11AB[0x9D];
    MissionStatusRecord *status_records[0];
} MissionStatusSelection;

extern MissionStatusSelection *data_0200F448;
extern u32 func_080C9540(u32);

u32 QueryNextMissionState(u8 option) __asm__("func_0805D1C0");
u32 QueryNextMissionState(u8 option)
{
    int i = 0;
    MissionStatusSelection *state = data_0200F448;

    for (; i < 2; i++) {
        MissionStatusRecord *entry = state->status_records[state->status_count + i];

        if (entry && entry->mission_id && (entry->flags & 1))
            return 0x54;
    }
    if (!(u8)func_080C9540(0x202) && option)
        return 0x58;
    if (!(u8)func_080C9540(0x202))
        return 0x59;
    return 0x4D;
}
