/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ece7856b4816550174d46a7e6e9b246a5a70a54c
 * Original file: src/08029188.c
 * Original SHA-256: f54c18a283e2d716849c15fab50fe6e285a446d26899574f224c961f080e06c9
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred. Local verification recorded in data/upstream-imports.json.
 */
#include "abi/interfaces/08001fec_bindings.h"

typedef struct {
    u16 mode;
    u8 unknown_02[0x12];
    u16 selection;
} MenuEvent;

typedef struct {
    u8 unknown_00[0x28];
} TileRegion;

typedef struct {
    u8 x;
    u8 y;
    u8 width;
    u8 height;
} WindowBounds;

typedef struct {
    void *owner;
    u32 timer;
    u8 selection;
    u8 unknown_09[3];
    TileRegion region;
    u8 unknown_34[0x4C];
    WindowBounds bounds;
} MenuWork;

typedef struct {
    u8 unknown_00[0x0E];
    u16 pending;
} MenuControl;

typedef void (*CopyCallback)(void *destination, const void *source, u32 size);

extern const CopyCallback gMenuPaletteCopyCallbacks[] __asm__("data_0836D4BC");
extern u8 gMenuPaletteRestoreBuffer[] __asm__("data_030039C8");
extern MenuControl *gMenuWindowControl __asm__("data_0200F438");

void InitializeBattleMenuLayoutAndBuffers(MenuWork *work) __asm__("func_08027DA0");
void InitializeBattleMenuWindow(MenuWork *work) __asm__("func_080282D4");
void ConfigureWindow0TileBounds(u8 x, u8 y, u8 width, u8 height) __asm__("func_0802A2C0");
u8 *GetSelectionPalette(u32 index) __asm__("func_080CBA84");
void CommitSelectionCacheAndFinishRoot(MenuWork *work) __asm__("func_0802800C");
u8 RefreshNativeWindowTargetSize(TileRegion *region) __asm__("func_080172F0");
void RebuildManagedSelectionState(MenuWork *work, u32 update) __asm__("func_08025DC8");
void SetSelectionControlMode(TileRegion *region, u8 appearance) __asm__("func_08017508");

enum BattleMenuWindowPhase {
    MENU_WINDOW_CAPTURE = 0,
    MENU_WINDOW_IDLE = 1,
    MENU_WINDOW_INITIALIZE = 0x100,
    MENU_WINDOW_WAIT_SIZE = 0x101,
    MENU_WINDOW_WAIT_PENDING = 0x102,
    MENU_WINDOW_WAIT_FINAL_SIZE = 0x103,
    MENU_WINDOW_RESTORE_PALETTE = 0x104
};

/* Complete [0x08029188, 0x080292A0): 280 bytes. */
u32 StepBattleMenuWindowLifecycle(void *owner, MenuEvent *event, MenuWork *work) __asm__("func_08029188");
u32 StepBattleMenuWindowLifecycle(void *owner, MenuEvent *event, MenuWork *work)
{
    switch (event->mode) {
    case MENU_WINDOW_CAPTURE:
        work->owner = owner;
        work->timer = 0;
        work->selection = event->selection;
        break;
    case MENU_WINDOW_IDLE:
        break;
    case MENU_WINDOW_INITIALIZE:
        {
            WindowBounds *bounds = &work->bounds;

            InitializeBattleMenuLayoutAndBuffers(work);
            InitializeBattleMenuWindow(work);
            ConfigureWindow0TileBounds(bounds->x, bounds->y, bounds->width, bounds->height);
            event->mode = MENU_WINDOW_WAIT_SIZE;
        }
        break;
    case MENU_WINDOW_RESTORE_PALETTE:
        {
            const CopyCallback *callbacks;
            u8 *destination;

            ConfigureWindow0TileBounds(0, 0, 0, 0);
            callbacks = gMenuPaletteCopyCallbacks;
            destination = gMenuPaletteRestoreBuffer;
            callbacks[0](destination, GetSelectionPalette(11) + 8, 6);
            destination += 0x12;
            callbacks[0](destination, GetSelectionPalette(11) + 0x1A, 6);
            CommitSelectionCacheAndFinishRoot(work);
            event->mode = 3;
        }
        break;
    case MENU_WINDOW_WAIT_SIZE:
        if (RefreshNativeWindowTargetSize(&work->region)) {
            RebuildManagedSelectionState(work, 1);
            event->mode = MENU_WINDOW_WAIT_PENDING;
        }
        break;
    case MENU_WINDOW_WAIT_FINAL_SIZE:
        if (RefreshNativeWindowTargetSize(&work->region))
            event->mode = MENU_WINDOW_RESTORE_PALETTE;
        break;
    case MENU_WINDOW_WAIT_PENDING:
        if (gMenuWindowControl->pending == 0) {
            SetSelectionControlMode(&work->region, 0x10);
            event->mode = MENU_WINDOW_WAIT_FINAL_SIZE;
        }
        break;
    }
    return 0;
}
