/* 0x080098C4..0x080098F4: run the four registered callback slots (48 bytes). */
#include "abi/upstream/shubshub/headers-bad4d0d19d61/ffta.h" /* Imported from https://github.com/shubshub/fftadecomp; commit e1149cf7e771448e8d531abeded13923916237fc; src/080098C4.c; SHA256 3429b657429d4b804d9c1546c6481494b76550ca3ff4df67653d68030e1e16a9; upstream contributors; original notices retained; no additional license grant inferred. */

typedef u16 (*TaskCallback)(u32 context);

/* Four two-word records: [0] context, [1] callback (func_080098F4 fills them). */
extern u32 g_state_03000890[][2];

void func_080098C4(u8 outer_index, u8 *outer_flag)
{
    s32 index;

    for (index = 0; index < 4; index++) {
        u32 *record = g_state_03000890[index];

        if (record[1] != 0 && ((TaskCallback)record[1])(record[0]) != 0)
            record[1] = 0;
    }
}
