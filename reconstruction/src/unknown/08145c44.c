#include "ffta/types.h"

typedef struct {
    u8 reserved_00[2];
    volatile u8 left;
    volatile u8 right;
    u8 reserved_04[2];
    u8 gain;
    u8 reserved_07[3];
    u8 level;
    u8 reserved_11[14];
    u8 scaled;
    u8 reserved_26;
    u8 channels;
    u8 channel_mask;
} AudioChannelBalance;

void UpdateAudioChannelBalance(AudioChannelBalance *balance)
    asm("CoreLibrary42_00145C44");

void UpdateAudioChannelBalance(AudioChannelBalance *input)
{
    register AudioChannelBalance *balance asm ("r1") = input;
    u32 left;
    register u32 right asm ("r2");
    register u32 lifted_left asm ("r2");
    register u32 left_phase asm ("r0");
    register u32 right_at_entry asm ("r3");
    register u32 lifted_right asm ("r0");
    register u32 reloaded_left asm ("r3");
    register u32 sum asm ("r0");
    register u32 gain asm ("r2");
    register u32 level asm ("r3");
    register s32 scaled asm ("r0");
    register u32 mask asm ("r0");
    register u32 channel_bits asm ("r2");

    asm ("" : "+r" (balance));
    left_phase = balance->left;
    asm ("" : "+r" (left_phase));
    lifted_left = left_phase << 24;
    asm ("" : "+r" (lifted_left));
    left = lifted_left >> 24;
    right_at_entry = balance->right;
    asm ("" : "+r" (right_at_entry));
    lifted_right = right_at_entry << 24;
    asm ("" : "+r" (lifted_right));
    right_at_entry = lifted_right >> 24;
    asm ("" : "+r" (right_at_entry));

    if (left >= right_at_entry) {
        left_phase = lifted_left >> 25;
        asm ("" : "+r" (left_phase));
        if (left_phase < right_at_entry)
            goto both_channels;
        balance->channels = 0x0f;
        asm ("" : "+r" (balance));
        goto one_channel;
    }

    if ((lifted_right >> 25) < left)
        goto both_channels;
    balance->channels = 0xf0;
    goto one_channel;

both_channels:
    balance->channels = 0xff;
    right = balance->right;
    asm ("" : "+r" (right));
    reloaded_left = balance->left;
    asm ("" : "+r" (reloaded_left));
    sum = (right + reloaded_left) >> 4;
    goto write_level;

one_channel:
    right = balance->right;
    asm ("" : "+r" (right));
    reloaded_left = balance->left;
    asm ("" : "+r" (reloaded_left));
    sum = (right + reloaded_left) >> 4;
    balance->level = sum;
    if (sum <= 15)
        goto scale;
    sum = 15;

write_level:
    balance->level = sum;

scale:
    gain = balance->gain;
    asm ("" : "+r" (gain));
    level = balance->level;
    asm ("" : "+r" (level));
    scaled = gain;
    asm ("" : "+r" (scaled));
    scaled *= (s32)level;
    scaled += 15;
    balance->scaled = scaled >> 4;

    mask = balance->channel_mask;
    asm volatile ("" : : "r" (mask));
    channel_bits = balance->channels;
    asm ("" : "+r" (channel_bits));
    mask &= channel_bits;
    asm ("" : "+r" (mask));
    balance->channels = mask;
}
