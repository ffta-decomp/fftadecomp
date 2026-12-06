/* Upstream reuse/adaptation; original upstream authorship retained.
 * Repository: https://github.com/shubshub/fftadecomp
 * Commit: f6df61ff17768901c47265fab4b261ca541e802c
 * Path: Parked/0811E618/0811E618.c
 * Git blob: 04828abf79599950ca5f9987217fdfb6a75dd55a
 * Adaptation: repository primitive types and original symbol bindings.
 */
#include "ffta/types.h"

typedef struct {
    u16 phase;
    u8 unknown_02[2];
    void *units;
} Task0811E618;

typedef struct {
    u16 step;
    u8 count;
    u8 unknown_03;
    u8 unknown_04[4];
    void **sources;
    void *units[3];
    void *effects[3];
    void *startup;
    void *flash;
} State0811E618;

typedef struct {
    u8 unknown_00[0x34];
    u16 value;
} Unit0811E618;

extern const u8 gPrelude[];
extern const u8 gOverlay[];
extern const u8 gActorEffect[];
extern const u8 gStartFrames[];
extern const u8 gEndFrames[];
extern const u8 gActorParameters[];

extern void *CopyBytes(void *destination, const void *source, u32 bytes);
extern void *StartScenePrelude(const void *data, u32 mode, void *parent);
extern void *PollScenePrelude(void *startup);
extern void *RetainActorRecord(void *source);
extern Unit0811E618 *GetActorActionOutput(void *unit);
extern void RestoreSceneStage(void);
extern void ReadActorCoordinates(void *unit, s16 *x, s16 *y);
extern void *CreateSceneObject(const void *resource, u16 kind, s16 x, s16 y,
                           s16 depth, u8 a6, u8 a7, u8 a8);
extern void EnableDefinitionResourceFlagEight(void *object);
extern void *StartSceneOverlay(const void *, u8, u16, u16, void *);
extern void RestoreActorMotionPresentation(void *unit);
extern u8 PollAndReleaseDefinitionWorkset(void **objects, u16 count);

// Complete [0x0811E618, 0x0811E7E0), 456 bytes.
u32 OriginalSceneDefinitionQuestion_0011E618(void *parent, Task0811E618 *task, State0811E618 *state)
{
    switch (task->phase) {
    case 0: {
        u8 i;

        state->sources = task->units;
        state->startup = StartScenePrelude(gPrelude, 2, parent);
        for (i = 0; i < 3; i++)
            state->units[i] = RetainActorRecord(state->sources[i]);
        break;
    }
    case 1:
        RestoreSceneStage();
        break;
    case 0x100:
        state->startup = PollScenePrelude(state->startup);
        if (state->startup == 0)
            task->phase++;
        break;
    case 0x101: {
        u8 start[3];
        u8 finish[3];
        u16 values[3];
        s16 x;
        s16 y;
        u32 count;
        u8 i;

        CopyBytes(start, gStartFrames, 3);
        CopyBytes(finish, gEndFrames, 3);
        CopyBytes(values, gActorParameters, 6);
        for (i = 0; i < 3; i++) {
            if (state->step == start[i]) {
                ReadActorCoordinates(state->units[i], &x, &y);
                state->effects[i] = CreateSceneObject(gActorEffect, 0, x, y,
                                                  0x3B1, 6, 0, 0);
                EnableDefinitionResourceFlagEight(state->effects[i]);
                count = (i & 1) ? 0x10 : 8;
                state->flash = StartSceneOverlay(gOverlay, 1, count | 4, 0,
                                             parent);
            }
            if (state->step == finish[i]) {
                GetActorActionOutput(state->units[i])->value = values[i];
                RestoreActorMotionPresentation(state->units[i]);
                state->count++;
            }
        }
        state->step++;
        if (state->count > 2)
            task->phase++;
        break;
    }
    case 0x102:
        if (PollAndReleaseDefinitionWorkset(state->effects, 3))
            task->phase = 2;
        break;
    }
    return 0;
}
