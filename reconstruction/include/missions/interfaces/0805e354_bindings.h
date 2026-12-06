/* SelectPanelRow receives a full signed working word in R1; the retail callee itself consumes LOW16. */
#include "ffta/unsigned_types.h"
typedef short s16;
typedef signed int s32;
struct Participant;
struct MissionContext { u8 prefix[0x1199]; u8 state,continuation,second_continuation,stage; u8 gap119D[6]; u8 slot; u8 gap11A4[6]; u8 candidate_count; u8 gap11AB[157]; struct Participant *records[130];void *mission,*unit; };
extern struct MissionContext *gMissionContext;
extern u8 ReadPanelOutcome(void), ReadPanelSelection(u8);
extern s16 ReadPanelIndex(void);
extern void AssignMissionParticipant(u16), PopulatePanel(void*,int), SelectPanelRow(u8,s32), ClosePanel(u8,u8), ShowRootMessage(struct MissionContext*,u8), SetMessageAdvanceThreshold(u16), ResetParticipantTiles(void);
extern u32 ResolveProgressChoiceCode(u8);













struct GameContext {u8 prefix[16],cursor,count;};
struct KeyState {u16 held,pressed;};
extern struct GameContext gGameContext;
extern struct KeyState gKeys;
extern void CloseMessage(void),ShowMessage(u8),SetSlotDisplay(u8),SetParticipantSlot(u8),ClearParticipantSlot(u16);
