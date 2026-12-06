typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
struct NativeShopItemWidget {
    u8 unknown00[12]; u8 stride; u8 unknown13[3];
    u8 *pixels; u16 *tilemap;
};
struct NativeShopItemRecord { u16 text_index; u8 unknown02[30]; };
extern const struct NativeShopItemRecord gNativeShopItemRecords[];
extern const u8 *const gNativeShopItemText[];
extern void ClearNativeShopItemText(void *,u16);
extern void LoadNativeShopItemIcon(u8 *,u16);
extern void CopyNativeShopItemIcon(const void *,void *,u32);
extern u32 DrawNativeShopItemText(void *,void *,const u8 *,u32,u32);
extern u32 ReadNativeShopItemPalette(u16);

void RebuildNativeShopItemStrip(void *,struct NativeShopItemWidget *,
    struct NativeShopItemWidget *,u16,u16,u8,u8) __asm__("SceneTaskDependency_0002B164");
void RebuildNativeShopItemStrip(void *text_context,struct NativeShopItemWidget *destination,
    struct NativeShopItemWidget *source,u16 tile_base,u16 item_id,u8 x,u8 y)
{
    u8 icon_graphic[128];
    register u32 position __asm__("r10") = (u16)(source->stride * y + x);
    u16 i;
    u16 *old_tilemap;
    u16 *last_tilemap;
    register u16 *bottom_tilemap __asm__("r2");
    u8 *pixels;
    /* Native normalized cell position is the actual R10 carrier across all calls. */
    __asm__("" : "+r" (position));
    i = 0;
    old_tilemap = source->tilemap;
    do {
        u32 index = position + i;
        register u32 top_address __asm__("r2") = index << 1;
        u16 *top;
        __asm__("" : "+l"(top_address));
        top_address += (u32)old_tilemap;
        __asm__("" : "+l"(top_address));
        top = (u16 *)top_address;
        old_tilemap[index + source->stride] = 0xC001;
        *top = 0xC001;
        i++;
    } while (i < 13);
    LoadNativeShopItemIcon(icon_graphic,item_id);
    {
        register u32 tile_working __asm__("r3") = tile_base;
        register u32 pixel_offset __asm__("r0");
        __asm__("" : "+l"(tile_working));
        pixel_offset = tile_working << 5;
        __asm__("" : "+l"(pixel_offset));
        pixels = destination->pixels + pixel_offset;
    }
    ClearNativeShopItemText(pixels,26);
    CopyNativeShopItemIcon(icon_graphic,pixels,64);
    pixels += 128;
    DrawNativeShopItemText(text_context,pixels,
                          gNativeShopItemText[gNativeShopItemRecords[item_id].text_index],0,1);
    for (i = 0; i < 2; i++) {
        register u32 palette __asm__("r0");
        u32 top_index;
        u32 bottom_index;
        register u32 palette_bias __asm__("r3");
        u16 *tiles;
        register u32 tile_value __asm__("r1");
        palette = ReadNativeShopItemPalette(item_id);
        /* Each actual call result remains in R0 until this store consumes it. */
        __asm__("" : "+r" (palette));
        top_index = position + i;
        tiles = destination->tilemap;
        {
        register u32 top_address __asm__("r2") = top_index << 1;
        __asm__("" : "+l" (top_address));
        top_address += (u32)tiles;
        tile_value = tile_base + i;
        /* Original top destination/value intervals end at this actual STRH. */
        __asm__("" : "+l" (top_address), "+l" (tile_value));
        palette = (u32)(u8)palette << 12;
        __asm__("" : "+r" (palette));
        palette_bias = 0xD000;
        __asm__("" : "+r" (palette_bias));
        tile_value |= palette + palette_bias;
        /* This fullword tile carrier is consumed by the original halfword store. */
        __asm__("" : "+l" (tile_value));
        *(u16 *)top_address = tile_value;
        }
        palette = ReadNativeShopItemPalette(item_id);
        /* Each actual call result remains in R0 until this store consumes it. */
        __asm__("" : "+r" (palette));
        bottom_index = top_index + destination->stride;
        bottom_tilemap = destination->tilemap;
        __asm__("" : "+l"(bottom_tilemap));
        {
        register u32 bottom_address __asm__("r4") = bottom_index << 1;
        __asm__("" : "+l" (bottom_address));
        bottom_address += (u32)bottom_tilemap;
        /* Native forms i+2 first, then consumes that word with the tile base. */
        tile_value = i + 2;
        __asm__("" : "+l" (tile_value));
        tile_value += tile_base;
        /* The top index dies before the distinct bottom address is formed. */
        __asm__("" : "+l" (bottom_address), "+l" (tile_value));
        palette = (u32)(u8)palette << 12;
        __asm__("" : "+r" (palette));
        palette_bias = 0xD000;
        __asm__("" : "+r" (palette_bias));
        tile_value |= palette + palette_bias;
        /* This fullword tile carrier is consumed by the original halfword store. */
        __asm__("" : "+l" (tile_value));
        *(u16 *)bottom_address = tile_value;
        }
        __asm__("" : : "l"(bottom_tilemap));
    }
    {
        u32 fill_attribute;
        register u16 *post_map __asm__("r4");
        i = 2;
        __asm__("" : : "l"(i));
        post_map = bottom_tilemap;
        __asm__("" : "+l"(post_map));
        {
            register u32 attribute_word __asm__("r0") = 0xFFFFB000u;
            /* Actual constant producer ends before the loop-held attribute begins. */
            __asm__("" : "+r" (attribute_word));
            fill_attribute = attribute_word;
        }
        /* Native defines this fullword attribute before the final row pair loop. */
        __asm__("" : "+r" (fill_attribute));
        for (; i < 13; i++) {
            register u32 position_working __asm__("r1") = position;
            register u32 top_index __asm__("r2");
            register u32 top_address __asm__("r3");
            u32 first_tile;
            /* This real position snapshot dies at the index sum; R1 is then reused. */
            __asm__("" : "+l" (position_working));
            top_index = position_working + i;
            /* Original sum is a distinct real R2 value, later consumed by both rows. */
            __asm__("" : "+l" (top_index));
            top_address = top_index << 1;
            /* Original forms this destination before the independently reused tile. */
            __asm__("" : "+l" (top_address));
            top_address += (u32)post_map;
            __asm__("" : "+l" (top_address));
            first_tile = 2 * i + tile_base;
            *(u16 *)top_address = first_tile | fill_attribute;
            top_index += destination->stride;
            post_map[top_index] = (first_tile + 1) | fill_attribute;
        }
    }
}
