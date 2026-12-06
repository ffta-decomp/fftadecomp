/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/080D499C.c
 * Original SHA-256: edbe5606834c2cdcec07ec1f0b7b8d3837e44c852fd7f09813c0bae9a3d9df8e
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
#include "abi/upstream/shubshub/ffta.h"

extern u16 g_control_flags_03000940[];

/* Complete 080D499C..080D49FC: 96 bytes including the shadow-state literal. */
s16 func_080D499C(u8 background, u8 coordinate)
{
    s16 offsets[4][2] = {
        {g_control_flags_03000940[5], g_control_flags_03000940[6]},
        {g_control_flags_03000940[7], g_control_flags_03000940[8]},
        {g_control_flags_03000940[9], g_control_flags_03000940[10]},
        {g_control_flags_03000940[11], g_control_flags_03000940[12]}
    };

    return offsets[background][coordinate];
}
