#include "ffta/unsigned_types.h"
typedef signed short s16;
struct SelectedRecord {u16 id:10;u16 unknown10:6;} __attribute__((packed));
union SelectionEntry {const struct SelectedRecord *record;const u16 *item;const u8 *category;u16 id;const char *const *text;};
struct SelectionParent {u8 unknown00[0x424];union SelectionEntry entries[1];};
struct SelectionMenu {struct SelectionParent *parent;u32 unknown04;u8 kind;};
extern const char *const battle_names[];
extern const char *const quest_names[];
extern const char *const content_names[];
extern const u16 choices_one[];
extern const u16 choices_two[];
extern u32 GetItemProperty(u16,u8);
extern const char *GetCategoryName(u16);
typedef char EntryLayout[sizeof(union SelectionEntry)==4?1:-1];
typedef char ParentLayout[sizeof(struct SelectionParent)==0x428?1:-1];
typedef char RecordLayout[sizeof(struct SelectedRecord)==2?1:-1];
