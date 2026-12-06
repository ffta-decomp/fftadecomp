#include "abi/upstream/shubshub/headers-bad4d0d19d61/ffta.h" /* Imported from https://github.com/shubshub/fftadecomp; commit e1149cf7e771448e8d531abeded13923916237fc; src/08028DE0.c; SHA256 4be3f46d76ff908005f2fbc0b3c64983cd13547846f7ea313a66bfd5c882ec99; upstream contributors; original notices retained; no additional license grant inferred. */

/* Complete [0x08028DE0, 0x08028FF4): 532 bytes, 222 instructions, eleven
 * literal words in nine pools.
 * 70b50d1c141c2988064eb14276d0b14214dc80225200914231d0914204dc002926d0f1e0
 * 03010000034881425ed00130814276d0e8e000000101000083267600b14200d1b6e0b142
 * 07dc82204000814228d0013081422ad0d6e084204000814256d0814233db0130814200d1
 * aae0cbe02060dcf7d1fe6060a88a2072c4e0201cfef79eff201cfff735fa201cfff758fe
 * 0006002802d083204000b4e00048b2e001010000201cfff7c1f80320abe0201c0c30eef7
 * 75f90006002800d1a4e0201c8030807c2168fcf783fa2e809ce005480168207a01300871
 * 201cfff7f3f9024891e0000038f4000201010000201cfff73ffa0006002800d186e082e0
 * 201cfff75dfa0006002800d17ee0822040007ae0201cfff749ff000600284bd081204000
 * 47e0201cfff734fd0006002842d0074908680023c25e02204042824211d0824206dc0138
 * 824212d016e0000038f4000201204042824202d0002a0dd12ae02e8028e0201cfff7aefe
 * 8420400021e001481fe0000009010000201c90300a680023c15e0023d05e814212d1207a
 * 8000064940181018211c523109880180211c693109784180014804e04404000005010000
 * 03482880201c0c30edf74cf924e0000003010000201c6c30eef73eff201c0c30edf740f9
 * 0e4e30680079022811d1201c3830211c6931097809060916eef7ccfd32680004211c9431
 * 0968800b401800689061812040002880002070bc02bc084738f40002
 */
/* The object and control are those of src/08028970.c (window, unit, cursor,
 * entries; status, mode, selected); task, index, top, row and the options
 * at 0x80 are those of src/08028B20.c, which restores the position this
 * function saves; the saved positions at 0x444 are those of src/080284A0.c;
 * the second control at 0x6C is that of src/08028D88.c. */
typedef struct {
    u8 unknown_00[0x1A];
    s16 top;
    u8 unknown_1C[4];
} NavigationUnit;

typedef struct {
    u8 unknown_00[0x10];
    s16 selection;
    u8 mode;
    u8 unknown_13;
} NavigationOptions;

typedef struct {
    u8 unknown_00[0x11];
    s8 row;
    u8 unknown_12[2];
    u8 second[0x14];
    NavigationOptions options;
} NavigationCursor;

typedef struct {
    void *task;
    void *parent;
    u8 index;
    u8 unknown_09;
    u8 byte_0A;
    u8 unknown_0B;
    u8 window[0x2C];
    NavigationUnit unit;
    NavigationCursor cursor;
    u32 *entries;
} NavigationState;

typedef struct {
    s16 top;
    s16 row;
} NavigationPosition;

typedef struct {
    s16 status;
    u8 unknown_02[2];
    u8 mode;
    u8 byte_05;
    u8 unknown_06[2];
    u16 value_08;
    u8 unknown_0A[6];
    u16 value_10;
    u8 unknown_12[2];
    u32 value_14;
    u32 selected;
    u32 value_1C;
    u8 unknown_20[0x424];
    NavigationPosition positions[1];
} NavigationControl;

typedef struct {
    u16 state;
    u8 unknown_02[0x12];
    u16 argument;
} TaskEvent;

extern NavigationControl *gBattleNavigationControl __asm__("data_0200F438");
extern void *ReadTaskParentPointer(const void *object) __asm__("func_08005BF8");
extern void InitializeBattleMenuLayoutAndBuffers(NavigationState *state) __asm__("func_08027DA0");
extern void InitializeBattleMenuWindow(NavigationState *state) __asm__("func_080282D4");
extern u8 RestoreCachedSelectionAndRestart(NavigationState *state) __asm__("func_08028B20");
extern void CommitSelectionCacheAndFinishRoot(NavigationState *state) __asm__("func_0802800C");
extern u8 RefreshNativeWindowFrame(void *window) __asm__("func_08017180");
extern void BeginManagedSelectionMode(u8 mode, void *task) __asm__("func_080253B0");
extern void RestartSelectionControls(NavigationState *state) __asm__("func_080282A4");
extern u8 DeliverManagedSelectionPendingCommand(NavigationState *state) __asm__("func_08028350");
extern u8 RouteManagedSelectionResult(NavigationState *state) __asm__("func_0802839C");
extern u8 FinishManagedSelectionTransitionIfReady(NavigationState *state) __asm__("func_08028D88");
extern u8 PollBattleMenuSelectionInput(NavigationState *state) __asm__("func_08028970");
extern void PrepareManagedSelectionTransition(NavigationState *state) __asm__("func_08028CA4");
extern void UpdateManagedSelectionWidgets(void *window) __asm__("func_08016234");
extern void UpdateSelectionBoundaryFlags(void *control) __asm__("func_08017E28");
extern u16 MapVisibleRowToSelectionIndex(NavigationUnit *unit, u32 row) __asm__("func_08017B68");

enum BattleNavigationMenuTaskState {
    BATTLE_MENU_INITIALIZE = 0,
    BATTLE_MENU_IDLE = 1,
    BATTLE_MENU_EXIT = 3,
    BATTLE_MENU_BUILD_LAYOUT = 0x100,
    BATTLE_MENU_DELIVER_PENDING_COMMAND = 0x101,
    BATTLE_MENU_POLL_SELECTION = 0x102,
    BATTLE_MENU_ROUTE_RESULT = 0x103,
    BATTLE_MENU_COMMIT_AND_RELEASE = 0x104,
    BATTLE_MENU_WAIT_FRAME_AND_BEGIN_MODE = 0x105,
    BATTLE_MENU_REFRESH_ONLY = 0x106,
    BATTLE_MENU_RESTART_FOR_MODE = 0x107,
    BATTLE_MENU_WAIT_SECONDARY_TRANSITION = 0x108,
    BATTLE_MENU_UPDATE_SECONDARY_BOUNDARY = 0x109,
};

u32 StepBattleNavigationSelectionTask(void *task, TaskEvent *event,
                                      NavigationState *state) __asm__("func_08028DE0");
u32 StepBattleNavigationSelectionTask(void *task, TaskEvent *event, NavigationState *state)
{
    switch (event->state) {
    case BATTLE_MENU_INITIALIZE:
        state->task = task;
        state->parent = ReadTaskParentPointer(task);
        state->index = event->argument;
        break;
    case BATTLE_MENU_IDLE:
        break;
    case BATTLE_MENU_BUILD_LAYOUT:
        InitializeBattleMenuLayoutAndBuffers(state);
        InitializeBattleMenuWindow(state);
        if (RestoreCachedSelectionAndRestart(state))
            event->state = BATTLE_MENU_REFRESH_ONLY;
        else
            event->state = BATTLE_MENU_DELIVER_PENDING_COMMAND;
        break;
    case BATTLE_MENU_COMMIT_AND_RELEASE:
        CommitSelectionCacheAndFinishRoot(state);
        event->state = BATTLE_MENU_EXIT;
        break;
    case BATTLE_MENU_WAIT_FRAME_AND_BEGIN_MODE:
        if (RefreshNativeWindowFrame(state->window)) {
            NavigationOptions *options = &state->cursor.options;

            BeginManagedSelectionMode(options->mode, state->task);
            event->state = BATTLE_MENU_REFRESH_ONLY;
        }
        break;
    case BATTLE_MENU_RESTART_FOR_MODE:
        gBattleNavigationControl->mode = state->index + 1;
        RestartSelectionControls(state);
        event->state = BATTLE_MENU_DELIVER_PENDING_COMMAND;
        break;
    case BATTLE_MENU_DELIVER_PENDING_COMMAND:
        if (DeliverManagedSelectionPendingCommand(state))
            event->state = BATTLE_MENU_POLL_SELECTION;
        break;
    case BATTLE_MENU_ROUTE_RESULT:
        if (RouteManagedSelectionResult(state))
            event->state = BATTLE_MENU_COMMIT_AND_RELEASE;
        break;
    case BATTLE_MENU_WAIT_SECONDARY_TRANSITION:
        if (FinishManagedSelectionTransitionIfReady(state))
            event->state = BATTLE_MENU_POLL_SELECTION;
        UpdateManagedSelectionWidgets(state->window);
        break;
    case BATTLE_MENU_POLL_SELECTION:
        if (PollBattleMenuSelectionInput(state)) {
            switch (gBattleNavigationControl->status) {
            case 0:
                break;
            case -1:
                event->state = BATTLE_MENU_ROUTE_RESULT;
                break;
            case -2:
                PrepareManagedSelectionTransition(state);
                event->state = BATTLE_MENU_WAIT_SECONDARY_TRANSITION;
                break;
            case -3:
                event->state = BATTLE_MENU_UPDATE_SECONDARY_BOUNDARY;
                break;
            default:
                if (state->cursor.options.selection == gBattleNavigationControl->status) {
                    NavigationPosition *position =
                        &gBattleNavigationControl->positions[state->index];

                    position->top = state->unit.top;
                    position->row = (u8)state->cursor.row;
                    event->state = BATTLE_MENU_WAIT_FRAME_AND_BEGIN_MODE;
                } else {
                    event->state = BATTLE_MENU_ROUTE_RESULT;
                }
                break;
            }
        }
        UpdateManagedSelectionWidgets(state->window);
        break;
    case BATTLE_MENU_REFRESH_ONLY:
        UpdateManagedSelectionWidgets(state->window);
        break;
    case BATTLE_MENU_UPDATE_SECONDARY_BOUNDARY:
        UpdateSelectionBoundaryFlags(state->cursor.second);
        UpdateManagedSelectionWidgets(state->window);
        if (gBattleNavigationControl->mode == 2)
            gBattleNavigationControl->selected =
                state->entries[MapVisibleRowToSelectionIndex(&state->unit, state->cursor.row)];
        event->state = BATTLE_MENU_POLL_SELECTION;
        break;
    }
    return 0;
}
