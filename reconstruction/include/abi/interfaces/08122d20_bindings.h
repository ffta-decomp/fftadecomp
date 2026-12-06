#include "ffta/unsigned_types.h"
typedef struct ContentDefinition { u8 unknown_0[2]; u8 map_id; u8 unknown_3[37]; } ContentDefinition;
typedef char ContentDefinitionStride[(sizeof(ContentDefinition)==40)?1:-1];
extern u32 ReadCurrentContentIndex(void);
extern void WriteSceneMapId(u32 index,u32 value);
extern const ContentDefinition ContentDefinitions[];
extern u8 SceneRuntimeState;
