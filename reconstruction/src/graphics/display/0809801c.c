#include "graphics/actor_sprite_selection.h"
#include "ffta/types.h" /* Source reuse: shubshub/fftadecomp a36df49823c136dff16ff4dca748caa6d83a113d, src/0809801C.c; original notices retained, no additional license grant. */

typedef struct {
    u8 unknown_00[0xfd];
    u8 mode_fd;
} ActorSpriteUnitModeView;

typedef struct ActorSpriteSelectionView {
    ActorSpriteUnitModeView *unit;
    u32 unknown_04;
    s16 x;
    s16 height;
    s16 y;
    u8 unknown_0E[0x10];
    u8 palette_slot;
    u8 unknown_1F[0x11];
    u32 flags_30;
    u16 sprite_resource;
} ActorSpriteSelectionView;

typedef struct {
    s32 x : 16;
    s32 height : 16;
    s32 y : 16;
} ActorSpriteMapCoordinatesView;

extern u8 HasMapCellAtByteCoordinates(u8 column, u8 row) __asm__("func_0801CC7C");
extern u8 ReadMapCellHighByteNarrowCoordinatesView(u8 column, u8 row) __asm__("func_0801CD08");
extern u8 ReadMapCellHeightByte(u8 column, u8 row) __asm__("func_0801CC18");
extern u16 ReadUnitPrimarySpriteAndSlotView(void *object, u8 *output) __asm__("func_08022238");
extern u16 ReadUnitAlternativeSpriteAndSlotView(void *object, u8 *output) __asm__("func_08022268");

/* These conditions select the alternate sprite resource. The meaning of
 * unit byte +0xFD value 2 and map high-byte bit 1 remains unconfirmed. */
enum {
    ACTOR_ALTERNATE_SPRITE_MODE = 2,
    ACTOR_HEIGHT_CELL_SHIFT = 4,
    ACTOR_TILE_COORDINATE_SHIFT = 5,
    ACTOR_TILE_COORDINATE_MAX = 15,
    ALTERNATE_SPRITE_MAP_HIGH_BYTE_FLAG = 2,
    ACTOR_SPRITE_OVERRIDE_FLAG = 0x20,
    ACTOR_FORCE_PRIMARY_SPRITE_FLAG = 0x10000,
    ACTOR_PRIMARY_OVERRIDE_SPRITE = 0x2A,
    ACTOR_ALTERNATIVE_OVERRIDE_SPRITE = 0xE6
};

/* An inlined copy of func_0809995C (src/0809995C.c). */
static inline u8 ShouldUseTileHeightAlternativeSprite(ActorSpriteSelectionView *context)
{
    ActorSpriteMapCoordinatesView position;

    position.height = context->height >> ACTOR_HEIGHT_CELL_SHIFT;
    position.x = context->x >> ACTOR_TILE_COORDINATE_SHIFT;
    position.y = context->y >> ACTOR_TILE_COORDINATE_SHIFT;
    if (context->unit->mode_fd != ACTOR_ALTERNATE_SPRITE_MODE)
        return 0;
    if (position.x < 0 || position.y < 0 || position.x > ACTOR_TILE_COORDINATE_MAX || position.y > ACTOR_TILE_COORDINATE_MAX)
        return 0;
    if (!HasMapCellAtByteCoordinates((u16)position.x, (u16)position.y))
        return 0;
    if (!(ReadMapCellHighByteNarrowCoordinatesView((u16)position.x, (u16)position.y) & ALTERNATE_SPRITE_MAP_HIGH_BYTE_FLAG))
        return 0;
    if ((s8)ReadMapCellHeightByte((u16)position.x, (u16)position.y) <= position.height)
        return 0;
    return 1;
}

/* An inlined copy of func_0809A340 (src/0809A340.c). */
static inline void ReadPrimarySpriteAndPalette(ActorSpriteSelectionView *object)
{
    u8 output;

    object->sprite_resource = ReadUnitPrimarySpriteAndSlotView(object->unit, &output);
    if (object->flags_30 & ACTOR_SPRITE_OVERRIDE_FLAG)
        object->sprite_resource = ACTOR_PRIMARY_OVERRIDE_SPRITE;
    object->palette_slot = output;
}

/* An inlined copy of func_0809A36C (src/0809A36C.c). */
static inline void ReadAlternativeSpriteAndPalette(ActorSpriteSelectionView *object)
{
    u8 output;

    object->sprite_resource = ReadUnitAlternativeSpriteAndSlotView(object->unit, &output);
    if (object->flags_30 & ACTOR_SPRITE_OVERRIDE_FLAG)
        object->sprite_resource = ACTOR_ALTERNATIVE_OVERRIDE_SPRITE;
    object->palette_slot = output;
}

/* Complete [0x0809801C, 0x0809812E): 274 bytes, 127 instructions.
 * Target: f0b5474680b481b0051c286b802149020840002801d0286867e068890004001500041649194001432889000440150004000c134a904646460e400643b0464346a889000440150004000c2240141c04432868011cfd310f78011c022f0bd118040214002a07db20040014002803db0f2a01dc0f2806dd002028e00000ffff00000000ffff1806060e2006040e301c211c84f7e6fd0006002801d1002015e0301c211c84f723fe0740002f01d100200ce0301c211c84f7a2fd0006001642461114884201dc002000e00120296800280bd0081c69468af7baf8a886286b2021084000280dd0e6200ae0081c69468af796f8a886286b20210840002801d02a20a88668460078a87701b008bc9846f0bc01bc0047
 */

void RefreshActorSpriteAndPaletteSelection(ActorSpriteSelectionView *display)
{
    /* Two copies of the func_0809A340 call: the ROM loads display->unit on
     * each path (0x08098032; 0x080980E6 moved at 0x08098104) and the copies
     * share their tail from 0x08098106. */
    if (display->flags_30 & ACTOR_FORCE_PRIMARY_SPRITE_FLAG)
        ReadPrimarySpriteAndPalette(display);
    else if (ShouldUseTileHeightAlternativeSprite(display))
        ReadAlternativeSpriteAndPalette(display);
    else
        ReadPrimarySpriteAndPalette(display);
}
