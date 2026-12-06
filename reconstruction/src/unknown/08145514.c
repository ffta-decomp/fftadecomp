#define ADDRESS_02008EE8 0x02008EE8
/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/08145514.c
 * Original SHA-256: a602b612fd22872c6787815e650e0573fc14479362a135c55f7e82c36ce3d712
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
/* func_08145514 - 0x08145514, 14 bytes
 *
 * MATCHED byte-for-byte with: agbcc -mthumb-interwork -O2
 *   target  00b5 0349 0968 fcf7 95fe 01bc 0047
 *
 * Dispatches to the callback word kept in IWRAM at 0x02008EE8 and hands the
 * caller's argument straight through in r0.  The call is agbcc's indirect-call
 * thunk: `bl _call_via_r1`, the `bx r1` veneer at 0x08142248, so the callee
 * address never appears in the source.  func_08145528 is the same shape with
 * the next word, 0x02008EEC.
 */

#include "abi/upstream/shubshub/ffta.h"

void func_08145514(void *arg)
{
    ((void (*)(void *))*(u32 *)ADDRESS_02008EE8)(arg);
}
