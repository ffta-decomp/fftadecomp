#include "abi/upstream/shubshub/headers-bad4d0d19d61/ffta.h" /* Imported from https://github.com/shubshub/fftadecomp; commit e1149cf7e771448e8d531abeded13923916237fc; src/0805F824.c; SHA256 1f0b271a1ca97dd121adcf158798987030cd9dc8a62d03af342cb7b07a57e345; upstream contributors; original notices retained; no additional license grant inferred. */

typedef struct {
    u8 unknown_00[0x20];
} MenuList;

typedef struct {
    u8 unknown_00[0x11];
    s8 index;
} Cursor;

typedef struct {
    u8 mode;
    s8 count;
    u8 unknown_02[0x3A];
    MenuList list;
    Cursor cursor;
} Menu;

typedef struct {
    u16 held;
    u16 unknown_02;
    u16 pressed;
} InputState;

typedef struct {
    u8 type;
    u8 flags;
    u16 id;
} MenuRecord;

typedef struct {
    u8 unknown_00[0x1B];
    u8 second_count;
    u8 unknown_1C[4];
    MenuRecord *records[1];
} MenuState;

extern InputState gNativePanelInput __asm__("data_03000000");
extern MenuState *gNativePanelState __asm__("data_0200F44C");
extern void NavigateMenuPage(Menu *menu, u8 direction) __asm__("func_0805F774");
extern void UpdateListRowValue(MenuList *list, s8 index, u8 value) __asm__("func_08017AF4");
extern void DispatchIndexedDefinition(u16 song_id) __asm__("func_08141540");
extern void ConsumePressedInput(InputState *input) __asm__("func_080023D0");
extern void ClearPanelIndicatorTiles(u8 enabled) __asm__("func_0806144C");
extern void WritePanelIndicatorTiles(void) __asm__("func_080613D0");
extern void SetCursorRow(Cursor *cursor, u8 index) __asm__("func_08017FB0");

enum NativePanelNavigationInput {
    PANEL_NAV_UP = 0x40,
    PANEL_NAV_DOWN = 0x80,
    PANEL_NAV_PAGE = 0x200
};

/* Complete target: [0x0805F824, 0x0805FA4C), 552 bytes, 248 instructions. */
u8 PollNativePanelRowNavigation(Menu *menu) __asm__("func_0805F824");
u8 PollNativePanelRowNavigation(Menu *menu)
{
    Cursor *cursor = &menu->cursor;
    s8 row = 0;
    u8 changed = 0;
    u16 pressed = gNativePanelInput.pressed;
    u16 held = gNativePanelInput.held;
    s8 oldRow;
    s32 i;

    if (pressed & PANEL_NAV_DOWN)
    {
        if ((held & PANEL_NAV_PAGE) && menu->mode != 1 && menu->mode != 5)
        {
            NavigateMenuPage(menu, PANEL_NAV_DOWN);
            return 1;
        }
        row = cursor->index;
        oldRow = row;
        UpdateListRowValue(&menu->list, row, 0xFF);
        if (menu->count > 1 && menu->mode != 5)
            DispatchIndexedDefinition(0x6D);
        ConsumePressedInput(&gNativePanelInput);
        row++;
        if (row >= menu->count)
        {
            row = 0;
            if (menu->mode == 5)
            {
                for (i = 0; i < 2; i++)
                {
                    MenuRecord *record = gNativePanelState->records[gNativePanelState->second_count - 2 + i];
                    if (record && record->id && (record->flags & 1))
                        row++;
                }
            }
        }
        if (menu->mode == 5 && row != oldRow)
            DispatchIndexedDefinition(0x6D);
        changed = 1;
    }
    else if (pressed & PANEL_NAV_UP)
    {
        if ((held & PANEL_NAV_PAGE) && menu->mode != 1 && menu->mode != 5)
        {
            NavigateMenuPage(menu, PANEL_NAV_UP);
            return 1;
        }
        row = cursor->index;
        oldRow = row;
        UpdateListRowValue(&menu->list, row, 0xFF);
        if (menu->count > 1 && menu->mode != 5)
            DispatchIndexedDefinition(0x6D);
        ConsumePressedInput(&gNativePanelInput);
        row--;
        if (menu->mode == 5)
        {
            for (i = 2; i > 0; i--)
            {
                MenuRecord *record = gNativePanelState->records[gNativePanelState->second_count - 3 + i];
                if (record && record->id && (record->flags & 1))
                    break;
            }
            if (row < i)
                row = menu->count - 1;
        }
        else if (row < 0)
            row = menu->count - 1;
        if (menu->mode == 5 && row != oldRow)
            DispatchIndexedDefinition(0x6D);
        changed = 1;
    }
    if (changed)
    {
        if (menu->mode == 5)
        {
            if (row == 2)
                ClearPanelIndicatorTiles(0);
            else
            {
                MenuRecord *record = gNativePanelState->records[gNativePanelState->second_count - 2 + row];
                if (record && record->id && !(record->flags & 1))
                    WritePanelIndicatorTiles();
                else
                    ClearPanelIndicatorTiles(0);
            }
        }
        SetCursorRow(cursor, row);
        UpdateListRowValue(&menu->list, row, 0x0B);
    }
    return changed;
}
