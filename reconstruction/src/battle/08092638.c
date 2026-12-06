/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/08092638.c
 * Original SHA-256: aae04629781bacbff9cc6928895b0d20f9bb398f13fd842fc350d3496388a0dd
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
#include "abi/upstream/shubshub/ffta.h"

// func_08092638: complete [0x08092638, 0x08092784), 332 bytes, 125 instructions,
// including a five-entry jump table and literal pools.

typedef struct Unit08092638 Unit08092638;
typedef struct SearchOwner08092638 SearchOwner08092638;

typedef struct {
    Unit08092638 *unit;
} Owner08092638;

typedef struct {
    u16 current;
    u16 depth;
    u16 stack[1];
} Phase08092638;

typedef struct {
    Owner08092638 *owner;
    u8 x;
    u8 y;
    u8 unknown_06[2];
    void *task;
    Phase08092638 phase;
} State08092638;

extern State08092638 gCoordinateUnitDisplayState __asm__("data_0200F6A0");

extern Owner08092638 *FindBattleActorAtRecordPosition(SearchOwner08092638 *owner, s8 x, s8 y) __asm__("func_0809961C");
extern void *GetUnitTaskHandle(u8 first) __asm__("func_0802D72C");
extern void RequestUnitTaskClose(void *task) __asm__("func_0802D704");
extern void *CreateOrReuseUnitTask(Unit08092638 *unit, u32 flags) __asm__("func_0802B70C");
extern u8 ReadUnitTaskState(void *task) __asm__("func_0802B880");

static inline u16 CurrentPhase08092638(Phase08092638 *phase)
{
    return phase->current;
}

/* The stack base is read through the global, not the pointer; the ROM
   builds that base as its own value before adding the index. */
static inline void PopPhase08092638(Phase08092638 *phase)
{
    phase->current = gCoordinateUnitDisplayState.phase.stack[--phase->depth];
}

enum CoordinateUnitDisplayPhase {
    COORDINATE_DISPLAY_TRACK_ACTOR = 0,
    COORDINATE_DISPLAY_REQUEST_CLOSE = 1,
    COORDINATE_DISPLAY_WAIT_TASK_STATE_THREE = 2,
    COORDINATE_DISPLAY_SHOW_OWNER_UNIT = 3,
    COORDINATE_DISPLAY_WAIT_TASK_STATE_TWO = 4,
};

void StepCoordinateUnitTaskDisplay(SearchOwner08092638 *search, u8 x,
                                   u8 y) __asm__("func_08092638");
void StepCoordinateUnitTaskDisplay(SearchOwner08092638 *search, u8 x, u8 y)
{
    Owner08092638 *owner;

    switch (CurrentPhase08092638(&gCoordinateUnitDisplayState.phase)) {
    case COORDINATE_DISPLAY_TRACK_ACTOR:
        if (x == gCoordinateUnitDisplayState.x && y == gCoordinateUnitDisplayState.y)
            break;
        owner = FindBattleActorAtRecordPosition(search, x, y);
        if (gCoordinateUnitDisplayState.owner == owner)
            break;
        if (owner == 0 && gCoordinateUnitDisplayState.owner != 0) {
            if (gCoordinateUnitDisplayState.task == 0)
                gCoordinateUnitDisplayState.task = GetUnitTaskHandle(1);
            RequestUnitTaskClose(gCoordinateUnitDisplayState.task);
            gCoordinateUnitDisplayState.owner = owner;
        } else {
            gCoordinateUnitDisplayState.owner = owner;
            gCoordinateUnitDisplayState.task = CreateOrReuseUnitTask(owner->unit, 0);
        }
        break;
    case COORDINATE_DISPLAY_REQUEST_CLOSE:
        if (gCoordinateUnitDisplayState.task == 0)
            gCoordinateUnitDisplayState.task = GetUnitTaskHandle(1);
        RequestUnitTaskClose(gCoordinateUnitDisplayState.task);
        gCoordinateUnitDisplayState.phase.current = COORDINATE_DISPLAY_WAIT_TASK_STATE_THREE;
        return;
    case COORDINATE_DISPLAY_WAIT_TASK_STATE_THREE:
        if ((ReadUnitTaskState(GetUnitTaskHandle(1)) & ~0x10) == 3)
            PopPhase08092638(&gCoordinateUnitDisplayState.phase);
        return;
    case COORDINATE_DISPLAY_SHOW_OWNER_UNIT:
        gCoordinateUnitDisplayState.task = CreateOrReuseUnitTask(gCoordinateUnitDisplayState.owner->unit, 0);
        gCoordinateUnitDisplayState.phase.current = COORDINATE_DISPLAY_WAIT_TASK_STATE_TWO;
        return;
    case COORDINATE_DISPLAY_WAIT_TASK_STATE_TWO:
        if ((ReadUnitTaskState(gCoordinateUnitDisplayState.task) & ~0x10) == 2)
            PopPhase08092638(&gCoordinateUnitDisplayState.phase);
        return;
    }
    gCoordinateUnitDisplayState.x = x;
    gCoordinateUnitDisplayState.y = y;
}
