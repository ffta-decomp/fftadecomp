typedef unsigned char u8;typedef unsigned short u16;typedef signed short s16;typedef unsigned int u32;
extern u8 *gMissionContext;extern u8 gMissionData[];extern void (*gClearRoutine)(void*,u32);
extern void NResetPair(u8,u8),NInitializePolicy(u8);extern u32 NResolveSelector(u32),NCollectScene(void*,u32,u8),NCollectPending(void*,u32,u8),NCollectAvailable(void*,u32);extern u8 NHasAvailable(void);
#define AT(o) (gMissionContext+(o))
#define BYTE(o) (*(u8*)AT(o))
