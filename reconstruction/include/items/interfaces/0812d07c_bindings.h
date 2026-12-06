typedef unsigned char u8;typedef unsigned short u16;typedef unsigned int u32;
struct UnitState;struct Item {u8 prefix[26],rules[3],tail[3];};extern const struct Item gItems[];
extern u8 CheckActionRule(const struct UnitState*,u16,u16);
