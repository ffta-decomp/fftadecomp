#include "graphics/map_layer_requests.h"
#include "abi/interfaces/map_layer_dependencies.h" /* Imported from https://github.com/shubshub/fftadecomp, commit a36df49823c136dff16ff4dca748caa6d83a113d; src/080200C8.c; SHA256 27c8e160670825cfca413f23442fa86bb639a3f3efda1a472b185e6c851c0ec4; original notices retained. */
#include "graphics/display_control_shadow.h"

/* Complete 0x080200C8..0x08020274: 428 bytes, 203 instructions, with the
 * literal pools at 0x0802013C (three words) and 0x08020270.  Starts a mode-0 layer request for the selected
 * resource's current layer: the scroll target comes from the layer's
 * position entry, then the selection advances to the next layer. */

/* Packed, as in the module's other readers of these records (src/08020008.c,
 * src/0802006C.c, src/08020274.c, src/08020628.c): the ROM reads every u32
 * and s16 field byte by byte (0x080200F2-0x0802010E, 0x08020148-0x0802018C,
 * 0x080201E2-0x080201FC).  Without it the function is 347 bytes off. */
typedef struct __attribute__((packed)) {
    u8 unknown_00[0x50];
    u32 layer_data_offset;
    u32 unknown_54;
} PackedMapLayerResourceRecord;

/* Signed coordinates: they become the request's target_x/target_y, which
 * AdvanceMapLayerRequest reads with ldrsh and compares against -0x8000
 * (0x0801F884/0x0801F888 and 0x0801F890, src/0801F80C.c). */
typedef struct __attribute__((packed)) {
    s16 x;
    s16 y;
} PackedMapLayerPosition;

typedef struct __attribute__((packed)) {
    u32 graphics_offset;
    u32 palette_offset;
    u32 layers_offset;
    u8 unknown_0C;
    u8 variable_counts;
    u8 indices[10];
    PackedMapLayerPosition positions[0];
} PackedMapLayerData;

typedef struct {
    u16 resource_index;
    u8 unknown_02[0x26];
    u8 entry;
    u8 layer;
} MapLayerSelectionView;

typedef struct {
    u8 active;
    u8 mode;
    u8 phase;
    u8 unknown_03;
    const u8 *table;
    const u8 *resources;
    const u32 *layers;
    void *secondary_destination;
    void *primary_destination;
    s16 tile_x;
    s16 tile_y;
    u8 unknown_1C[4];
    u8 first;
    u8 last;
    u16 fade_frames;
    s16 target_x;
    s16 target_y;
} MapLayerSelectedRequestView;

typedef struct {
    u8 unknown_00[0x168];
    void *pending_resource;
    void *pending_stream;
    u8 unknown_170[0x14];
    MapLayerSelectedRequestView request;
} MapLayerSelectedOwnerView;

/* Source-local partial layout; +0x22 is consumed as fade frames by 1F80C. */
enum { MAP_LAYER_REQUEST_CHECK_TARGET = 0 };

extern MapLayerSelectedOwnerView MapLayerTransferOwner __asm__("g_state_02007F40");
extern const PackedMapLayerResourceRecord MapLayerResourceRecords[] __asm__("data_08569104");
extern MapLayerSelectionView CurrentMapLayerSelection __asm__("data_02007F10");

extern u16 GetDisplayShadowHighBitMask(u8 layer) __asm__("func_080035A8");
extern u8 IsPreviousChannel0AvailableByteView(void) __asm__("func_0801E648");

/* An inlined copy of func_08020490 (src/08020490.c). */
static inline u8 transfer_idle(void)
{
    return MapLayerTransferOwner.pending_resource == 0;
}

/* An inlined copy of func_080204B0 (src/080204B0.c). */
static inline u32 stream_idle(void)
{
    u32 idle = 0;

    if (MapLayerTransferOwner.pending_stream == 0)
        idle = 1;
    return idle;
}


u8 StartSelectedMapLayerRequest(u16 fade_frames, void *secondary_destination, void *primary_destination)
{
    MapLayerSelectedRequestView *request = &MapLayerTransferOwner.request;
    /* The offset is from the table's start: the ROM adds it to the same
     * register (r2) it indexes the table with (0x080200EC, 0x08020110). */
    const u8 *resource_base = (const u8 *)MapLayerResourceRecords;
    const PackedMapLayerResourceRecord *record = &MapLayerResourceRecords[CurrentMapLayerSelection.resource_index];
    const PackedMapLayerData *data = (const PackedMapLayerData *)(resource_base + record->layer_data_offset);
    const u8 *graphics;
    const u8 *palettes;
    const u32 *layers;

    if (!transfer_idle() || !stream_idle())
        return 0;
    graphics = (const u8 *)data + data->graphics_offset;
    palettes = (const u8 *)data + data->palette_offset;
    layers = (const u32 *)((const u8 *)data + data->layers_offset);
    if (data->variable_counts == 0) {
        request->first = CurrentMapLayerSelection.layer;
        request->last = CurrentMapLayerSelection.layer;
    } else {
        /* u8 locals: end is narrowed (lsls/lsrs #24 at 0x080201C6) before
         * the - 1; folded into the stores it is 57 or 211 bytes off. */
        u8 first = data->indices[CurrentMapLayerSelection.layer];
        u8 end = data->indices[CurrentMapLayerSelection.layer + 1];

        first -= data->indices[0];
        end -= data->indices[0];
        request->first = first;
        request->last = end - 1;
    }
    request->target_x = data->positions[CurrentMapLayerSelection.layer].x;
    request->target_y = data->positions[CurrentMapLayerSelection.layer].y;
    request->active = 1;
    request->mode = MAP_LAYER_REQUEST_CHECK_TARGET;
    request->phase = CurrentMapLayerSelection.layer;
    request->table = graphics;
    request->resources = palettes;
    request->layers = layers;
    request->secondary_destination = secondary_destination;
    request->primary_destination = primary_destination;
    request->fade_frames = fade_frames;
    g_control_flags_03000940.display &= ~GetDisplayShadowHighBitMask(3);
    if (IsPreviousChannel0AvailableByteView())
        g_control_flags_03000940.display &= ~GetDisplayShadowHighBitMask(2);
    CurrentMapLayerSelection.layer++;
    CurrentMapLayerSelection.entry = data->indices[CurrentMapLayerSelection.layer];
    return 1;
}
