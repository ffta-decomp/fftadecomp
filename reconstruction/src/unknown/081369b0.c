/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/081369B0.c
 * Original SHA-256: 1662e380806e5277c396dde871b238ef38823cb4251963dc1919676f4408e5c8
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
#include "abi/upstream/shubshub/ffta.h"

/* Target: [0x081369B0, 0x081369EC), 60 bytes, 29 instructions. */
s32 func_081369B0(s16 start, s16 end, u16 duration, u16 elapsed)
{
    if (elapsed >= duration)
        return end;
    start += (end - start) * elapsed / duration;
    return start;
}
