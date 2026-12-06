#include "ffta/unsigned_types.h"
typedef signed char s8;
typedef signed int s32;
struct SceneCoordinateCommand {
    u16 phase;
    u8 reserved_02[2];
    u8 *owner;
    u32 tail;
    u8 reserved_0c[8];
    u8 unit_selector;
    u8 reserved_15;
    u16 coordinate_path;
    u16 delay;
};
struct SceneRepeatBytes { s8 repetitions; u8 tail; } __attribute__((packed));
union SceneRepeatFlags {
    u16 pair;
    struct SceneRepeatBytes bytes;
} __attribute__((packed));
struct ScenePathState {
    u8 *owner;
    void *unit;
    u8 *path;
    u8 count;
    u8 delay;
    union SceneRepeatFlags repeat;
};
typedef char StateSize[sizeof(struct ScenePathState)==16?1:-1];
typedef char StateRepeatOffset[(u32)&(((struct ScenePathState *)0)->repeat)==14?1:-1];
typedef char CommandSelectorOffset[(u32)&(((struct SceneCoordinateCommand *)0)->unit_selector)==20?1:-1];
typedef char CommandPathOffset[(u32)&(((struct SceneCoordinateCommand *)0)->coordinate_path)==22?1:-1];
typedef char CommandDelayOffset[(u32)&(((struct SceneCoordinateCommand *)0)->delay)==24?1:-1];
extern u32 ResolveSceneCommandActor(u32 selector);
extern void *GetContentConsumerContext(void);
extern void *FindPrimaryBattleActor(void *context, void *unit);
extern u8 LoadSceneCoordinatePath(u16 path_id, u8 slot);
extern void *AllocateSceneTaskBytes(u32 size);
extern void ReleaseSceneTaskAllocation(void *payload);
extern void *GetSceneBattleWorkBuffer(void);
extern void SubmitSceneWorkPaths(void *work, void *unit, u8 *path, u32 count);
extern void WriteSceneWorkOwnedHalfwords(void *work, u32 key, u16 first, u16 second, u16 third, u16 fourth);
extern void WriteSceneWorkOwnedByte(void *work, u32 key, u8 value);
extern u32 ContainsSceneWorkKey(const void *work, u32 key);
extern void FillScenePathWords(u8 *destination, u8 path_selector, u8 repetitions, u8 tail);
extern void (*const gIWRAMClear)(void *destination, u32 size);

u32 ProcessSceneCoordinateCommand(void *unused_context, struct SceneCoordinateCommand *command, struct ScenePathState *state)
{
    switch (command->phase) {
    case 1:
        if (state->path != 0) {
            ReleaseSceneTaskAllocation(state->path);
            state->path = 0;
        }
        break;
    case 0:
        {
            void *unit;
            state->owner = command->owner;
            unit = (void *)ResolveSceneCommandActor(command->unit_selector);
            state->unit = FindPrimaryBattleActor(GetContentConsumerContext(), unit);
            state->repeat.bytes.tail = command->tail;
            state->count = LoadSceneCoordinatePath(command->coordinate_path, 15);
            state->path = AllocateSceneTaskBytes((u32)state->count * 4);
            gIWRAMClear(state->path, (u32)state->count * 4);
            FillScenePathWords(state->path, 15, 1, state->repeat.bytes.tail);
            state->delay = command->delay;
        }
        break;
    case 0x100:
        {
            void *work = GetSceneBattleWorkBuffer();
            SubmitSceneWorkPaths(work, state->unit, state->path, state->count);
            WriteSceneWorkOwnedHalfwords(work, (u32)state->unit, state->delay, 3, 4, state->delay);
            if (state->delay == 1)
                WriteSceneWorkOwnedByte(work, (u32)state->unit, 2);
            else
                WriteSceneWorkOwnedByte(work, (u32)state->unit, 0);
            command->phase = 0x101;
        }
        /* The setup arm immediately performs the polling arm. */
    case 0x101:
        if ((u8)ContainsSceneWorkKey(GetSceneBattleWorkBuffer(), (u32)state->unit) != 0)
            break;
        /* An absent key follows the same completion stores as phase0x103. */
    case 0x103:
        state->owner[6] = 1;
        command->phase = 3;
        break;
    }
    return 0;
}
