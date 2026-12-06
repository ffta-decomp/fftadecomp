/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/080CC0DC.c
 * Original SHA-256: 63b8f6064e7d66d06b14ad4ceb4252cae255a64c1c9172f627d869673fa40e2b
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
#include "abi/upstream/shubshub/ffta.h"

extern u8 g_state_02000000[];
extern u32 func_08002804(void);

/* Complete target: [0x080CC0DC, 0x080CC198), 188 bytes. */
void InitializeActiveAndUpcomingCategoryPairs(void) __asm__("func_080CC0DC");
void InitializeActiveAndUpcomingCategoryPairs(void)
{
    do {
        g_state_02000000[0x2E5E] = (s16)func_08002804() % 9 + 1;
    } while (g_state_02000000[0x2E5E] == 3 || g_state_02000000[0x2E5E] == 5);

    /* Preserve the native retry checks of the other pair's byte0x2E61. */
    do {
        g_state_02000000[0x2E5F] = (s16)func_08002804() % 9 + 1;
    } while (g_state_02000000[0x2E5F] == g_state_02000000[0x2E5E] ||
             g_state_02000000[0x2E61] == 3 || g_state_02000000[0x2E61] == 5);

    do {
        g_state_02000000[0x2E60] = (s16)func_08002804() % 9 + 1;
    } while (g_state_02000000[0x2E60] == 3 || g_state_02000000[0x2E60] == 5);

    do {
        g_state_02000000[0x2E61] = (s16)func_08002804() % 9 + 1;
    } while (g_state_02000000[0x2E61] == g_state_02000000[0x2E60] ||
             g_state_02000000[0x2E61] == 3 || g_state_02000000[0x2E61] == 5);
}
