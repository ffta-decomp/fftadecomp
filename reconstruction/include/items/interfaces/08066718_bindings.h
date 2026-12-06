#include "ffta/unsigned_types.h"
typedef signed short s16;
union SelectionValueEntry {const u16 *item;const u8 *job;u32 id;};
struct SelectionValueParent {u8 unknown00[0x424];union SelectionValueEntry entries[1];};
struct SelectionValueMenu {struct SelectionValueParent *parent;u32 unknown04;u8 kind;};
extern const u16 choice_values[],first_mapping[],second_mapping[],alternate_values[];
extern u32 ReadItemProperty(u16,u32);
extern u32 ReadJobProperty(u8);
typedef char EntrySize[sizeof(union SelectionValueEntry)==4?1:-1];
