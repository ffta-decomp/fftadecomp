/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/0800D8F8.c
 * Original SHA-256: cdc65ff300cf8b895249689f7f3f3f49d76332e96b3e0c134cc96e7b9e4abea7
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
#include "abi/upstream/shubshub/ffta.h"

/* Target: complete [0x0800D8F8, 0x0800D95C), 100 bytes. */
typedef struct {
    u16 values[160];
} ValueRow;

extern ValueRow *func_0800C614(void *object);
extern void func_0800C64C(void *object);

void func_0800D8F8(void *object, u8 mode, u8 row, u8 index, u16 value)
{
    ValueRow *values = 0;

    switch (mode) {
    case 0:
        values = func_0800C614(object);
        break;
    case 1:
        values = func_0800C614(object) + row;
        break;
    case 2:
        values = func_0800C614(object) + row;
        break;
    }
    values->values[index] = value;
    func_0800C64C(object);
}
