/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/080615C8.c
 * Original SHA-256: 038294c1d4920dd48727fb4f49d151f0c5f62f48c57c61871edb213bd14ba7f6
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
#include "abi/upstream/shubshub/ffta.h"

extern void func_08013404(u32 first, u32 second);
extern void func_080611B0(void);
extern void func_080611D0(void);

/* Complete target: [0x080615C8, 0x080615E0), 24 bytes.
 * 00b503480349b1f719ff01bc00470000b1110608d1110608
 */
void func_080615C8(void)
{
    func_08013404((u32)func_080611B0, (u32)func_080611D0);
}
