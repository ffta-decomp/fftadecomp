#include "abi/upstream/shubshub/headers-bad4d0d19d61/ffta.h" /* Imported from https://github.com/shubshub/fftadecomp; commit e1149cf7e771448e8d531abeded13923916237fc; src/080B8100.c; SHA256 96ac664957ac286727044ef4fa744067f77e74bc17ad38559173e0b67ecc80a1; upstream contributors; original notices retained; no additional license grant inferred. */

enum { ROSTER_MENU_UNIT_CAPACITY = 24, ROSTER_MENU_DISPLAY_COUNT = 7, ROSTER_MENU_STATE_STORAGE = 34 };

typedef struct {
    u8 unknown_00[0x28];
    u16 flags;
    u8 unknown_2a[0xde];
} RosterMenuUnitView;

typedef struct {
    const void *resource;
    u8 unknown_04[8];
    s16 x;
    s16 y;
    u16 field_10;
    u16 field_12;
    u16 field_14;
    u16 field_16;
    u8 unknown_18[8];
} RosterMenuDisplayRecord;

typedef struct {
    u16 current;
    u16 depth;
    u16 states[ROSTER_MENU_STATE_STORAGE];
} RosterMenuStateStack;

typedef struct {
    void *parent;
    u8 unknown_04[8];
    RosterMenuUnitView *units[ROSTER_MENU_UNIT_CAPACITY];
    u8 unknown_06c[0x110];
    RosterMenuDisplayRecord display[ROSTER_MENU_DISPLAY_COUNT];
    u8 unknown_25c[4];
    s8 count;
    u8 unknown_261[3];
    RosterMenuStateStack stack;
} RosterUnitSelectionMenu;

typedef struct {
    u8 unknown_00[0x14];
    u8 selection;
} RosterMenuSortState;

typedef void (*RosterMenuBufferInitializer)(void *destination, u32 size);
extern RosterMenuBufferInitializer const gRosterMenuClearCallbacks[] __asm__("g_callbacks_0836D4B8");
extern RosterMenuSortState gRosterMenuSortState __asm__("g_state_020020D0");
extern RosterMenuUnitView gRosterMenuUnits[] __asm__("g_state_02000080");
extern const u8 gRosterMenuDisplayResource0[] __asm__("data_08391670");
extern const u8 gRosterMenuDisplayResource1[] __asm__("data_0839167E");
extern const u8 gRosterMenuDisplayResource2[] __asm__("data_08391644");
extern const u8 gRosterMenuDisplayResource3[] __asm__("data_0839163C");
extern const u8 gRosterMenuDisplayResource4[] __asm__("data_0839164C");
extern const u8 gRosterMenuDisplayResource5[] __asm__("data_08391660");
extern const u8 gRosterMenuDisplayResource6[] __asm__("data_08391668");
extern void *AllocateGlobalPoolBytes(u32 size) __asm__("func_08022840");
extern void ReleaseGlobalPoolAllocation(void *allocation) __asm__("func_08022854");
extern s32 ReadUnitField(const RosterMenuUnitView *unit, u32 selector) __asm__("func_080C7EA4");
extern void BuildRosterUnitOrder(u8 selection, u8 *order) __asm__("func_08071DC8");
extern void InitializeUnitTaskRecordState(void) __asm__("func_0802B960");

static inline void PushRosterMenuState(RosterMenuStateStack *stack, u16 state)
{
    stack->current = state;
    stack->states[stack->depth++] = state;
}

/* Complete [0x080B8100, 0x080B8414): 788 bytes, 363 reachable instructions. */
RosterUnitSelectionMenu *CreateRosterUnitSelectionMenu(void *parent, RosterMenuUnitView *unit, s32 count) __asm__("func_080B8100");
RosterUnitSelectionMenu *CreateRosterUnitSelectionMenu(void *parent, RosterMenuUnitView *unit, s32 count)
{
    RosterUnitSelectionMenu *menu = AllocateGlobalPoolBytes(sizeof(*menu));
    s32 accepted;
    u8 *order;
    s32 prefix;
    s32 i;
    s32 j;

    gRosterMenuClearCallbacks[0](menu, sizeof(*menu));
    menu->parent = parent;
    accepted = 0;
    for (i = 0; i < count; i++, unit++) {
        if (!ReadUnitField(unit, 1))
            continue;
        if (unit->flags & 4)
            continue;
        if (unit->flags & 0x18)
            continue;
        menu->units[accepted++] = unit;
    }
    menu->count = accepted;
    order = AllocateGlobalPoolBytes(ROSTER_MENU_UNIT_CAPACITY);
    BuildRosterUnitOrder(gRosterMenuSortState.selection, order);
    prefix = 0;
    for (i = 0; i < ROSTER_MENU_UNIT_CAPACITY && order[i] != 0xff; i++) {
        for (j = prefix; j < menu->count; j++) {
            RosterMenuUnitView *preferred = &gRosterMenuUnits[order[i]];

            if (preferred == menu->units[j]) {
                menu->units[j] = menu->units[prefix];
                menu->units[prefix] = preferred;
                prefix++;
                break;
            }
        }
    }
    ReleaseGlobalPoolAllocation(order);

    menu->display[0].resource = gRosterMenuDisplayResource0;
    menu->display[0].x = 192;
    menu->display[0].y = 128;
    menu->display[0].field_14 = 2;
    menu->display[0].field_16 = 0;
    menu->display[0].field_10 = 4;
    menu->display[0].field_12 = 0;

    menu->display[1].resource = gRosterMenuDisplayResource1;
    menu->display[1].x = 192;
    menu->display[1].y = 128;
    menu->display[1].field_14 = 2;
    menu->display[1].field_16 = 0;
    menu->display[1].field_10 = 4;
    menu->display[1].field_12 = 0;

    menu->display[2].resource = gRosterMenuDisplayResource2;
    menu->display[2].x = 32;
    menu->display[2].y = 16;
    menu->display[2].field_14 = 2;
    menu->display[2].field_16 = 0;
    menu->display[2].field_10 = 4;
    menu->display[2].field_12 = 0;

    menu->display[3].resource = gRosterMenuDisplayResource3;
    menu->display[3].x = 208;
    menu->display[3].y = 16;
    menu->display[3].field_14 = 2;
    menu->display[3].field_16 = 0;
    menu->display[3].field_10 = 4;
    menu->display[3].field_12 = 0;

    menu->display[4].resource = gRosterMenuDisplayResource4;
    menu->display[4].x = 80;
    menu->display[4].y = 20;
    menu->display[4].field_14 = 0;
    menu->display[4].field_16 = 2;
    menu->display[4].field_10 = 0;
    menu->display[4].field_12 = 4;

    menu->display[5].resource = gRosterMenuDisplayResource5;
    menu->display[5].x = 16;
    menu->display[5].y = 88;
    menu->display[5].field_14 = 2;
    menu->display[5].field_16 = 0;
    menu->display[5].field_10 = 4;
    menu->display[5].field_12 = 0;

    menu->display[6].resource = gRosterMenuDisplayResource6;
    menu->display[6].x = 224;
    menu->display[6].y = 88;
    menu->display[6].field_14 = 2;
    menu->display[6].field_16 = 0;
    menu->display[6].field_10 = 4;
    menu->display[6].field_12 = 0;

    PushRosterMenuState(&menu->stack, 9);
    PushRosterMenuState(&menu->stack, 5);
    PushRosterMenuState(&menu->stack, 4);
    PushRosterMenuState(&menu->stack, 1);
    menu->stack.current = 0;
    InitializeUnitTaskRecordState();
    return menu;
}
