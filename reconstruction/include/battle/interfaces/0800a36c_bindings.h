typedef unsigned char u8;typedef unsigned short u16;
struct NestedScript {u16 unknown,pc;};
/* Current/maximum name only their comparative use; the precise unit stat is unproved. */
struct Unit {u8 prefix[4],present,before_value[19];u16 current_value,maximum_value;};
extern struct Unit *NResolveUnit(u8);extern int NUnitHasStatusBit8(const struct Unit*),NUnitHasStatusBit5(const struct Unit*);
