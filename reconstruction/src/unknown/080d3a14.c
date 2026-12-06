/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/080D3A14.c
 * Original SHA-256: 7adc65de86da82272db1899861df72750e43d80554f890aa18be460d21fc29b8
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
#include "abi/upstream/shubshub/ffta.h"

typedef struct {
    u16 unknown_00;
    u16 flags;
} State080D3A14;

extern void *data_020159C0;
extern void *func_08005BFC(void *task);

/* 0x080D3A14..0x080D3A30: 28 bytes, including alignment and the pointer literal. */
void func_080D3A14(void)
{
    State080D3A14 *state = func_08005BFC(data_020159C0);

    state->flags |= 0x20;
}
