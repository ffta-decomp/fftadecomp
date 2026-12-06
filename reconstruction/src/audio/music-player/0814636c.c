/* MP2K ply_memacc source-informed adaptation; source identities/adaptation: data/source-origins/0814636c.json. */
#include "ffta/types.h"

enum {
    AUDIO_MEMORY_SET_IMMEDIATE = 0,
    AUDIO_MEMORY_ADD_IMMEDIATE = 1,
    AUDIO_MEMORY_SUBTRACT_IMMEDIATE = 2,
    AUDIO_MEMORY_COPY_MEMORY = 3,
    AUDIO_MEMORY_ADD_MEMORY = 4,
    AUDIO_MEMORY_SUBTRACT_MEMORY = 5,
    AUDIO_MEMORY_IF_EQUAL_IMMEDIATE = 6,
    AUDIO_MEMORY_IF_NOT_EQUAL_IMMEDIATE = 7,
    AUDIO_MEMORY_IF_GREATER_IMMEDIATE = 8,
    AUDIO_MEMORY_IF_GREATER_EQUAL_IMMEDIATE = 9,
    AUDIO_MEMORY_IF_LESS_EQUAL_IMMEDIATE = 10,
    AUDIO_MEMORY_IF_LESS_IMMEDIATE = 11,
    AUDIO_MEMORY_IF_EQUAL_MEMORY = 12,
    AUDIO_MEMORY_IF_NOT_EQUAL_MEMORY = 13,
    AUDIO_MEMORY_IF_GREATER_MEMORY = 14,
    AUDIO_MEMORY_IF_GREATER_EQUAL_MEMORY = 15,
    AUDIO_MEMORY_IF_LESS_EQUAL_MEMORY = 16,
    AUDIO_MEMORY_IF_LESS_MEMORY = 17,
    AUDIO_CONDITION_HANDLER_SLOT = 1,
    AUDIO_CONDITION_TARGET_BYTES = 4,
};

typedef struct { u8 unknown00[24]; u8 *memory; } AudioMemoryPlayer;
typedef struct { u8 unknown00[64]; const u8 *command; } AudioMemoryTrack;
typedef void (*AudioMemoryCommand)(AudioMemoryPlayer *, AudioMemoryTrack *);
extern AudioMemoryCommand AudioCommandHandlers[];
void ExecuteAudioMemoryCommand(AudioMemoryPlayer *, AudioMemoryTrack *) asm("CoreLibrary42_0014636C");

void ExecuteAudioMemoryCommand(AudioMemoryPlayer *player, AudioMemoryTrack *track)
{
    u32 op;
    u8 *address;
    u8 data;
    register u8 *memory asm("r0");
    u32 index;
    register const u8 *original_command asm("r1");
    register AudioMemoryTrack *captured_track asm("r6") = track;
    /* Constrain only incoming capture, leave all field accesses ordinary C. */
    asm ("" : "+r" (captured_track));
    track = captured_track;
    original_command = track->command;
    asm ("" : "+r" (original_command));
    op = *original_command;
    track->command = original_command + 1;
    /* Original captures the memory-area base before reading the index byte. */
    memory = player->memory;
    asm ("" : "+r" (memory));
    index = original_command[1];
    address = (u8 *)(index + (u32)memory);
    track->command++;
    data = *track->command;
    track->command++;
    switch (op) {
    case AUDIO_MEMORY_SET_IMMEDIATE: *address = data; return;
    case AUDIO_MEMORY_ADD_IMMEDIATE: {
        register u32 prior asm("r1") = *address;
        register u32 result asm("r0");
        asm ("" : "+r" (prior));
        result = prior + data;
        asm ("" : "+r" (result));
        *address = result;
        return;
    }
    case AUDIO_MEMORY_SUBTRACT_IMMEDIATE: {
        register u32 prior asm("r1") = *address;
        register u32 result asm("r0");
        asm ("" : "+r" (prior));
        result = prior - data;
        asm ("" : "+r" (result));
        *address = result;
        return;
    }
    case AUDIO_MEMORY_COPY_MEMORY: *address = player->memory[data]; return;
    case AUDIO_MEMORY_ADD_MEMORY: {
        register u8 *source asm("r0") = player->memory + data;
        register u32 prior asm("r1");
        register u32 result asm("r0");
        asm ("" : "+r" (source));
        prior = *address;
        asm ("" : "+r" (prior));
        result = prior + *source;
        asm ("" : "+r" (result));
        *address = result;
        return;
    }
    case AUDIO_MEMORY_SUBTRACT_MEMORY: {
        register u8 *source asm("r0") = player->memory + data;
        register u32 prior asm("r1");
        register u32 result asm("r0");
        asm ("" : "+r" (source));
        prior = *address;
        asm ("" : "+r" (prior));
        result = prior - *source;
        asm ("" : "+r" (result));
        *address = result;
        return;
    }
    case AUDIO_MEMORY_IF_EQUAL_IMMEDIATE: {
        /* Destination address dies at this original destructive byte load. */
        register u32 compared asm("r3") = *address;
        asm ("" : "+r" (compared));
        if (compared == data) goto condition_true; else goto condition_false;
        return;
    }
    case AUDIO_MEMORY_IF_NOT_EQUAL_IMMEDIATE: {
        /* Destination address dies at this original destructive byte load. */
        register u32 compared asm("r3") = *address;
        asm ("" : "+r" (compared));
        if (compared != data) goto condition_true; else goto condition_false;
        return;
    }
    case AUDIO_MEMORY_IF_GREATER_IMMEDIATE: {
        /* Destination address dies at this original destructive byte load. */
        register u32 compared asm("r3") = *address;
        asm ("" : "+r" (compared));
        if (compared > data) goto condition_true; else goto condition_false;
        return;
    }
    case AUDIO_MEMORY_IF_GREATER_EQUAL_IMMEDIATE: {
        /* Destination address dies at this original destructive byte load. */
        register u32 compared asm("r3") = *address;
        asm ("" : "+r" (compared));
        if (compared >= data) goto condition_true; else goto condition_false;
        return;
    }
    case AUDIO_MEMORY_IF_LESS_EQUAL_IMMEDIATE: {
        /* Destination address dies at this original destructive byte load. */
        register u32 compared asm("r3") = *address;
        asm ("" : "+r" (compared));
        if (compared <= data) goto condition_true; else goto condition_false;
        return;
    }
    case AUDIO_MEMORY_IF_LESS_IMMEDIATE: {
        /* Destination address dies at this original destructive byte load. */
        register u32 compared asm("r3") = *address;
        asm ("" : "+r" (compared));
        if (compared < data) goto condition_true; else goto condition_false;
        return;
    }
    case AUDIO_MEMORY_IF_EQUAL_MEMORY: {
        u8 *other = player->memory + data;
        register u32 compared asm("r3") = *address;
        asm ("" : "+r" (compared));
        if (compared == *other) goto condition_true; else goto condition_false;
        return;
    }
    case AUDIO_MEMORY_IF_NOT_EQUAL_MEMORY: {
        u8 *other = player->memory + data;
        register u32 compared asm("r3") = *address;
        asm ("" : "+r" (compared));
        if (compared != *other) goto condition_true; else goto condition_false;
        return;
    }
    case AUDIO_MEMORY_IF_GREATER_MEMORY: {
        u8 *other = player->memory + data;
        register u32 compared asm("r3") = *address;
        asm ("" : "+r" (compared));
        if (compared > *other) goto condition_true; else goto condition_false;
        return;
    }
    case AUDIO_MEMORY_IF_GREATER_EQUAL_MEMORY: {
        u8 *other = player->memory + data;
        register u32 compared asm("r3") = *address;
        asm ("" : "+r" (compared));
        if (compared >= *other) goto condition_true; else goto condition_false;
        return;
    }
    case AUDIO_MEMORY_IF_LESS_EQUAL_MEMORY: {
        u8 *other = player->memory + data;
        register u32 compared asm("r3") = *address;
        asm ("" : "+r" (compared));
        if (compared <= *other) goto condition_true; else goto condition_false;
        return;
    }
    case AUDIO_MEMORY_IF_LESS_MEMORY: {
        u8 *other = player->memory + data;
        register u32 compared asm("r3") = *address;
        asm ("" : "+r" (compared));
        if (compared < *other) goto condition_true; else goto condition_false;
        return;
    }
    default: return;
    }
condition_true:
    (*&AudioCommandHandlers[AUDIO_CONDITION_HANDLER_SLOT])(player, track);
    return;
condition_false:
    track->command += AUDIO_CONDITION_TARGET_BYTES;
}
