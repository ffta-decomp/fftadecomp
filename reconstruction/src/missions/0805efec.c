/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/0805EFEC.c
 * Original SHA-256: aa121f4dcfb96a4095bc37e07e4f97db25141fa77117785dbe712e7693e01d83
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
#include "abi/upstream/shubshub/ffta.h"

typedef struct __attribute__((packed)) {
    u16 mission_id : 10;
    u16 unknown_0A : 6;
} MissionRecordIdView;

typedef struct {
    u8 unknown_0000[0x1199];
    u8 state;
    u8 next;
    u8 resume;
    u8 unknown_119C;
    u8 message_kind;
    u8 unknown_119E[0xB];
    u8 count;
    u8 unknown_11AA[2];
    void *resources[169];
    MissionRecordIdView *current;
} MenuState;

typedef struct {
    void *resource;
    u8 unknown_04[12];
    u8 selection;
} ResourceSelection;

typedef struct {
    u16 held;
    u16 pressed;
} Input;

extern MenuState *data_0200F448;
extern ResourceSelection g_state_020020D0;
extern Input data_03000000;
extern u8 data_030008B0[];
extern void func_0802A2C0(u8 x, u8 y, u8 width, u8 height);
extern void func_08029E48(void *graphics, void *source, const u16 *scratch,
                          s16 width, s16 height, u8 enabled);
extern void func_0805F44C(u8 id);
extern void func_0805F540(void *const *entries, s32 count);
extern s16 QueryMenuPanelStatus(void) __asm__("func_0805F4AC");
extern u16 PollDialogCompletion(void) __asm__("func_08011860");
extern void InitializeKindHeader(void *context, u8 entry) __asm__("func_08061028");
extern void InitializeBank9MenuRecord(void *context, u8 index) __asm__("func_08061518");
extern u8 func_0805DA10(u8 selection, u8 count, u8 mode);
extern u8 func_0805D4EC(void);
extern void AdvanceMissionInteractionChoice(u8 option) __asm__("func_0805DAA8");
extern void func_0805D948(void);
extern s8 ReadSignedSaveByte19(void) __asm__("func_08013380");
extern void func_08013390(void *state);
extern void CloseMessage(void) __asm__("func_08013364");
extern void RemoveMissionOperationResult(u16 mission_id) __asm__("func_0805D13C");
extern void RetainOrRemoveMissionRecord(MissionRecordIdView *record) __asm__("func_080D0ED4");
extern void func_08060DEC(u8 index, u8 value);

enum MissionConfirmationState {
    MISSION_CONFIRM_INITIALIZE = 0,
    MISSION_CONFIRM_POLL_PANEL = 1,
    MISSION_CONFIRM_WAIT_DIALOG = 2,
    MISSION_CONFIRM_PROCESS_INPUT = 5,
    MISSION_CONFIRM_READ_REPLY = 13,
    MISSION_CONFIRM_APPLY_RECORD = 14,
    MISSION_CONFIRM_WAIT_ACKNOWLEDGEMENT = 17,
    MISSION_CONFIRM_SHOW_KIND_MESSAGE = 18,
    MISSION_CONFIRM_SHOW_BANK9_MESSAGE = 19
};

// Target [0x0805EFEC, 0x0805F2A6), 698 bytes including the jump table
// and literal pools.
u32 StepMissionConfirmation(void) __asm__("func_0805EFEC");
u32 StepMissionConfirmation(void)
{
    s8 result;

    switch (data_0200F448->state) {
    case MISSION_CONFIRM_INITIALIZE:
        func_0802A2C0(0, 0, 0, 0);
        data_0200F448->current = 0;
        func_08029E48(data_030008B0, 0, 0, 20, 17, 0);
        func_0805F44C(7);
        func_0805F540(data_0200F448->resources, data_0200F448->count);
        data_0200F448->next = 4;
        data_0200F448->state = MISSION_CONFIRM_POLL_PANEL;
        break;
    case MISSION_CONFIRM_POLL_PANEL:
        if (QueryMenuPanelStatus())
            data_0200F448->state = data_0200F448->next;
        break;
    case MISSION_CONFIRM_WAIT_DIALOG:
        if (PollDialogCompletion())
            data_0200F448->state = data_0200F448->next;
        func_0805D948();
        break;
    case MISSION_CONFIRM_SHOW_KIND_MESSAGE:
        InitializeKindHeader(data_0200F448, data_0200F448->message_kind);
        data_0200F448->next = data_0200F448->resume;
        data_0200F448->state = MISSION_CONFIRM_WAIT_DIALOG;
        break;
    case MISSION_CONFIRM_SHOW_BANK9_MESSAGE:
        InitializeBank9MenuRecord(data_0200F448, g_state_020020D0.selection);
        data_0200F448->next = data_0200F448->resume;
        data_0200F448->state = MISSION_CONFIRM_WAIT_DIALOG;
        break;
    case 4:
        if (func_0805DA10(3, 4, 1))
            return func_0805D4EC();
        break;
    case MISSION_CONFIRM_PROCESS_INPUT:
        AdvanceMissionInteractionChoice(1);
        func_0805D948();
        break;
    case MISSION_CONFIRM_READ_REPLY:
        result = ReadSignedSaveByte19();
        func_08013390(data_0200F448);
        if (result < 0) {
            data_0200F448->state = MISSION_CONFIRM_PROCESS_INPUT;
            break;
        }
        if (result > 0) {
            CloseMessage();
            data_0200F448->next = MISSION_CONFIRM_INITIALIZE;
            data_0200F448->state = MISSION_CONFIRM_WAIT_DIALOG;
        } else {
            CloseMessage();
            data_0200F448->next = MISSION_CONFIRM_APPLY_RECORD;
            data_0200F448->state = MISSION_CONFIRM_WAIT_DIALOG;
        }
        break;
    case MISSION_CONFIRM_APPLY_RECORD:
        RemoveMissionOperationResult(data_0200F448->current->mission_id);
        RetainOrRemoveMissionRecord(data_0200F448->current);
        data_0200F448->message_kind = 0x51;
        data_0200F448->resume = MISSION_CONFIRM_WAIT_ACKNOWLEDGEMENT;
        data_0200F448->state = MISSION_CONFIRM_SHOW_KIND_MESSAGE;
        break;
    case MISSION_CONFIRM_WAIT_ACKNOWLEDGEMENT:
        if (data_03000000.pressed & 1) {
            data_0200F448->current = 0;
            func_08060DEC(7, 0);
            data_0200F448->state = 12;
            return 2;
        }
        break;
    }
    return 5;
}
