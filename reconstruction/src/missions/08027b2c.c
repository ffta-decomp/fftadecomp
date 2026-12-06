#include "abi/upstream/shubshub/headers-bad4d0d19d61/ffta.h" /* Imported from https://github.com/shubshub/fftadecomp; commit e1149cf7e771448e8d531abeded13923916237fc; src/08027B2C.c; SHA256 b5f63c4f9814b5f9f48b3163e113b9429461b2eaa32d149f9e58eb62960b952f; upstream contributors; original notices retained; no additional license grant inferred. */

enum { BATTLE_CONTEXT_MENU_OPTION_COUNT = 6 };

typedef struct {
    u8 unknown_00;
    u8 y;
    u8 unknown_02;
    u8 height;
    u16 count;
    u8 unknown_06[0xE];
} BattleContextMenuLayout;

typedef struct {
    u8 unknown_00[0x80];
    BattleContextMenuLayout layout;
    u32 *items;
    u8 *enabled;
} BattleContextMenuPanel;

typedef struct {
    u8 unknown_00[0x480];
    u8 order[BATTLE_CONTEXT_MENU_OPTION_COUNT];
} BattleContextMenuOrderState;

typedef struct {
    u8 unknown_0000[0x2190];
    u8 phase;
    u8 unknown_2191[0x3C2A - 0x2191];
    u8 entry;
} BattleContextMenuGameState;

typedef struct {
    u8 unknown_00[7];
    u8 restrict_selection;
    u8 unknown_08[4];
} BattleContextMenuRule;

extern BattleContextMenuOrderState *gBattleContextMenuOrderState __asm__("data_0200F438");
extern BattleContextMenuGameState gBattleContextMenuGameState __asm__("g_state_02000000");
extern const BattleContextMenuRule gBattleContextMenuRules[] __asm__("g_table_08563A70");

u8 GetGameFlag(u16 bit_index) __asm__("func_080C9540");
u8 ReadSaveByte(u16 index) __asm__("func_080C95A8");
u8 ActorPassesRecordStatusGate(void) __asm__("func_08027AE8");
void *GetContentConsumerContext(void) __asm__("func_08096D7C");
void *FindContentEntryWithUnitFlag12(void *context) __asm__("func_08099544");

/* Complete target: [0x08027B2C, 0x08027D10), 484 bytes, 209 instructions.
 *
 * Fills the option list of the mode 1 menu for func_08027DA0, its only
 * caller.  The tests are the ones func_08028FF4 makes for the same option
 * numbers; as there, the ROM calls ActorPassesRecordStatusGate for option 3 and has the
 * pair GetContentConsumerContext, FindContentEntryWithUnitFlag12 in line for option 5.
 *
 * The doubling is a shift: stored to a u8 it is narrowed to u8 arithmetic,
 * so the count loaded for `height` is reused (`adds r1, r0`).  Written `* 2`
 * it stays an int multiply and the count is loaded a third time.
 */
void BuildBattleContextMenuOptions(BattleContextMenuPanel *panel) __asm__("func_08027B2C");
void BuildBattleContextMenuOptions(BattleContextMenuPanel *panel)
{
    BattleContextMenuLayout *layout = &panel->layout;
    s32 index;

    panel->items[0] = 1;
    gBattleContextMenuOrderState->order[0] = 1;
    index = 1;
    if (GetGameFlag(2) != 0) {
        layout->count--;
    } else {
        panel->items[1] = 2;
        gBattleContextMenuOrderState->order[1] = 2;
        index = 2;
    }

    if (GetGameFlag(2) != 0) {
        layout->count--;
    } else {
        if (GetGameFlag(0x207) != 0) {
            panel->items[index] = 3;
        } else {
            panel->items[index] = 7;
        }
        if (ActorPassesRecordStatusGate() == 0) {
            panel->enabled[index] = 0;
        }
        gBattleContextMenuOrderState->order[index] = 3;
        index++;
    }

    panel->items[index] = 4;
    gBattleContextMenuOrderState->order[index] = 4;
    index++;

    if (GetGameFlag(2) != 0) {
        layout->count--;
    } else {
        const BattleContextMenuRule *entry = &gBattleContextMenuRules[gBattleContextMenuGameState.entry];
        panel->items[index] = 5;
        if (FindContentEntryWithUnitFlag12(GetContentConsumerContext()) == 0 ||
            gBattleContextMenuGameState.phase == 2 || entry->restrict_selection != 0) {
            panel->enabled[index] = 0;
        }
        gBattleContextMenuOrderState->order[index] = 5;
        index++;
    }

    if (GetGameFlag(2) != 0) {
        layout->count--;
    } else {
        panel->items[index] = 6;
        gBattleContextMenuOrderState->order[index] = 6;
        if (ReadSaveByte(13) == 1) {
            panel->enabled[index] = 0;
        }
    }

    layout->height = layout->count;
    if (layout->count <= 5) {
        layout->y += (BATTLE_CONTEXT_MENU_OPTION_COUNT - layout->count) << 1;
    }
}
