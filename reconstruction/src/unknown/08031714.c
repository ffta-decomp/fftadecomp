/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/08031714.c
 * Original SHA-256: ceba84fd15f4b4cc05a5cbc13a9525643354ee9efaf6e8a6a083f30793f12408
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
#include "abi/upstream/shubshub/ffta.h"

extern u8 data_030027A4;

/* 08031714..08031720: 01 49 FE 20 08 70 70 47 A4 27 00 03. */
void func_08031714(void)
{
    data_030027A4 = 0xFE;
}
