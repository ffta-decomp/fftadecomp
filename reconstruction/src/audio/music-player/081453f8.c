/* Original-operation recovery, informed by retained MP2K MPlayExtender source.
 * Source identities and adaptation: data/source-origins/081453f8.json. */
#include "ffta/types.h"

enum {
    AUDIO_READY_SIGNATURE = 0x68736D53,
    AUDIO_HANDLER_MEMORY_ACCESS = 8,
    AUDIO_HANDLER_LFO_SPEED = 17,
    AUDIO_HANDLER_MODULATION = 19,
    AUDIO_HANDLER_EXTENDED_COMMAND = 28,
    AUDIO_HANDLER_END_TIE = 29,
    AUDIO_HANDLER_SAMPLE_FREQUENCY = 30,
    AUDIO_HANDLER_TRACK_STOP = 31,
    AUDIO_HANDLER_FADE_OUT = 32,
    AUDIO_HANDLER_TRACK_VOLUME_PITCH = 33,
};

typedef void (*AudioRoutine)();
typedef struct {
    u8 flags;
    u8 type;
    u8 unknown02[26];
    u8 pan_mask;
    u8 unknown1d[35];
} CgbAudioChannel;
typedef struct {
    u32 ident;
    u8 unknown04[8];
    u8 max_lines;
    u8 unknown0d[15];
    CgbAudioChannel *cgb_channels;
    u8 unknown20[8];
    AudioRoutine cgb_sound;
    AudioRoutine cgb_osc_off;
    AudioRoutine midi_key_to_cgb_freq;
} CgbSoundInfo;
typedef char CgbChannelStride[(sizeof(CgbAudioChannel)==64)?1:-1];
typedef char CgbInfoPrefix[(sizeof(CgbSoundInfo)==52)?1:-1];

extern CgbSoundInfo *CurrentAudioSoundInfo __asm__("data_03007FF0");
extern AudioRoutine AudioCommandHandlers[];
extern char AudioMaximumLines[];
extern void AudioMemacc(), AudioLfos(), AudioMod(), AudioXcmd(), AudioEndtie();
extern void AudioSampleFreqSet(), AudioTrackStop(), AudioFadeOutBody(), AudioTrackVolPitchSet();
extern void AudioCgbSound(), AudioCgbOscOff(), AudioMidiKeyToCgbFreq();
extern void CpuSetAudioInit(const void *, void *, u32);
void InstallCgbAudioExtension(CgbAudioChannel *) asm("CoreLibrary42_001453F8");

void InstallCgbAudioExtension(CgbAudioChannel *channels)
{
    CgbSoundInfo *info;
    u32 ident;
    u32 zero;

    *(volatile u16 *)0x04000084 = 0x8F;
    *(volatile u16 *)0x04000080 = 0;
    *(volatile u8 *)0x04000063 = 8;
    *(volatile u8 *)0x04000069 = 8;
    *(volatile u8 *)0x04000079 = 8;
    *(volatile u8 *)0x04000065 = 0x80;
    *(volatile u8 *)0x0400006D = 0x80;
    *(volatile u8 *)0x0400007D = 0x80;
    *(volatile u8 *)0x04000070 = 0;
    *(volatile u8 *)0x04000080 = 0x77;

    info = CurrentAudioSoundInfo;
    ident = info->ident;
    if (ident != AUDIO_READY_SIGNATURE)
        return;
    info->ident++;
    AudioCommandHandlers[AUDIO_HANDLER_MEMORY_ACCESS] = AudioMemacc;
    AudioCommandHandlers[AUDIO_HANDLER_LFO_SPEED] = AudioLfos;
    AudioCommandHandlers[AUDIO_HANDLER_MODULATION] = AudioMod;
    AudioCommandHandlers[AUDIO_HANDLER_EXTENDED_COMMAND] = AudioXcmd;
    AudioCommandHandlers[AUDIO_HANDLER_END_TIE] = AudioEndtie;
    AudioCommandHandlers[AUDIO_HANDLER_SAMPLE_FREQUENCY] = AudioSampleFreqSet;
    AudioCommandHandlers[AUDIO_HANDLER_TRACK_STOP] = AudioTrackStop;
    AudioCommandHandlers[AUDIO_HANDLER_FADE_OUT] = AudioFadeOutBody;
    AudioCommandHandlers[AUDIO_HANDLER_TRACK_VOLUME_PITCH] = AudioTrackVolPitchSet;
    info->cgb_channels = channels;
    info->cgb_sound = AudioCgbSound;
    info->cgb_osc_off = AudioCgbOscOff;
    info->midi_key_to_cgb_freq = AudioMidiKeyToCgbFreq;
    info->max_lines = (u32)AudioMaximumLines;
    zero = 0;
    CpuSetAudioInit(&zero, channels, 0x05000040);
    channels[0].type = 1;
    channels[0].pan_mask = 0x11;
    channels[1].type = 2;
    channels[1].pan_mask = 0x22;
    channels[2].type = 3;
    channels[2].pan_mask = 0x44;
    channels[3].type = 4;
    channels[3].pan_mask = 0x88;
    info->ident = ident;
}
