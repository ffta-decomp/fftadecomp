typedef unsigned char u8;typedef unsigned short u16;
struct NestedScript {u16 unknown,pc;};
struct Unit {u8 before_counter[257];u8 counter;};
struct Actor {struct Unit *unit;};
extern void *NActorContext(void);extern int NCollectActors(void*,struct Actor**);extern int NUnitHasStatusBit12(const struct Unit*);
