#include "ffta/types.h"

typedef struct {
    u16 attributes[4];
} SpriteOamEntry;

extern u8 SpriteOamActiveBank;
extern volatile SpriteOamEntry SpriteOamBanks[][128];
extern s32 SpriteOamUsedCounts[];

extern s32 EmitSpriteEntries(u32 packet, s32 x, s32 y, u8 mode,
                             u8 mosaic, u8 color_mode, u8 flip_x, u8 flip_y,
                             const u16 *tile_map, u8 priority_offset,
                             u32 palette_offset, s32 tile_limit,
                             volatile SpriteOamEntry *output, s32 capacity,
                             s32 used);

void EmitSpritesToActiveBank(u32 packet, s32 x, s32 y, u8 mode,
                              u8 mosaic, u8 color_mode, u8 flip_x, u8 flip_y,
                              const u16 *tile_map, u8 priority_offset,
                              u32 palette_offset, s32 tile_limit)
    asm("Embedded42_00A397D8");

void EmitSpritesToActiveBank(u32 packet, s32 x, s32 y, u8 mode,
                              u8 mosaic, u8 color_mode, u8 flip_x, u8 flip_y,
                              const u16 *tile_map, u8 priority_offset,
                              u32 palette_offset, s32 tile_limit)
{
    u32 bank = SpriteOamActiveBank;
    volatile SpriteOamEntry *output = SpriteOamBanks[bank];
    s32 used = SpriteOamUsedCounts[bank];
    register s32 returned_count asm ("r0");

    returned_count = EmitSpriteEntries(packet, x, y, mode, mosaic, color_mode,
                             flip_x, flip_y, tile_map, priority_offset,
                             palette_offset, tile_limit, output, 128, used);
    asm ("" : "+r" (returned_count));
    SpriteOamUsedCounts[SpriteOamActiveBank] = returned_count;
}
