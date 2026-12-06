#define ADDRESS_0809AB5D 0x0809ab5d

typedef unsigned char u8;
typedef unsigned int u32;

struct BattleActor { void *unit; u8 unknown_04[32]; u32 index_key; };
struct BattleContext { u8 unknown_00[24]; void *alternate_actors; };
struct ActorSearch { void *unit; u32 unaccessed_word; struct BattleActor *found; };

extern void WalkActorList(void *list, void *callback, struct ActorSearch *search);
extern struct BattleActor *CreateBattleActor(struct BattleContext *context, void *unit);
extern void AppendActorToList(void *list, struct BattleActor *actor);
extern void IndexActorInList(void *list, struct BattleActor *actor, u32 key);


struct BattleActor *FindOrCreateAlternateBattleActor(struct BattleContext *context,
                                                  void *unit)
{
    struct ActorSearch search;
    struct BattleActor *actor;
    search.unit = unit;
    search.found = 0;
    /* The retail callback reads only unit and found; word4 is unaccessed. */
    WalkActorList(context->alternate_actors, (void *)ADDRESS_0809AB5D, &search);
    actor = search.found;
    if (actor == 0) {
        actor = CreateBattleActor(context, unit);
        AppendActorToList(context->alternate_actors, actor);
        IndexActorInList(context->alternate_actors, actor, actor->index_key);
    }
    return actor;
}
