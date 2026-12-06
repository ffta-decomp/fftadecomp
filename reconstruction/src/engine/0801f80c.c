#include "graphics/map_layer_requests.h"
#include "abi/interfaces/map_layer_dependencies.h" /* Imported from https://github.com/shubshub/fftadecomp, commit ce9961e68f9b1895829cf0e982d911f5959c1cd2; src/0801F80C.c; SHA256 2512d73e03217e5c937d5507757b8d6ff1f625e2948938e3f0557f0a155e64b9; original notices retained. */
#include "graphics/display_control_shadow.h"

/* Complete 0x0801F80C..0x0801FEB6: 1706 bytes, 733 instructions.
 * The per-frame step of the layer request that func_0801FEB8 starts: scroll
 * the camera to the request's target, rebuild the two tilemap layers in
 * MapLayerTilemapBuffer, fade the new graphics in and queue the tilemap copies. */

typedef struct MapLayerDmaRequestView {
    u8 status;
    u8 kind;
    u8 unknown_02[2];
    const void *source;
    void *destination;
    u32 control;
    u8 unknown_10[8];
    struct MapLayerDmaRequestView *next;
} MapLayerDmaRequestView;

typedef struct MapLayerFadeLineView {
    s32 x;
    s32 y;
    s32 endX;
    s32 endY;
    s32 stepX;
    s32 stepY;
    s32 deltaX;
    s32 deltaY;
    s32 accumulator;
    s32 error;
    s32 remaining;
} MapLayerFadeLineView;

typedef struct {
    u8 active;
    u8 mode;
    u8 phase;
    u8 unknown_03;
    const u32 *table;
    const u32 *resources;
    const u32 *layers;
    u16 *secondary_destination;
    u16 *primary_destination;
    s16 tile_x;
    s16 tile_y;
    s16 offset_x;
    s16 offset_y;
    u8 first;
    u8 last;
    u16 fade_frames;
    s16 target_x;
    s16 target_y;
    s16 timer;
    u8 unknown_2A[2];
    u16 *buffer;
    MapLayerDmaRequestView primary_transfer;
    MapLayerDmaRequestView secondary_transfer;
    MapLayerFadeLineView fade;
} MapLayerTransferRequestView;

typedef struct {
    u8 unknown_00[0x1E];
    u16 fill_color;
    u8 unknown_20[4];
    s16 camera_x;
    s16 camera_y;
    u8 unknown_28[4];
    u16 flags;
    u8 unknown_2E[0x13A];
    void *pending_resource;
    void *pending_stream;
    u8 unknown_170[0x14];
    MapLayerTransferRequestView request;
} MapLayerTransferOwnerView;

/* Keep every original increment/guard: PREPARE_BUFFER may repeat, and
 * APPLY_PAYLOAD returns success without advancing or clearing the request. */
enum {
    MAP_LAYER_CHECK_TARGET = 0,
    MAP_LAYER_WAIT_BEFORE_SCROLL = 1,
    MAP_LAYER_WAIT_FOR_CAMERA = 2,
    MAP_LAYER_WAIT_AFTER_SCROLL = 3,
    MAP_LAYER_SYNC_SCROLL = 4,
    MAP_LAYER_CONFIGURE_DISPLAY = 5,
    MAP_LAYER_PREPARE_BUFFER = 6,
    MAP_LAYER_BUILD_SECONDARY = 7,
    MAP_LAYER_BUILD_PRIMARY = 8,
    MAP_LAYER_QUEUE_COPIES = 9,
    MAP_LAYER_COPY_ADVANCE = 10,
    MAP_LAYER_INITIALIZE_BLEND = 11,
    MAP_LAYER_ADVANCE_BLEND = 12,
    MAP_LAYER_APPLY_PAYLOAD = 13
};

extern MapLayerTransferOwnerView MapLayerTransferOwner __asm__("g_state_02007F40");
extern u16 MapLayerTilemapBuffer[] __asm__("data_02006CB0");
extern u8 MapLayerResourceScratch[] __asm__("data_02003CB0");

extern void ReadMapCameraCoordinates(u16 *x, u16 *y) __asm__("func_0801E6F0");
extern u16 StartMapCameraMotion(s16 x, s16 y, u16 speed) __asm__("func_0801BA20");
extern u8 func_0801BDB0(void);
extern void ApplyMapCameraScrollSignedView(s16 x, s16 y) __asm__("func_0801E0DC");
extern u32 ReadMapTransferSurfaceAddress(void) __asm__("func_0801E6A8");
extern void ConfigureMapTransferDisplayChannel(u8 layer, u8 format, u8 mode, s16 x, s16 y,
                          void *source, void *destination) __asm__("func_0801E458");
extern u8 IsPreviousChannel0AvailableByteView(void) __asm__("func_0801E648");
extern void BiosCpuFastSet(const void *source, void *destination, u32 control) __asm__("func_08141868");
extern void BiosLz77UnCompWram(const void *source, void *destination) __asm__("func_08141890");
extern void RedrawSelectedMapTilemapsCpuWideView(int x, int y, int layer, u16 *first, u16 *second) __asm__("func_0801B630");
extern void func_0801F6C0(const u32 *resource, u16 index, s16 x, s16 y,
                          void *first, void *second, u8 clear);
extern u16 ReadMapLayerTile(u8 layer, u16 x, u16 y) __asm__("func_0801B814");
extern void WriteMapLayerTile(u8 layer, u16 x, u16 y, u16 value) __asm__("func_0801B848");
extern void SetPrimaryUpdateFlag(void) __asm__("func_0801B878");
extern void QueueMapLayerDmaCopy32(MapLayerDmaRequestView *entry, const void *source,
                          void *destination, u16 words) __asm__("func_08000ADC");
extern void QueueMapLayerDmaFixedSource32(MapLayerDmaRequestView *entry, u32 value,
                          void *destination, u16 count) __asm__("func_08000B68");
extern u32 StartMapLayerResourceTransferUnsignedView(const u32 *resource, u16 index) __asm__("func_0801F548");
extern s32 StartMapLayerResourceStream(const u32 *table, u16 index) __asm__("func_0801F62C");
extern void func_0801E610(u8 *first, u8 *second);
extern u16 GetDisplayShadowLowBitMaskB(u8 layer) __asm__("func_080035F8");
extern u16 GetDisplayShadowHighBitMask(u8 layer) __asm__("func_080035A8");
extern void InitializeMapLayerFadeLine(MapLayerFadeLineView *state, s32 x, s32 y, s32 endX, s32 endY) __asm__("func_080075CC");
extern void AdvanceMapLayerFadeLine(MapLayerFadeLineView *state) __asm__("func_080076A0");
extern u32 IsMapLayerFadeLineComplete(const MapLayerFadeLineView *state) __asm__("func_08007880");
extern void WriteMapTerrainRunsBytePointerView(const u8 *data, const u8 *end) __asm__("func_0801F098");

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

/* An inlined copy of func_080204D0 (src/080204D0.c). */
static inline void apply_layer(const u32 *table, u16 index)
{
    const u32 *entry = table;
    u16 last;
    u32 last_offset;
    const u8 *end;
    u32 offset;

    while (!*entry)
        entry++;
    last = (*entry - 4) / 4;
    end = 0;
    last_offset = table[last];
    if (last_offset != (u32)-1)
        end = (const u8 *)table + last_offset;
    offset = table[index];
    if (offset) {
        const u8 *payload = (const u8 *)table + offset;

        if (*payload) {
            BiosLz77UnCompWram(payload, MapLayerResourceScratch);
            payload = MapLayerResourceScratch;
        } else {
            payload += 4;
        }
        WriteMapTerrainRunsBytePointerView(payload, end);
    }
}

/* Whether the camera is away from the request's target (an axis set to
 * -0x8000 keeps the camera's own coordinate).  The ROM keeps the answer as a
 * value: movs r0, #1 / movs r0, #0 / cmp r0, #0 at 0x0801F8A0..0x0801F8AA. */
static inline u8 scroll_needed(MapLayerTransferRequestView *request)
{
    u16 x, y;
    u16 target_x, target_y;

    ReadMapCameraCoordinates(&x, &y);
    target_x = x;
    target_y = y;
    if (request->target_x != -0x8000)
        target_x = request->target_x;
    if (request->target_y != -0x8000)
        target_y = request->target_y;
    if (x != target_x || y != target_y)
        return 1;
    return 0;
}


u32 AdvanceMapLayerRequest(void)
{
    MapLayerTransferRequestView *request = &MapLayerTransferOwner.request;

    switch (request->mode) {
    case MAP_LAYER_CHECK_TARGET:
        if (scroll_needed(request)) {
            request->timer = 0x20;
            request->mode++;
        } else {
            request->timer = -1;
            request->mode = MAP_LAYER_WAIT_FOR_CAMERA;
        }
        break;
    case MAP_LAYER_WAIT_BEFORE_SCROLL: {
        s16 x, y;
        s16 target_x, target_y;

        if (--request->timer)
            break;
        ReadMapCameraCoordinates(&x, &y);
        target_x = x;
        target_y = y;
        if (request->target_x != -0x8000)
            target_x = request->target_x;
        if (request->target_y != -0x8000)
            target_y = request->target_y;
        if (x != target_x || y != target_y)
            StartMapCameraMotion(target_x, target_y, 4);
        request->mode++;
        break;
    }
    case MAP_LAYER_WAIT_FOR_CAMERA:
        if (func_0801BDB0())
            break;
        if (request->timer != -1) {
            request->timer = 0x20;
            request->mode++;
        } else {
            request->mode = MAP_LAYER_SYNC_SCROLL;
        }
        break;
    case MAP_LAYER_WAIT_AFTER_SCROLL:
        if (--request->timer)
            break;
        request->mode++;
        break;
    case MAP_LAYER_SYNC_SCROLL:
        ApplyMapCameraScrollSignedView(MapLayerTransferOwner.camera_x, MapLayerTransferOwner.camera_y);
        request->mode++;
        break;
    case MAP_LAYER_CONFIGURE_DISPLAY: {
        u16 camera_x, camera_y;
        s32 origin_x, origin_y;
        void *source;

        ReadMapCameraCoordinates(&camera_x, &camera_y);
        origin_x = (camera_x - 8) & ~7;
        origin_x = (s16)origin_x;
        request->offset_x = camera_x - origin_x;
        origin_y = (camera_y - 48) & ~7;
        origin_y = (s16)origin_y;
        request->offset_y = camera_y - origin_y;
        source = (void *)ReadMapTransferSurfaceAddress();
        ConfigureMapTransferDisplayChannel(3, 0, 0, request->offset_x, request->offset_y, source,
                      request->primary_destination);
        if (IsPreviousChannel0AvailableByteView())
            ConfigureMapTransferDisplayChannel(2, 0, 0, request->offset_x, request->offset_y, source,
                          request->secondary_destination);
        request->tile_x = origin_x >> 3;
        request->tile_y = origin_y >> 3;
        request->mode++;
        break;
    }
    case MAP_LAYER_PREPARE_BUFFER:
        request->buffer = MapLayerTilemapBuffer;
        {
            /* The SDK's CpuFastFill (pret include/gba/macro.h, as
             * src/0801A15C.c defines it), written out.  The temporary's
             * slot, sp+0x18 (0x0801F9F2), lies below case 11's byte pair
             * at sp+0x1C (0x0801FC86): the frame gives it a slot at its
             * declaration. */
            volatile u32 fill = 0;

            BiosCpuFastSet((const void *)&fill, MapLayerTilemapBuffer, 0x01000400);
        }
        if (IsPreviousChannel0AvailableByteView()) {
            RedrawSelectedMapTilemapsCpuWideView(request->tile_x, request->tile_y, 0, request->buffer, 0);
            request->mode++;
        }
        break;
    case MAP_LAYER_BUILD_SECONDARY:
        if (IsPreviousChannel0AvailableByteView())
            func_0801F6C0(request->table, request->first, request->tile_x,
                          request->tile_y, request->buffer, 0, 0);
        request->mode++;
        break;
    case MAP_LAYER_BUILD_PRIMARY:
        func_0801F6C0(request->table, request->first, request->tile_x,
                      request->tile_y, 0, request->buffer + 0x400, 1);
        request->mode++;
        break;
    case MAP_LAYER_QUEUE_COPIES: {
        u16 *primary = request->buffer + 0x400;
        u16 *secondary = request->buffer;
        s16 x, y;

        if (IsPreviousChannel0AvailableByteView()) {
            for (y = request->tile_y; y < request->tile_y + 32; y++) {
                for (x = request->tile_x; x < request->tile_x + 32; x++, secondary++, primary++) {
                    if (secondary >= request->secondary_destination + 0x400) {
                        y = request->tile_y + 32;
                        break;
                    }
                    if (primary >= request->primary_destination + 0x400) {
                        y = request->tile_y + 32;
                        break;
                    }
                    if (x >= 0 && x < 64 && y >= 0 && y < 64) {
                        if (ReadMapLayerTile(0, x, y) != MapLayerTransferOwner.fill_color
                            && *secondary == MapLayerTransferOwner.fill_color
                            && *primary == MapLayerTransferOwner.fill_color)
                            *primary = ReadMapLayerTile(1, x, y);
                        if (*secondary != MapLayerTransferOwner.fill_color
                            && *primary != MapLayerTransferOwner.fill_color) {
                            if (MapLayerTransferOwner.flags & 0x800) {
                                if (ReadMapLayerTile(0, x, y) == MapLayerTransferOwner.fill_color
                                    && secondary - 32 >= request->buffer
                                    && secondary[-32] != MapLayerTransferOwner.fill_color) {
                                    /* Two stores in the ROM: 0x0801FB86, 0x0801FB92. */
                                    if (secondary - 64 >= request->buffer) {
                                        if (secondary[-64] == MapLayerTransferOwner.fill_color)
                                            *primary = MapLayerTransferOwner.fill_color;
                                    } else {
                                        *primary = MapLayerTransferOwner.fill_color;
                                    }
                                }
                            } else if (ReadMapLayerTile(0, x, y) == MapLayerTransferOwner.fill_color) {
                                WriteMapLayerTile(0, x, y, ReadMapLayerTile(1, x, y));
                                WriteMapLayerTile(1, x, y, MapLayerTransferOwner.fill_color);
                                SetPrimaryUpdateFlag();
                            } else if (ReadMapLayerTile(0, x, y) != *secondary) {
                                *primary = MapLayerTransferOwner.fill_color;
                            }
                        }
                    }
                }
            }
        }
        QueueMapLayerDmaCopy32(&request->primary_transfer, request->buffer + 0x400,
                      request->primary_destination, 0x200);
        if (IsPreviousChannel0AvailableByteView())
            QueueMapLayerDmaCopy32(&request->secondary_transfer, request->buffer,
                          request->secondary_destination, 0x200);
        request->mode++;
        break;
    }
    case MAP_LAYER_COPY_ADVANCE:
        request->mode++;
        break;
    case MAP_LAYER_INITIALIZE_BLEND: {
        u8 first_layer, second_layer;

        StartMapLayerResourceTransferUnsignedView(request->table, request->first);
        func_0801E610(&first_layer, &second_layer);
        g_control_flags_03000940.bldcnt_lo = GetDisplayShadowLowBitMaskB(3) | 0x40;
        if (IsPreviousChannel0AvailableByteView())
            g_control_flags_03000940.bldcnt_lo |= GetDisplayShadowLowBitMaskB(2);
        g_control_flags_03000940.bldcnt_hi = GetDisplayShadowLowBitMaskB(second_layer) | 0x20;
        if (IsPreviousChannel0AvailableByteView())
            g_control_flags_03000940.bldcnt_hi |= GetDisplayShadowLowBitMaskB(first_layer);
        g_control_flags_03000940.bldalpha_lo = 0;
        g_control_flags_03000940.bldalpha_hi = 16;
        InitializeMapLayerFadeLine(&request->fade, 0, 0, 16, request->fade_frames);
        g_control_flags_03000940.display |= GetDisplayShadowHighBitMask(3);
        if (IsPreviousChannel0AvailableByteView())
            g_control_flags_03000940.display |= GetDisplayShadowHighBitMask(2);
        request->mode++;
        break;
    }
    case MAP_LAYER_ADVANCE_BLEND:
        AdvanceMapLayerFadeLine(&request->fade);
        g_control_flags_03000940.bldalpha_lo = request->fade.x;
        g_control_flags_03000940.bldalpha_hi = 16 - request->fade.x;
        if (!IsMapLayerFadeLineComplete(&request->fade))
            break;
        if (!transfer_idle())
            break;
        g_control_flags_03000940.bldcnt_lo = 0;
        g_control_flags_03000940.display &= ~GetDisplayShadowHighBitMask(3);
        if (IsPreviousChannel0AvailableByteView())
            g_control_flags_03000940.display &= ~GetDisplayShadowHighBitMask(2);
        SetPrimaryUpdateFlag();
        if (request->first == request->last) {
            StartMapLayerResourceStream(request->resources, request->phase);
            QueueMapLayerDmaFixedSource32(&request->primary_transfer, 0,
                          request->primary_destination, 0x200);
            request->mode++;
        } else {
            request->first++;
            request->mode = MAP_LAYER_PREPARE_BUFFER;
        }
        break;
    case MAP_LAYER_APPLY_PAYLOAD:
        if (!stream_idle())
            break;
        apply_layer(request->layers, request->phase);
        MapLayerTransferOwner.flags &= ~0x800;
        if (IsPreviousChannel0AvailableByteView())
            QueueMapLayerDmaFixedSource32(&request->secondary_transfer, 0,
                          request->secondary_destination, 0x200);
        return 1;
    }
    return 0;
}
