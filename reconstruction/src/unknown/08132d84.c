/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/08132D84.c
 * Original SHA-256: eb0a4fa7ac151fefc53d38750ce1ed47cfd0f4fc256d3da5a6c809e039830531
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
#include "abi/upstream/shubshub/ffta.h"

extern u32 func_08002804(void);

/* 0x08132D84..0x08132DDC: complete 88-byte owner. */
void func_08132D84(u32 *values, s32 count, s32 passes)
{
    s32 pass;
    s32 index;

    for (pass = 0; pass < passes; pass++) {
        for (index = 0; index < count; index++) {
            s32 selected = (s16)func_08002804() % count;

            if (selected != index) {
                u32 temporary = values[index];

                values[index] = values[selected];
                values[selected] = temporary;
            }
        }
    }
}
