#ifndef SCENE_SOURCE_RECORD_H
#define SCENE_SOURCE_RECORD_H

typedef unsigned char u8;
typedef unsigned int u32;

/* Only the two coordinate bytes and record stride are currently identified. */
typedef struct SceneSourceRecord {
    u8 x;
    u8 y;
    u8 unknown[18];
} SceneSourceRecord;

typedef struct SceneStateSourcePrefix {
    u8 unknown[0x67c];
    SceneSourceRecord *source_records;
} SceneStateSourcePrefix;

#define FFTA_SCENE_SOURCE_RECORD_ADDRESS_03002810 0x03002810
#define SCENE_STATE_SOURCE_POINTER ((SceneStateSourcePrefix **)FFTA_SCENE_SOURCE_RECORD_ADDRESS_03002810)

#endif
