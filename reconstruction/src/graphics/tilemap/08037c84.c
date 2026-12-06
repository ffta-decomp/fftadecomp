/* Upstream shubshub/fftadecomp aac1e1343862fc1cfc96148120ca2c6e1336334b
 * src/08037C84.c; upstream reuse/adaptation, export name only. */
#include "abi/upstream/shubshub/headers-6765b013491ac075-raw/ffta.h" /* Source reuse: shubshub/fftadecomp aac1e1343862fc1cfc96148120ca2c6e1336334b, src/08037C84.c; original notices retained, no additional license grant. */

typedef struct {
    u8 unknown_00[0x18];
    u16 *first_plane;
    u16 *second_plane;
    u8 unknown_20[8];
    u8 width;
    u8 height;
    u8 unknown_2A[0x22];
} WindowTilemapSourceView;

typedef struct {
    u8 unknown_00[8];
    u8 control_kind;
    u8 control_flag_bit0 : 1;
} WindowTilemapControlView;

typedef struct {
    u8 unknown_00[0x0C];
    u8 pair0_width;
    u8 pair0_height;
    u8 unknown_0E[2];
    u16 *pair0_destination;
    u16 *pair0_source;
    u8 unknown_18[0x0C];
    u8 pair1_width;
    u8 pair1_height;
    u8 unknown_26[2];
    u16 *pair1_destination;
    u16 *pair1_source;
    u16 window;
    u8 mode;
    u8 unknown_33[5];
    u16 field_38;
    u8 unknown_3A[4];
    u16 field_3E;
    u8 unknown_40[8];
    WindowTilemapControlView *control_record;
    u8 unknown_4C[0x80];
} MenuWindowTilemapSlotView;

typedef struct {
    u8 unknown_0000[0x954];
    MenuWindowTilemapSlotView slots[0];
} MenuWindowTilemapContextView;

extern MenuWindowTilemapContextView *MenuWindowTilemapContext __asm__("g_state_03002810");
extern WindowTilemapSourceView WindowTilemapSources[] __asm__("data_030009E0");
extern u16 WindowTilemapVramBase[] __asm__("data_06008000");

/* Pair 0 reads the second plane and pair 1 reads the first plane. Both
 * destinations intentionally share the same VRAM base. Keep the individual
 * context/width reloads: the original does not cache a slot or window pointer.
 * The control byte and low-bit flag retain only their observed numeric roles. */
void ConfigureMenuWindowTilemapSourcePair(u32 slot, void *control_record,
    u32 window, u32 column, u32 row, u8 mode, u32 control_kind,
    u32 control_flag_bit0) __asm__("CoreRegion_00037C84");
void ConfigureMenuWindowTilemapSourcePair(u32 slot, void *control_record, u32 window, u32 column,
                   u32 row, u8 mode, u32 control_kind, u32 control_flag_bit0)
{
    MenuWindowTilemapContext->slots[slot].pair0_width = WindowTilemapSources[window].width;
    MenuWindowTilemapContext->slots[slot].pair0_height = WindowTilemapSources[window].height;
    MenuWindowTilemapContext->slots[slot].pair0_destination = WindowTilemapVramBase;
    MenuWindowTilemapContext->slots[slot].pair0_source =
        WindowTilemapSources[window].second_plane + WindowTilemapSources[window].width * row + column;
    MenuWindowTilemapContext->slots[slot].pair1_width = WindowTilemapSources[window].width;
    MenuWindowTilemapContext->slots[slot].pair1_height = WindowTilemapSources[window].height;
    MenuWindowTilemapContext->slots[slot].pair1_destination = WindowTilemapVramBase;
    MenuWindowTilemapContext->slots[slot].pair1_source =
        WindowTilemapSources[window].first_plane + WindowTilemapSources[window].width * row + column;
    MenuWindowTilemapContext->slots[slot].window = window;
    MenuWindowTilemapContext->slots[slot].field_38 = 0;
    MenuWindowTilemapContext->slots[slot].field_3E = 0;
    MenuWindowTilemapContext->slots[slot].mode = mode;
    MenuWindowTilemapContext->slots[slot].control_record = control_record;
    MenuWindowTilemapContext->slots[slot].control_record->control_kind = control_kind;
    MenuWindowTilemapContext->slots[slot].control_record->control_flag_bit0 = control_flag_bit0;
}
