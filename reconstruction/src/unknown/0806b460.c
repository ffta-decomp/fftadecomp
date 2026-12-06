/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: b8a0b09c44b4492f398360d67c2bb89e943b7984
 * Original file: src/0806B460.c
 * Original SHA-256: 8d0c5c726d54714b57eaaf247a48678a472e7e9d06aa4272899d00051910d379
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred.
 */
#include "ffta.h"

typedef struct {
    u8 state;
} State0806FE14;

typedef struct {
    u8 unknown_0000[0x1a88];
    u8 context[0x29e4];
    u8 next;
} State0806B460;

typedef struct {
    u8 current;
} Command0806B460;

extern State0806B460 *data_0200F428;
extern u8 func_0806FE14(const State0806FE14 *);
extern void func_08141540(u16);

void func_0806B460(Command0806B460 *command)
{
    u8 *state = &command->current;

    if (func_0806FE14((const State0806FE14 *)data_0200F428->context) == 4) {
        func_08141540(100);
        command->current = 60;
        data_0200F428->next = 23;
    } else if (func_0806FE14((const State0806FE14 *)data_0200F428->context) == 1) {
        func_08141540(104);
        *state = 62;
        data_0200F428->next = 23;
    }
}
