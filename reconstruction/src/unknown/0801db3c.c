/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 1a8ef98ec0da7580594f2600c08727d82376610c
 * Original file: src/0801DB3C.c
 * Original SHA-256: 717eb6ef1ca52d1961da02666d67f2123ac3a36b45cc124d378530284355527d
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred.
 */
#include "ffta.h"

typedef struct {
    u8 unknown_00[0x10];
    u8 field_10;
    u8 unknown_11;
    u16 field_12;
} State0801DB3C;

extern State0801DB3C data_02007F10;
extern u16 data_03003860;
extern u16 data_02008390[];
extern void func_08000D48(u32 channel, const void *source,
                          void *destination, u32 control);

/* Target [0x0801DB3C, 0x0801DB78), 60 complete bytes:
 */
void func_0801DB3C(void)
{
    if (data_02007F10.field_12 != 0xFF) {
        data_03003860 = data_02008390[0];
        func_08000D48(2, data_02008390 + 1, (void *)0x05000000, 0x20400001);
        data_02007F10.field_10 = 1;
    }
}
