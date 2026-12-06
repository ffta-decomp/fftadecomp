#include "ffta/unsigned_types.h"
#include "platform/gba/bios.h"

typedef int s32;
extern u8 gModeSceneDisplayData[];
extern void *gModeSceneState;
extern void (*const gModeSceneClearBytes)(u8 *, s32);
extern const u8 gModeSceneCompressedData[];
extern void WriteSaveByte(u16 index, u8 value);
extern void *AllocateModeSceneState(u32 size);
extern u32 DecodeModeSceneData(void *output, const void *input);
