/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/08089D64.c
 * Original SHA-256: 12440e69579c496d3bfa8955d050947813c9b95039a173baa6ad981dd3f8aeb5
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
/* Target bytes (20):
 * 03 4a 81 18 09 78 c9 00 40 18 00 79 70 47 00 00
 * 05 01 00 00
 */
#include "abi/upstream/shubshub/ffta.h"

u8 func_08089D64(u8 *object)
{
    object += object[0x105] * 8;
    return object[4];
}
