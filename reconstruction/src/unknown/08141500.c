/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/08141500.c
 * Original SHA-256: 90b01ff01833bc5a1ad5da82b8f6741103d8036a917be18278de41a2b46cc850
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
#include "abi/upstream/shubshub/ffta.h"

extern u8 data_020084D8;

/* 0x08141500..0x08141514: 20 complete bytes.
 * Target: 03480178022008400006000e70470000d8840002.
 */
u8 func_08141500(void)
{
    return data_020084D8 & 2;
}
