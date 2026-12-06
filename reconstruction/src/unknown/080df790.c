/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/080DF790.c
 * Original SHA-256: 3bd3ef2f9837dc144d16f313a9fc919777e1687657c2920b916854aed212c021
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
#include "abi/upstream/shubshub/ffta.h"

extern void func_08005BA8(void *object, u16 value);

/* 0x080DF790..0x080DF7A0:
 * 00 B5 02 49 26 F7 08 FA 01 BC 00 47 03 01 00 00. */
void func_080DF790(void *object)
{
    func_08005BA8(object, 0x103);
}
