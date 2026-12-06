#include "graphics/sprite_program_instance.h"
/* Upstream reuse/adaptation: https://github.com/shubshub/fftadecomp
 * aac1e1343862fc1cfc96148120ca2c6e1336334b, src/08021618.c
 * Git blob a67a84d4090277e68c014c0b1b992e15c4b4ba72.
 * Original control flow and ordered operations retained; local interface views
 * and resource/group names reflect the selected producers and consumers.
 */
#include "ffta/types.h" /* Source reuse: shubshub/fftadecomp aac1e1343862fc1cfc96148120ca2c6e1336334b, src/08021618.c; original notices retained, no additional license grant. */

// 0x08021618..0x080216F8: 224 bytes, 102 instructions, including the
// literal word for SpriteProgramBufferInitializers.

typedef struct {
    u8 unknown_00[4];
} SpriteProgramEntryView;

typedef struct {
    u16 length;
    u16 unknown_02;
    SpriteProgramEntryView entries[0];
} SpriteProgramResourceView;

typedef struct SpriteProgramNodeView {
    u32 flags;
    u16 unknown_04;
    u16 bank;
    u16 selector;
    u16 position;
    s16 step;
    u16 limit;
    u8 active;
    u8 unknown_11;
    u16 first_tile;
    u16 unknown_14;
    u16 tile_span;
    u8 unknown_18[8];
    s32 counter;
    u8 unknown_24[8];
    u32 unknown_2C;
    u8 unknown_30[4];
    const SpriteProgramEntryView *start;
    const SpriteProgramEntryView *cursor;
    u8 unknown_3C[0x0C];
} SpriteProgramNodeView;

typedef struct {
    void *allocator;
    u8 unknown_04[4];
    void *list;
} SpriteProgramManagerView;

typedef struct SpriteProgramGroupView {
    u8 unknown_00[4];
    void *list;
    SpriteProgramManagerView *manager;
} SpriteProgramGroupView;

typedef void (*SpriteProgramBufferInitializerView)(void *destination, u32 size);

extern SpriteProgramBufferInitializerView const SpriteProgramBufferInitializers[] __asm__("g_callbacks_0836D4B8");
extern const u8 *LookupSpriteProgramTableByteView(u32 bank, u32 selector) __asm__("func_08021004");
extern void SetSpriteProgramTileRangeWideSpanView(SpriteProgramNodeView *state, u16 first_tile, s32 tile_span) __asm__("func_08021C84");
extern s32 SelectSpriteProgramTileRange(void *state, u32 alternate, s32 tile_span) __asm__("func_08021C90");
extern void *AllocateSpriteProgramStorage(void *pool_storage, u32 byte_count) __asm__("func_08007138");
struct ListNode;
extern struct ListNode *AppendSpriteProgramListNode(void *list, void *value) __asm__("func_080C7A74");

/* The node is also consumed by the sprite-tree drawer. Keep the manager
 * and group memberships separate, in that order. The callback targets RAM;
 * its initialized byte value is not established by this caller. */
enum {
    SPRITE_PROGRAM_INITIAL_FLAGS = 0x45,
    SPRITE_PROGRAM_ALTERNATE_FLAGS = 0x65,
    SPRITE_PROGRAM_SELECTOR_VARIANT_MASK = 3
};

static inline SpriteProgramNodeView *AllocateAndRegisterSpriteProgramNode(SpriteProgramGroupView *group)
{
    SpriteProgramManagerView *manager = group->manager;
    SpriteProgramNodeView *state = AllocateSpriteProgramStorage(manager->allocator, sizeof(*state));

    SpriteProgramBufferInitializers[0](state, sizeof(*state));
    AppendSpriteProgramListNode(manager->list, state);
    AppendSpriteProgramListNode(group->list, state);
    return state;
}


SpriteProgramNodeView *StartSpriteProgramInstance(SpriteProgramGroupView *group,
                                     SpriteProgramNodeView *state,
                                     u32 alternate, s32 tile_span,
                                     u32 bank, u32 selector, u32 index)
{
    const SpriteProgramResourceView *const *resources =
        (const SpriteProgramResourceView *const *)LookupSpriteProgramTableByteView(bank, selector);
    const SpriteProgramResourceView *resource;
    const SpriteProgramEntryView *entries;
    s32 first_tile;
    s32 variant;

    if (resources[index] == 0)
        return (SpriteProgramNodeView *)-1;

    if (state != 0) {
        tile_span = state->tile_span;
        SetSpriteProgramTileRangeWideSpanView(state, state->first_tile, tile_span);
    } else {
        first_tile = SelectSpriteProgramTileRange(group->manager, alternate, tile_span);
        if (first_tile < 0)
            return 0;
        state = AllocateAndRegisterSpriteProgramNode(group);
        SetSpriteProgramTileRangeWideSpanView(state, first_tile, tile_span);
    }

    resource = resources[index];
    state->flags = SPRITE_PROGRAM_INITIAL_FLAGS;
    state->position = 0;
    state->step = 0;
    state->limit = resource->length;
    entries = resource->entries;
    state->start = entries;
    state->cursor = entries;
    state->counter = -1;
    state->active = 0;
    state->unknown_2C = 0;
    state->bank = bank;
    state->selector = selector;

    variant = selector & SPRITE_PROGRAM_SELECTOR_VARIANT_MASK;
    switch (variant) {
    case 2:
    case 3:
        state->flags = SPRITE_PROGRAM_ALTERNATE_FLAGS;
        break;
    }
    return state;
}
