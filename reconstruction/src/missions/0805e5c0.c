#include "abi/upstream/shubshub/headers-bad4d0d19d61/ffta.h" /* Imported from https://github.com/shubshub/fftadecomp; commit e1149cf7e771448e8d531abeded13923916237fc; src/0805E5C0.c; SHA256 f2e6cf0b46f92c81d0c71ea1a56f04a88c965f13a6fa7208c9d37457d08c6026; upstream contributors; original notices retained; no additional license grant inferred. */

typedef struct {
    u8 unknown_0000[0x1199];
    u8 state;
    u8 continuation;
    u8 unknown_119B;
    u8 stage;
    u8 unknown_119D[6];
    u8 slot;
    u8 unknown_11A4[6];
    u8 candidate_count;
    u8 unknown_11AB[0x9D];
    void *records[130];
} MissionParticipantPanelFrame;

extern MissionParticipantPanelFrame *gMissionParticipantPanelState __asm__("data_0200F448");
extern u8 QueryMenuOutcome(void) __asm__("func_08060DD4");
extern s16 ReadNativeMenuSelection(void) __asm__("func_08060DC4");
extern void AssignMissionParticipant(u16 index) __asm__("func_0805DE30");
extern void PopulateNativePanelRecords(void *const *records, s32 count) __asm__("func_0805F540");
extern void SetMenuPanelContinuation(u8 kind, u16 value) __asm__("func_0805F59C");
extern u32 QueryNextMissionState(u8 option) __asm__("func_0805D1C0");
extern void InitializeKindHeader(void *context, u8 entry) __asm__("func_08061028");
extern void ApplyConfiguredProgressLimit(u16 value) __asm__("func_080133B0");
extern u8 QueryMenuSlotChoice(u8 index) __asm__("func_08060E0C");
extern void WriteParticipantPanelTilePattern(void) __asm__("func_080613D0");
extern void RouteMenuPanelState(u8 id, u8 mode) __asm__("func_0805F4D8");

/* Complete [0x0805E5C0, 0x0805E798): 472 bytes.
 * f0b502f007fc0006000e012800dadfe0022841dd042800dddae01a4c20681a49
 * 40180078002800d0b6e002f0ebfb0004000cfff71dfc251c2968144fc819144e
 * 89190978023100f09bff2868114a80180178052000f0c2ff2c680120fef7d0fd
 * 011c0906090e201c02f0fefc80204001b4f7befe052002f0e9fb0006020e022a
 * 72d065e048f400029c11000048120000aa110000a3110000114d2c68114be018
 * 0078002824d10120fef7aafd011c0906090e201c02f0d8fc80204001b4f798fe
 * 286808494018012101702868064a80180a2101702868054bc01803216ee00000
 * 48f400029c1100009a110000991100000520002100f010ff052002f0a7fb0006
 * 020e022a0dd029680c4bc8180078801880000b4a891809180868002801d002f0
 * 77fe084a1068084bc018002101701068064940180a21017010683ce0aa110000
 * 4812000048f400029c1100009a11000029688819007880188000c91909180868
 * 002801d002f054fe074a1068074bc018012101701068064940180a2101701068
 * 044a8018032119e048f400029c1100009a110000991100000520002100f0bcfe
 * 2068084bc018002101702068064940180a2101702068054a8018012101700120
 * 07e000009c1100009a110000991100000020f0bc02bc0847
 */
enum MissionParticipantPanelOutcome {
    MISSION_PARTICIPANT_CANCEL = 1,
    MISSION_PARTICIPANT_CANCEL_VIA_CURSOR = 2,
    MISSION_PARTICIPANT_ACCEPT = 3,
    MISSION_PARTICIPANT_ACCEPT_VIA_CURSOR = 4
};

u8 HandleMissionParticipantPanelOutcome(void) __asm__("func_0805E5C0");
u8 HandleMissionParticipantPanelOutcome(void)
{
    switch (QueryMenuOutcome()) {
    case MISSION_PARTICIPANT_CANCEL:
    case MISSION_PARTICIPANT_CANCEL_VIA_CURSOR:
        if (gMissionParticipantPanelState->stage == 0) {
            InitializeKindHeader(gMissionParticipantPanelState, QueryNextMissionState(1));
            ApplyConfiguredProgressLimit(0x1000);
            gMissionParticipantPanelState->stage = 1;
            gMissionParticipantPanelState->continuation = 10;
            gMissionParticipantPanelState->state = 3;
        } else {
            u8 index;

            RouteMenuPanelState(5, 0);
            index = QueryMenuSlotChoice(5);
            if (index != 2) {
                void *entry = gMissionParticipantPanelState->records[gMissionParticipantPanelState->candidate_count + index];

                if (entry != 0)
                    WriteParticipantPanelTilePattern();
            }
            gMissionParticipantPanelState->stage = 0;
            gMissionParticipantPanelState->continuation = 10;
            gMissionParticipantPanelState->state = 1;
        }
        return 1;
    case MISSION_PARTICIPANT_ACCEPT:
    case MISSION_PARTICIPANT_ACCEPT_VIA_CURSOR:
        if (gMissionParticipantPanelState->stage == 0) {
            u8 index;

            AssignMissionParticipant(ReadNativeMenuSelection());
            PopulateNativePanelRecords(gMissionParticipantPanelState->records, gMissionParticipantPanelState->candidate_count + 2);
            SetMenuPanelContinuation(5, gMissionParticipantPanelState->slot);
            InitializeKindHeader(gMissionParticipantPanelState, QueryNextMissionState(1));
            ApplyConfiguredProgressLimit(0x1000);
            index = QueryMenuSlotChoice(5);
            if (index != 2) {
                void *entry = gMissionParticipantPanelState->records[gMissionParticipantPanelState->candidate_count + index];

                if (entry != 0)
                    WriteParticipantPanelTilePattern();
            }
            gMissionParticipantPanelState->stage = 1;
            gMissionParticipantPanelState->continuation = 10;
            gMissionParticipantPanelState->state = 3;
        } else {
            RouteMenuPanelState(5, 0);
            gMissionParticipantPanelState->stage = 0;
            gMissionParticipantPanelState->continuation = 10;
            gMissionParticipantPanelState->state = 1;
        }
        return 1;
    }
    return 0;
}
