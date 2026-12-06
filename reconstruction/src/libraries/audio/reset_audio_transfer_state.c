#include "ffta/types.h"

enum {
    AUDIO_TRANSFER_READY_TAG = 0x68736d53,
    AUDIO_TRANSFER_RESET_CONTROL = 0xb600,
};

typedef struct {
    u32 tag;
    volatile u8 flags;
} AudioTransferState;

extern AudioTransferState *CurrentAudioTransferState;
extern volatile u16 AudioTransferControl;

void ResetAudioTransferState(void) asm("CoreFrontier_001457FC");

void ResetAudioTransferState(void)
{
    AudioTransferState *state = CurrentAudioTransferState;
    u32 tag = state->tag;

    if (tag != AUDIO_TRANSFER_READY_TAG) {
        AudioTransferControl = AUDIO_TRANSFER_RESET_CONTROL;
        state->flags = 0;
        state->tag = tag - 10;
    }
}
