/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/0808EEB4.c
 * Original SHA-256: 74dd85b53b3b292b8a8b34600e52909b622ff3b845af10d0b68d50b39548281f
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
#include "abi/upstream/shubshub/ffta.h"

extern u16 data_03003860[];
extern void func_08087660(const u16 *source, u16 *destination,
                         u8 divisor, u8 multiplier);

/* Complete [0x0808EEB4, 0x0808EEE8): 52 bytes. */
void func_0808EEB4(void)
{
    u16 *source = data_03003860 + 0xD0;

    func_08087660(source, source - 0xD0, 64, 40);
    func_08087660(source + 16, source - 0xC0, 64, 40);
}
