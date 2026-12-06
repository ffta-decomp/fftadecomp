#include "ffta/unsigned_types.h"
typedef signed short s16;
typedef signed int s32;
struct ItemChoiceDefinition { u8 unknown00[24]; u8 enabled; u8 unknown19[7]; };
typedef char ItemChoiceDefinitionSize[sizeof(struct ItemChoiceDefinition)==32?1:-1];
typedef char ItemChoiceEnabledOffset[(u32)&((struct ItemChoiceDefinition*)0)->enabled==24?1:-1];
extern const struct ItemChoiceDefinition gRandomChoiceDefinitions[];
extern u16 gRandomMissionItemChoices[5];
extern u32 NextRandom15(void);
extern s32 MissionItemSignedRemainder(s32,s32);
