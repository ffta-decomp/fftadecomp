#include "abi/upstream/shubshub/headers-abf21d825bd8/ffta.h" /* Imported from https://github.com/shubshub/fftadecomp, commit ce9961e68f9b1895829cf0e982d911f5959c1cd2; src/08125A5C.c; SHA256 b842997ae9fdbc3267612c4c5f7229687b2fb1881b956944ab02803ba4d66bb1; original notices retained. */
#include "abi/upstream/shubshub/headers-abf21d825bd8/control_flags.h"

/* Complete [0x08125A5C, 0x08125DE8): 908 bytes, 454 instructions,
 * including the literal pools. */

enum SceneDialogPhase {
    SCENE_DIALOG_INITIALIZE_DISPLAY = 0,
    SCENE_DIALOG_RELEASE_ON_TEARDOWN = 1,
    SCENE_DIALOG_COMPLETE = 3,
    SCENE_DIALOG_CREATE_WINDOW = 256,
    SCENE_DIALOG_STEP_WINDOW = 257,
    SCENE_DIALOG_WAIT_RELEASE_DELAY = 258,
    SCENE_DIALOG_RESTORE_DISPLAY = 259,
};

enum SceneDialogConstants {
    SCENE_DIALOG_WINDOW_BYTES = 0x794,
    SCENE_DIALOG_RELEASE_TICKS = 30,
    SCENE_DIALOG_SAVED_FIELD_FLAG = 0x252
};

typedef struct {
    u8 unknown_00[6];
    u8 done;
} SceneDialogOwnerView;

typedef struct {
    u8 unknown_00;
    u8 record_base_byte;
    u8 unit_selector;
    u8 packed_offsets;
} SceneDialogCommand;

typedef struct {
    u16 phase;
    u8 unknown_02[2];
    SceneDialogOwnerView *owner;
    const SceneDialogCommand *command;
} SceneDialogTaskEvent;

typedef struct {
    SceneDialogOwnerView *owner;
    const SceneDialogCommand *command;
    void *window;
    u8 timer;
    u8 unknown_0D[2];
    u8 saved_field_2fc0_3;
    u8 unknown_10[0x54];
    __typeof__(g_control_flags_03000940) saved_control;
} SceneDialogWork;

typedef struct {
    u8 unknown_00[0xF8];
    u8 facing;
} SceneDialogUnitView;

typedef struct {
    u8 unknown_0000[0x2174];
    u16 unknown_2174;
    u8 unknown_2176[0x2FC0 - 0x2176];
    u16 unknown_2FC0_0 : 3;
    u16 unknown_2FC0_3 : 2;
} SceneDialogGlobalFields;

extern SceneDialogGlobalFields g_state_02000000;
extern const u8 g_table_085273D8[][14];
extern u8 data_030008B0[];
extern u8 data_03000990[];
extern u8 data_06005000[];
extern u8 data_06005800[];
extern u8 data_06008000[];

extern void func_0801E458(u8, u8, u8, s16, s16, void *, void *);
extern u8 ReadGameFlag(u16 flag) __asm__("func_080C9540");
extern void WriteGameFlag(u16 flag, u16 enabled) __asm__("func_080C9574");
extern void *AllocateSceneTaskBytes(u32 size) __asm__("func_08121B64");
extern void ReleaseSceneTaskAllocation(void *object) __asm__("func_08121B78");
extern SceneDialogUnitView *ResolveSceneCommandActor(u8 unit_selector) __asm__("func_08125578");
extern u8 ClassifyFlaggedUnitRule(void *object) __asm__("func_08125994");
extern void InitializeManagedDialogObject(void *window, u8 id, u8 record_base_byte, void *first,
                          void *second, s32 x, s32 y, u32 width, u32 height,
                          u32 tile) __asm__("func_0801174C");
extern void SetActiveTextReferenceAndMode(void *object, u8 alternate) __asm__("func_080132B8");
extern void SetMenuLayoutRequest(u8 first, u8 second, u8 enabled, u32 tile) __asm__("func_08013108");
extern u16 StepManagedDialogWindow(void) __asm__("func_08011860");
extern void DrawActiveNativeTextAttachment(void) __asm__("func_08011C60");

/* With both packed_offsets at -3 or beyond, the object's facing picks the corner
 * (the switch at 0x08125BCE-0x08125C16). */
static inline void AdjustDialogOffsetsForUnitFacing(SceneDialogUnitView *object, s8 *x, s8 *y)
{
    if (*x <= -3 && *y <= -3) {
        switch (object->facing) {
        case 0:
            *x = -2;
            *y = 0;
            break;
        case 2:
            *x = 0;
            *y = -2;
            break;
        case 1:
            *x = -2;
            *y = -2;
            break;
        case 3:
            *x = 0;
            *y = 0;
            break;
        }
    }
}

s32 StepSceneManagedDialog(void *context, SceneDialogTaskEvent *task, SceneDialogWork *state) __asm__("func_08125A5C");
s32 StepSceneManagedDialog(void *context, SceneDialogTaskEvent *task, SceneDialogWork *state)
{
    switch (task->phase) {
    case SCENE_DIALOG_RELEASE_ON_TEARDOWN:
        if (state->window) {
            ReleaseSceneTaskAllocation(state->window);
            state->window = 0;
        }
        break;
    case SCENE_DIALOG_INITIALIZE_DISPLAY:
        state->owner = task->owner;
        state->command = task->command;
        state->saved_control = g_control_flags_03000940;
        g_control_flags_03000940.display |= 0xC00;
        g_control_flags_03000940.bldcnt_lo = 0;
        g_control_flags_03000940.bldcnt_hi = 0;
        g_control_flags_03000940.bldalpha_lo = 0;
        g_control_flags_03000940.bldalpha_hi = 0;
        func_0801E458(2, 0, 0, 0, 0, data_06008000, data_06005800);
        func_0801E458(3, 0, 0, 0, 0, data_06008000, data_06005000);
        if (ReadGameFlag(SCENE_DIALOG_SAVED_FIELD_FLAG)) {
            state->saved_field_2fc0_3 = g_state_02000000.unknown_2FC0_3;
            g_state_02000000.unknown_2FC0_3 = 0;
        }
        break;
    case SCENE_DIALOG_CREATE_WINDOW:
    {
        const SceneDialogCommand *command = state->command;
        u8 record_base_byte = command->record_base_byte;
        u8 unit_selector = command->unit_selector;
        u8 packed_offsets = command->packed_offsets;
        s8 x;
        s8 y;
        SceneDialogUnitView *object;

        x = packed_offsets & 7;
        y = (packed_offsets >> 3) & 7;
        x = -x;
        y = -y;
        state->window = AllocateSceneTaskBytes(SCENE_DIALOG_WINDOW_BYTES);
        object = ResolveSceneCommandActor(unit_selector);
        if (object) {
            record_base_byte += ClassifyFlaggedUnitRule(object);
            AdjustDialogOffsetsForUnitFacing(object, &x, &y);
            InitializeManagedDialogObject(state->window, 3, record_base_byte, data_030008B0,
                          data_03000990, x, y, 0, 6, 0x240);
            SetActiveTextReferenceAndMode(object, x == -2);
        } else {
            InitializeManagedDialogObject(state->window, 3, record_base_byte, data_030008B0,
                          data_03000990, x, y, 0, 6, 0x240);
            if (unit_selector < 2 || unit_selector > 0x80) {
                SetActiveTextReferenceAndMode(0, x == -2);
            } else {
                const u8 *entry = g_table_085273D8[unit_selector];
                u8 second;
                u8 first;

                first = entry[0xB];
                second = entry[0xC];

                SetMenuLayoutRequest(first, second, x == -2, 0x4800);
            }
        }
        task->phase = SCENE_DIALOG_STEP_WINDOW;
        break;
    }
    case SCENE_DIALOG_STEP_WINDOW:
        if (StepManagedDialogWindow()) {
            if (ReadGameFlag(SCENE_DIALOG_SAVED_FIELD_FLAG)) {
                g_state_02000000.unknown_2FC0_3 = state->saved_field_2fc0_3;
                WriteGameFlag(SCENE_DIALOG_SAVED_FIELD_FLAG, 0);
                g_state_02000000.unknown_2174 = 0;
            }
            state->timer = SCENE_DIALOG_RELEASE_TICKS;
            task->phase = SCENE_DIALOG_WAIT_RELEASE_DELAY;
        }
        DrawActiveNativeTextAttachment();
        break;
    case SCENE_DIALOG_WAIT_RELEASE_DELAY:
        if (state->timer) {
            if (--state->timer)
                break;
        }
        ReleaseSceneTaskAllocation(state->window);
        state->window = 0;
        task->phase = SCENE_DIALOG_RESTORE_DISPLAY;
        break;
    case SCENE_DIALOG_RESTORE_DISPLAY:
        g_control_flags_03000940.display = state->saved_control.display;
        g_control_flags_03000940.bldcnt_lo = state->saved_control.bldcnt_lo;
        g_control_flags_03000940.bldcnt_hi = state->saved_control.bldcnt_hi;
        g_control_flags_03000940.bldalpha_lo = state->saved_control.bldalpha_lo;
        g_control_flags_03000940.bldalpha_hi = state->saved_control.bldalpha_hi;
        state->owner->done = 1;
        task->phase = SCENE_DIALOG_COMPLETE;
        break;
    }
    return 0;
}
