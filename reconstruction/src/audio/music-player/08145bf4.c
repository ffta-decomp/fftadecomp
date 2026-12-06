/* Upstream reuse/adaptation shubshub/fftadecomp aac1e1343862fc1cfc96148120ca2c6e1336334b
 * src/08145BF4.c. ABI adaptation: no-frame leaf, explicit2B BXLR; mixed. */
#include "ffta/types.h" /* Source reuse: shubshub/fftadecomp aac1e1343862fc1cfc96148120ca2c6e1336334b, src/08145BF4.c; original notices retained, no additional license grant. */

/* Complete [0x08145BF4, 0x08145C44): 80 bytes, 30 instructions plus literal pools.
 * m4a CgbOscOff: silence one CGB sound channel through its envelope and
 * frequency-control registers. */
void SilenceCgbAudioChannel(u8 channel) __asm__("CoreLibrary42_00145BF4");

__attribute__((naked)) void SilenceCgbAudioChannel(u8 channel)
{
    switch (channel) {
    case 1:
        /* plausible: mapped SOUND1CNT_H envelope byte (NR12) is a physical register. */
        *(volatile u8 *)0x04000063 = 8;
        /* plausible: mapped SOUND1CNT_X control byte (NR14) is a physical register. */
        *(volatile u8 *)0x04000065 = 0x80;
        break;
    case 2:
        /* plausible: mapped SOUND2CNT_L envelope byte (NR22) is a physical register. */
        *(volatile u8 *)0x04000069 = 8;
        /* plausible: mapped SOUND2CNT_H control byte (NR24) is a physical register. */
        *(volatile u8 *)0x0400006D = 0x80;
        break;
    case 3:
        /* plausible: mapped SOUND3CNT_L enable byte (NR30) is a physical register. */
        *(volatile u8 *)0x04000070 = 0;
        break;
    default:
        /* plausible: mapped SOUND4CNT_L envelope byte (NR42) is a physical register. */
        *(volatile u8 *)0x04000079 = 8;
        /* plausible: mapped SOUND4CNT_H control byte (NR44) is a physical register. */
        *(volatile u8 *)0x0400007D = 0x80;
    }
    /* Native no-frame leaf return; all prior MMIO effects are C volatile stores. */
    asm volatile ("bx lr");
}
