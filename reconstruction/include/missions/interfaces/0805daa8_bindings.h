#include "ffta/unsigned_types.h"
struct Mission;
struct MissionContext { u8 prefix[0x794]; u8 dialog[0x1199-0x794]; u8 state,continuation,second_continuation,stage,message,unknown119E,transient,control,selection_flag; u8 gap[0x1450-0x11A2]; struct Mission *mission; };
struct GameContext {u8 prefix[16];u8 cursor,count;};
struct KeyState {u16 held,pressed;};
extern struct MissionContext *gMissionContext;
extern struct GameContext gGameContext;
extern struct KeyState gKeys;
extern u32 MissionHasRuleBit4(const struct Mission*),ResolveProgressChoiceCode(u8);
extern void ShowChoiceDialogue(void*,u8),CloseMessage(void),PlayChoiceSound(u16),PlayChoiceSoundGroup(int,u16),SetMessageChoice(u8,u16);
