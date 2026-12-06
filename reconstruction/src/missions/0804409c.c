#include "abi/upstream/shubshub/headers-bad4d0d19d61/ffta.h" /* Imported from https://github.com/shubshub/fftadecomp; commit e1149cf7e771448e8d531abeded13923916237fc; src/0804409C.c; SHA256 1e443539f31af3bb32706b138ede811653ff7abe1fd5f64fc416dc597e63ef0b; upstream contributors; original notices retained; no additional license grant inferred. */

enum MenuSlotSelectionCapacity {
    MENU_SLOT_SPECIFICATION_COUNT = 5,
    MENU_SLOT_ENTRY_COUNT = 6
};

struct MenuSlotSelectionSpecification {
    u8 slot : 3;
    u8 unknown_03 : 5;
    u8 unknown_01;
    u8 selection : 5;
    u8 selection_flags : 2;
    u8 unknown_17 : 1;
    u8 unknown_03_bytes[3];
} __attribute__((packed));

struct MenuSlotSelectionSource {
    u8 unknown_000[0x224];
    struct MenuSlotSelectionSpecification entries[MENU_SLOT_SPECIFICATION_COUNT];
};

struct SelectableMenuSlotEntry {
    u16 active : 1;
    u16 unknown_01 : 15;
    u8 unknown_02;
    u8 slot;
    u8 unknown_04[0x30];
};

struct MenuSlotSelectionContext {
    struct MenuSlotSelectionSource *source;
    u8 unknown_004[0x7B4];
    struct SelectableMenuSlotEntry entries[MENU_SLOT_ENTRY_COUNT];
};

struct SavedMenuSlotSelection {
    u8 unknown_0000[0x1F69];
    u8 selected;
    u8 unknown_1F6A[0xEEA];
    u8 selection : 5;
    u8 unknown_05 : 3;
};

extern struct MenuSlotSelectionContext *gMenuSlotSelectionContext __asm__("g_state_03002810");
extern struct SavedMenuSlotSelection gSavedMenuSlotSelection __asm__("g_state_02000000");

/* Complete target: [0x0804409C, 0x0804413C), 160 bytes. */
void CommitMenuSlotSelections(void) __asm__("func_0804409C");
void CommitMenuSlotSelections(void)
{
    struct MenuSlotSelectionSpecification *entries = gMenuSlotSelectionContext->source->entries;
    s32 index;

    gSavedMenuSlotSelection.selected = gMenuSlotSelectionContext->entries[0].slot + 1;
    gSavedMenuSlotSelection.selection = gMenuSlotSelectionContext->entries[0].slot + 1;
    for (index = 0; index < MENU_SLOT_SPECIFICATION_COUNT; index++) {
        u8 slot = entries[index].slot;

        if (slot != 0 && !entries[index].selection_flags &&
            gMenuSlotSelectionContext->entries[slot].active)
            entries[index].selection = gMenuSlotSelectionContext->entries[slot].slot + 1;
    }
}
