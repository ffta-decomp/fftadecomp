#include "ffta/types.h"

enum {
    AUDIO_DMA_REPEAT_MASK = 0x02000000,
    AUDIO_READY_SIGNATURE = 0x68736d53,
    AUDIO_DEFAULT_CHANNEL_COUNT = 8,
    AUDIO_DEFAULT_MASTER_VOLUME = 15,
    AUDIO_INITIAL_RATE_MODE = 0x00040000,
};
typedef void (*AudioCallback)(void);

struct SoundInfo {
    u32 ident;
    u8 field04;
    u8 field05;
    u8 channel_count;
    u8 master_volume;
    u8 unknown08[32];
    AudioCallback cgb_sound;
    AudioCallback cgb_osc_off;
    AudioCallback midi_key_to_cgb_frequency;
    u32 *dispatch;
    AudioCallback callback56;
    AudioCallback callback60;
    u8 unknown64[784];
    u8 pcm[1584];
};
typedef char SoundInfoExtent[(sizeof(struct SoundInfo)==2432)?1:-1];
typedef char PcmOffset[((u32)&((struct SoundInfo *)0)->pcm==848)?1:-1];

extern struct SoundInfo *volatile CurrentAudioSoundInfo __asm__("data_03007FF0");
extern void CpuSetAudioInit(const u32 *source, void *destination, u32 control) __asm__("RetailCall_0814186c");
extern void CopyAudioCommandHandlers(u32 *destination) __asm__("RetailCall_0814492c");
extern void SetAudioSampleFrequency(u32 mode) __asm__("RetailCall_08145608");
extern void AudioCallback_08144E08(void);
extern void AudioCallback_081465E4(void);
extern u32 AudioDispatchTable[36];

#define IO8(address) (*(volatile u8 *)(address))
#define IO16(address) (*(volatile u16 *)(address))
#define IO32(address) (*(volatile u32 *)(address))

/* The original captures this input across calls. The fixed SoundInfo pointer
 * is published before the fill; it is not reloaded as a replacement input.
 * The stack zero is one real word, and the helper control owns its extent. */
void InitializeAudioSoundInfo(struct SoundInfo *info) __asm__("CoreLibrary42_0014553C");

void InitializeAudioSoundInfo(struct SoundInfo *info)
{
    u32 clear;
    info->ident = 0;
    if (IO32(0x040000c4) & AUDIO_DMA_REPEAT_MASK)
        IO32(0x040000c4) = 0x84400004;
    IO16(0x040000c6) = 0x0400;
    IO16(0x04000084) = 0x008f;
    IO16(0x04000082) = 0x0b0e;
    IO8(0x04000089) = (IO8(0x04000089) & 0x3f) | 0x40;
    IO32(0x040000bc) = (u32)info->pcm;
    IO32(0x040000c0) = 0x040000a0;
    CurrentAudioSoundInfo = info;
    clear = 0;
    CpuSetAudioInit(&clear, info, 0x05000260);
    info->channel_count = AUDIO_DEFAULT_CHANNEL_COUNT;
    info->master_volume = AUDIO_DEFAULT_MASTER_VOLUME;
    info->callback56 = AudioCallback_08144E08;
    info->cgb_sound = AudioCallback_081465E4;
    info->cgb_osc_off = AudioCallback_081465E4;
    info->midi_key_to_cgb_frequency = AudioCallback_081465E4;
    info->callback60 = AudioCallback_081465E4;
    CopyAudioCommandHandlers(AudioDispatchTable);
    info->dispatch = AudioDispatchTable;
    SetAudioSampleFrequency(AUDIO_INITIAL_RATE_MODE);
    info->ident = AUDIO_READY_SIGNATURE;
}
