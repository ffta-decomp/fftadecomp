#include "abi/upstream/shubshub/headers-bad4d0d19d61/ffta.h" /* Imported from https://github.com/shubshub/fftadecomp; commit e1149cf7e771448e8d531abeded13923916237fc; src/080DFB0C.c; SHA256 3450f85e0de48762b41eb3e36ac4a865bb9d95ca0b86d3724c51b78ccbe512a7; upstream contributors; original notices retained; no additional license grant inferred. */

typedef struct {
    u16 tick;
    u8 channels[2];
    u16 commands[2];
} SequenceEvent;

typedef struct {
    u8 count;
    u8 channel;
    u16 delay;
    u16 flags;
    u16 unknown_06;
    const SequenceEvent *events;
} SequenceParameters;

typedef struct {
    u16 phase;
    u16 unknown_02;
    SequenceParameters *parameters;
    u8 unknown_08[0x14];
} SequenceDescriptor;

typedef struct {
    u8 count;
    u8 cursor;
    u8 channel;
    u8 unknown_03;
    u16 tick;
    u16 delay;
    u16 flags;
    u16 unknown_0a;
    const SequenceEvent *events;
} SequencePayload;

void DispatchEnabledDefinition(u16 value) __asm__("func_08141520");
void StartSequencePlayerSong(s32 player_id, u16 song_id) __asm__("func_08141570");
void FadeSequencePlayerIn(u8 channel, u16 duration) __asm__("func_080DFE74");
void FadeSequencePlayerOut(u8 channel, u16 duration) __asm__("func_080DFE28");
void StopSequencePlayer(u16 channel) __asm__("func_0814164C");

/* 0x080DFB0C - 416 bytes, including the middle and trailing literal
 * pools.
 * Target: f0b557464e464546e0b48946151c0988012900d1bae0012902dc002905d0b5e0
 *         8020400081420dd0b0e048464168087828704888e8804878a870888828818868
 *         e860a3e0e888002805d00138e8800004002800d09ae000218a466a7828788446
 *         af88624570d2eb68d100c81800888846b84269d81e1cac78881900883b1c9842
 *         57d10026e86842461118700008188288002a40d089198878002800d0041c094b
 *         181c011c1140f0231b02181c0240002a01d0002c2fd0002c06d1081c61f0aafc
 *         29e00000ff0f0000002a21d080208001824212d0824204dc80204001824205d0
 *         19e0c020800182420ed014e0002900d12021201c00f038f90de0002900d12021
 *         201c00f00bf906e0201c61f019fd02e0201c61f0a7fc701c0006060e012eb1d9
 *         0120824668780130687029788c46af880ae0501c0006020e624505d2d1008819
 *         00888846984296d9781ca880298902200840002804d05246002a01d00020a880
 *         687860450bd104200840002803d003204b4618800ae002204946088006e00120
 *         0840002802d005484a461080002038bc9846a146aa46f0bc02bc084701010000
 */
enum AudioSequencePhase {
    AUDIO_SEQUENCE_INITIALIZE = 0,
    AUDIO_SEQUENCE_IDLE = 1,
    AUDIO_SEQUENCE_COMPLETE = 2,
    AUDIO_SEQUENCE_REQUEST_REMOVAL = 3,
    AUDIO_SEQUENCE_PROCESS_TICK = 0x100,
    AUDIO_SEQUENCE_PAUSED = 0x101,
};

enum AudioSequenceFlag {
    AUDIO_SEQUENCE_PAUSE_AFTER_TICK = 1,
    AUDIO_SEQUENCE_RESET_TICK_AFTER_EVENT = 2,
    AUDIO_SEQUENCE_REMOVE_ON_COMPLETE = 4
};

enum AudioSequenceCommand {
    AUDIO_SEQUENCE_COMMAND_VALUE_MASK = 0x0FFF,
    AUDIO_SEQUENCE_COMMAND_KIND_MASK = 0xF000,
    AUDIO_SEQUENCE_PLAY_SONG = 0,
    AUDIO_SEQUENCE_FADE_IN = 0x1000,
    AUDIO_SEQUENCE_FADE_OUT = 0x2000,
    AUDIO_SEQUENCE_STOP = 0x3000
};

u32 StepTimedAudioCommandSequence(void *task, SequenceDescriptor *descriptor,
                                   SequencePayload *payload) __asm__("func_080DFB0C");
u32 StepTimedAudioCommandSequence(void *task, SequenceDescriptor *descriptor,
                                   SequencePayload *payload)
{
    SequenceParameters *parameters;
    u8 scan_index;
    u8 slot;
    u8 channel;
    u8 processed;
    u16 kind;
    u16 value;

    switch (descriptor->phase) {
    case AUDIO_SEQUENCE_INITIALIZE:
        parameters = descriptor->parameters;
        payload->count = parameters->count;
        payload->delay = parameters->delay;
        payload->channel = parameters->channel;
        payload->flags = parameters->flags;
        payload->events = parameters->events;
        break;
    case AUDIO_SEQUENCE_IDLE:
        break;
    case AUDIO_SEQUENCE_PROCESS_TICK:
        if (payload->delay != 0) {
            payload->delay--;
            if (payload->delay != 0)
                break;
        }
        processed = 0;
        for (scan_index = payload->cursor;
             scan_index < payload->count &&
             payload->events[scan_index].tick <= payload->tick;
             scan_index++) {
            channel = payload->channel;
            if (payload->events[scan_index].tick == payload->tick) {
                for (slot = 0; slot < 2; slot++) {
                    if (payload->events[scan_index].commands[slot] != 0) {
                        if (payload->events[scan_index].channels[slot] != 0)
                            channel = payload->events[scan_index].channels[slot];
                        value = payload->events[scan_index].commands[slot] & AUDIO_SEQUENCE_COMMAND_VALUE_MASK;
                        kind = payload->events[scan_index].commands[slot] & AUDIO_SEQUENCE_COMMAND_KIND_MASK;
                        if (kind == AUDIO_SEQUENCE_PLAY_SONG || channel != 0) {
                            if (channel == 0) {
                                DispatchEnabledDefinition(value);
                            } else if (kind != AUDIO_SEQUENCE_PLAY_SONG) {
                                switch (kind) {
                                case AUDIO_SEQUENCE_FADE_IN:
                                    if (value == 0)
                                        value = 0x20;
                                    FadeSequencePlayerIn(channel, value);
                                    break;
                                case AUDIO_SEQUENCE_FADE_OUT:
                                    if (value == 0)
                                        value = 0x20;
                                    FadeSequencePlayerOut(channel, value);
                                    break;
                                case AUDIO_SEQUENCE_STOP:
                                    StopSequencePlayer(channel);
                                    break;
                                }
                            } else {
                                StartSequencePlayerSong(channel, value);
                            }
                        }
                    }
                }
                processed = 1;
                payload->cursor++;
                break;
            }
        }
        payload->tick++;
        if ((payload->flags & AUDIO_SEQUENCE_RESET_TICK_AFTER_EVENT) && processed)
            payload->tick = 0;
        if (payload->cursor == payload->count) {
            if (payload->flags & AUDIO_SEQUENCE_REMOVE_ON_COMPLETE)
                descriptor->phase = AUDIO_SEQUENCE_REQUEST_REMOVAL;
            else
                descriptor->phase = AUDIO_SEQUENCE_COMPLETE;
        } else if (payload->flags & AUDIO_SEQUENCE_PAUSE_AFTER_TICK) {
            descriptor->phase = AUDIO_SEQUENCE_PAUSED;
        }
        break;
    }
    return 0;
}
