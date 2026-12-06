/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/08023AA0.c
 * Original SHA-256: 30a66305aa54e9f295650ad622552e08da899bafe9e9083e089487d56af2cc55
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
#include "abi/upstream/shubshub/ffta.h"

enum PairedRecordPanelPhase {
    RECORD_PANEL_INITIALIZE = 0,
    RECORD_PANEL_POLL = 1
};

typedef struct PairedRecordPanelCallerState {
    u8 state;
    u8 active;
    u8 phase;
    u8 sound;
    u16 selection;
    u8 mode;
} PairedRecordPanelCallerState;

extern PairedRecordPanelCallerState gPairedRecordPanelCallerState __asm__("g_state_0200F390");
extern void InitializePairedRecordSelectionPanel(u32 size) __asm__("func_0802F400");
extern s16 PollPairedRecordSelectionPanel(void) __asm__("func_0802F560");

/* 08023AA0..08023AF4: 84 bytes, 35 instructions. */
u32 StepPairedRecordSelectionPanel(void) __asm__("func_08023AA0");
u32 StepPairedRecordSelectionPanel(void)
{
    switch (gPairedRecordPanelCallerState.mode) {
    case RECORD_PANEL_INITIALIZE:
        InitializePairedRecordSelectionPanel(0x1c00);
        gPairedRecordPanelCallerState.mode = RECORD_PANEL_POLL;
        break;
    case RECORD_PANEL_POLL:
        {
            s16 result;

            if ((result = PollPairedRecordSelectionPanel()) != 0) {
                if (result < 0)
                    gPairedRecordPanelCallerState.phase = 0x80;
                else
                    gPairedRecordPanelCallerState.phase = 0;
                gPairedRecordPanelCallerState.active = 0;
                return 1;
            }
        }
        break;
    }
    return 0x14;
}
