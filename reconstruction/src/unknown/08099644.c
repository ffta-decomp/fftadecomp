#define ADDRESS_0809ABB1 0x0809abb1

#include "ffta/unsigned_types.h"
typedef signed char s8;
typedef signed int s32;
struct BattleContext { u8 unknown_00[16]; void *primary_actors; };
struct CoordinateSearch {
    u32 unaccessed_word;
    s8 x, y;
    u16 unaccessed_padding;
    void *found;
};
extern void WalkActorList(void *, void *, struct CoordinateSearch *);


void *FindBattleActorAtUnitCoordinates(struct BattleContext *context, s32 x, s32 y)
{
    struct CoordinateSearch search;
    search.found = 0;
    search.x = x;
    search.y = y;
    WalkActorList(context->primary_actors, (void *)ADDRESS_0809ABB1, &search);
    return search.found;
}
