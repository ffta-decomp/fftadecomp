#define ADDRESS_02003CB0 0x02003cb0
#define ADDRESS_0200F390 0x0200f390
#define ADDRESS_0200F438 0x0200f438
#define ADDRESS_030008B0 0x030008b0
#define ADDRESS_03000990 0x03000990
#define ADDRESS_08028B95 0x08028b95
#define ADDRESS_08028BA9 0x08028ba9
#define ADDRESS_08028BBD 0x08028bbd
#define ADDRESS_08028BDD 0x08028bdd
#define ADDRESS_08028C35 0x08028c35
#define ADDRESS_08028C85 0x08028c85

#include "ffta/unsigned_types.h"
struct ManagedWidget {
    u8 unknown_00[8];
    u16 x;
    u16 y;
    u16 unknown_0c;
    u16 height;
    u8 flags;
};
struct SelectionWorkspace {
    u8 unknown_00[4];
    u8 mode;
    u8 unknown_05;
    u8 saved_primary_mode;
    u8 unknown_07;
    u16 choice;
    u8 saved_input_mode;
    u8 unknown_0b[29];
    void *text_buffer;
};
struct BattleModeRecord;
extern void RestoreManagedBattleRecordMode(struct BattleModeRecord *, u8);
extern void BuildManagedSelectionText(void *, u16, void *, void *);
/* Hook addresses are forwarded/stored here; their invocation ABI is opaque. */
extern void RegisterManagedSelectionHooks(u32, u32);
extern void RestoreManagedWidgetMode(struct ManagedWidget *, u8);
extern void WriteManagedEffectByte(u8);
#define CURRENT_SELECTION (*(struct SelectionWorkspace **)ADDRESS_0200F438)

void PrepareManagedSelectionTransition(void *state)
{
    struct ManagedWidget *primary;
    struct ManagedWidget *secondary;
    struct SelectionWorkspace *current;
    struct SelectionWorkspace *before_mode_reset;
    u8 *input_state;
    void *buffer;
    int mode;

    primary = (struct ManagedWidget *)((u32)state + 88);
    secondary = (struct ManagedWidget *)((u32)state + 108);
    before_mode_reset = CURRENT_SELECTION;
    input_state = (u8 *)ADDRESS_0200F390;
    before_mode_reset->saved_input_mode = input_state[32];
    RestoreManagedBattleRecordMode((struct BattleModeRecord *)(input_state + 28), 0);
    current = CURRENT_SELECTION;
    buffer = (void *)ADDRESS_02003CB0;
    current->text_buffer = buffer;
    BuildManagedSelectionText(buffer, current->choice, (void *)ADDRESS_030008B0,
                              (void *)ADDRESS_03000990);
    mode = CURRENT_SELECTION->mode;
    switch (mode) {
    case 3:
        RegisterManagedSelectionHooks(ADDRESS_08028BBD, ADDRESS_08028BDD);
        break;
    case 13:
    case 14:
    case 15:
        RegisterManagedSelectionHooks(ADDRESS_08028C35, ADDRESS_08028C85);
        break;
    default:
        RegisterManagedSelectionHooks(ADDRESS_08028B95, ADDRESS_08028BA9);
        break;
    }
    CURRENT_SELECTION->saved_primary_mode = primary->flags;
    if (primary->y + primary->height <= 64)
        RestoreManagedWidgetMode(primary, 0);
    else
        RestoreManagedWidgetMode(primary, 1);
    if (secondary != 0) {
        if (secondary->x <= 224 && secondary->y <= 64)
            secondary->flags &= 251;
        secondary->flags |= 64;
    }
    WriteManagedEffectByte(2);
}
