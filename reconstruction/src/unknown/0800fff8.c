/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/0800FFF8.c
 * Original SHA-256: bd8197bfa515fb7023f18457dfc5d113cd7aa32bbd56cdc2561b13308b67c2a1
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
#include "abi/upstream/shubshub/ffta.h"

extern u8 data_02009160;

/* Complete target [0x0800FFF8, 0x08010004): 12 bytes. */
void func_0800FFF8(u8 value)
{
    data_02009160 = value;
}
