#include "graphics/map_layer_requests.h"
#include "abi/interfaces/map_layer_dependencies.h" /* Imported from https://github.com/shubshub/fftadecomp, commit ce9961e68f9b1895829cf0e982d911f5959c1cd2; src/0801FEB8.c; SHA256 70513253053bb5072cf9ee6d408716e36fcfaf45c8f1bdbb5cab5219ce12054b; original notices retained. */
#include "graphics/display_control_shadow.h"

typedef struct {
    u8 active;
    u8 mode;
    u8 phase;
    u8 unknown_03;
    const u32 *table;
    const u32 *resources;
    u8 unknown_0C[4];
    void *secondary_destination;
    void *primary_destination;
    s16 tile_x;
    s16 tile_y;
    u8 unknown_1C[4];
    u8 first;
    u8 last;
    u16 fade_frames;
} MapLayerCameraRequestView;

typedef struct {
    u8 unknown_00[0x168];
    void *pending_resource;
    void *pending_stream;
    u8 unknown_170[0x14];
    MapLayerCameraRequestView request;
} MapLayerCameraOwnerView;

/* Source-local partial layout; +0x22 is consumed as fade frames by 1F80C. */
enum { MAP_LAYER_REQUEST_PREPARE_BUFFER = 6 };

extern MapLayerCameraOwnerView MapLayerTransferOwner __asm__("g_state_02007F40");

extern void ReadMapCameraCoordinates(u16 *x, u16 *y) __asm__("func_0801E6F0");
extern u32 ReadMapTransferSurfaceAddress(void) __asm__("func_0801E6A8");
extern void ConfigureMapTransferDisplayChannel(u8 layer, u8 format, u8 mode, s16 x, s16 y,
                          void *source, void *destination) __asm__("func_0801E458");
extern u8 IsPreviousChannel0AvailableByteView(void) __asm__("func_0801E648");
extern u16 GetDisplayShadowHighBitMask(u8 layer) __asm__("func_080035A8");

/* The two readiness predicates also occur at 0x08020490 and 0x080204B0. */
static inline u8 transfer_idle(void)
{
    return MapLayerTransferOwner.pending_resource == 0;
}

static inline u32 stream_idle(void)
{
    u32 idle = 0;
    if (MapLayerTransferOwner.pending_stream == 0)
        idle = 1;
    return idle;
}

/* Complete 0x0801FEB8..0x08020008, 336 bytes. */

u8 StartMapLayerRequestAtCurrentCamera(const u32 *table, const u32 *resources, u16 fade_frames,
                 void *secondary_destination, void *primary_destination,
                 u16 first, u16 last)
{
    MapLayerCameraRequestView *request = &MapLayerTransferOwner.request;
    u16 camera_x, camera_y;
    s32 origin_x, origin_y;
    s16 offset_x, offset_y;
    void *source;

    if (!transfer_idle() || !stream_idle())
        return 0;
    ReadMapCameraCoordinates(&camera_x, &camera_y);
    origin_x = (camera_x - 8) & ~7;
    origin_x = (s16)origin_x;
    offset_x = camera_x - origin_x;
    origin_y = (camera_y - 48) & ~7;
    origin_y = (s16)origin_y;
    offset_y = camera_y - origin_y;
    source = (void *)ReadMapTransferSurfaceAddress();
    ConfigureMapTransferDisplayChannel(3, 0, 0, offset_x, offset_y, source, primary_destination);
    if (IsPreviousChannel0AvailableByteView())
        ConfigureMapTransferDisplayChannel(2, 0, 0, offset_x, offset_y, source, secondary_destination);
    request->active = 1;
    request->mode = MAP_LAYER_REQUEST_PREPARE_BUFFER;
    request->table = table;
    request->resources = resources;
    request->secondary_destination = secondary_destination;
    request->primary_destination = primary_destination;
    request->tile_x = origin_x >> 3;
    request->tile_y = origin_y >> 3;
    request->first = first;
    request->last = last;
    request->fade_frames = fade_frames;
    request->phase = 0;
    g_control_flags_03000940.display &= ~GetDisplayShadowHighBitMask(3);
    if (IsPreviousChannel0AvailableByteView()) {
        g_control_flags_03000940.display &= ~GetDisplayShadowHighBitMask(2);
    }
    AdvanceMapLayerRequest();
    return 1;
}
