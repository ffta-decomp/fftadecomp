#include "ffta/unsigned_types.h"
typedef struct { u8 prefix[0x1199]; u8 state; u8 gap119a[3]; u8 message; u8 gap119e[4]; u8 selected_scene; } ResultContext;
typedef char StateOffset[((u32)&((ResultContext *)0)->state==0x1199)?1:-1];
typedef char MessageOffset[((u32)&((ResultContext *)0)->message==0x119d)?1:-1];
typedef char SceneOffset[((u32)&((ResultContext *)0)->selected_scene==0x11a2)?1:-1];
extern ResultContext *gResultContext;
extern u32 HasMissionResult(void);
extern void ResetDialogStatus(void);
extern void StartResultMessage(u32);
extern u32 PollDialogCompletion(void);
extern void CloseDisplay(u32,u32,u32,u32);
