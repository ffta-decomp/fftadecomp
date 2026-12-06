/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/080BCA08.c
 * Original SHA-256: f0456f981d0cb8e636ec294aef25ebcf71344b457caf6debe5c9e0ed1dd76053
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
#include "abi/upstream/shubshub/ffta.h"

typedef struct {
    u32 value;
    u32 unknown_04;
    u16 current;
    u16 count;
    u16 history[34];
} State080BC3B0;

extern void func_080BC3B0(State080BC3B0 *state, u32 value);

/* Complete [0x080BCA08, 0x080BCA12): 10 bytes. */
void func_080BCA08(State080BC3B0 *state, u32 value)
{
    func_080BC3B0(state, value);
}
