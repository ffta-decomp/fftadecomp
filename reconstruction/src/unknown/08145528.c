#define ADDRESS_02008EEC 0x02008EEC
/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/08145528.c
 * Original SHA-256: 8838dd94564aa162f9e06a3747138710c8f690355734471d3e91a66030eae77e
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
/* func_08145528 - 0x08145528, 14 bytes
 *
 * MATCHED byte-for-byte with: agbcc -mthumb-interwork -O2
 *   target  00b5 0349 0968 fcf7 8bfe 01bc 0047
 *
 * Dispatches to the callback word kept in EWRAM at 0x02008EEC and hands the
 * caller's argument straight through in r0.  The call is agbcc's indirect-call
 * thunk: `bl _call_via_r1`, the `bx r1` veneer at 0x08142248, so the callee
 * address never appears in the source.  func_08145514 is the same shape with
 * the previous word, 0x02008EE8.
 */

#include "abi/upstream/shubshub/ffta.h"

void func_08145528(void *arg)
{
    ((void (*)(void *))*(u32 *)ADDRESS_02008EEC)(arg);
}
