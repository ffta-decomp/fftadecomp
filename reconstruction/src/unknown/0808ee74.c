/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/0808EE74.c
 * Original SHA-256: 16297b5801f0a5c16684a4bf5d5d6f50173d7250771b0d53375447be0230dc8c
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
#include "abi/upstream/shubshub/ffta.h"

extern u8 data_02003CB0[];
extern u8 data_06000020[];
extern const u8 data_08393FC0[];
extern void func_080CB9E0(void *object, u32 value);
extern void func_0814186C(const void *source, void *destination, u32 control);

/* Complete target: 0808EE74..0808EEB4, 64 bytes including literals. */
void func_0808EE74(void)
{
    u8 *buffer = data_02003CB0;
    u8 *destination = data_06000020;
    s32 count = 42;
    s32 index = 0;

    do {
        func_080CB9E0(buffer, data_08393FC0[index]);
        func_0814186C(buffer, destination, 0x80);
        destination += 0x100;
        index++;
    } while (index < count);
}
