#include "ffta/unsigned_types.h"
typedef signed int s32;
struct AbilityListEntry { u8 unknown_00[4]; u16 ability_id; u8 kind; u8 unknown_07; };
struct AbilityScanState { const struct AbilityListEntry *entries; u8 first; u8 last; u8 unknown_06; u8 name_width; u8 cost_width; u8 count; };
struct AbilityMenuLayout { u8 unknown_00[13]; u8 cost_marker; u8 unknown_0e[6]; };
struct AbilityMenuContext { u8 unknown_00[128]; struct AbilityMenuLayout layout; u32 *indices; u8 *enabled; };
struct ActiveAbilitySelection { u8 unknown_00[24]; const u8 *unit; };
struct AbilityDefinition { u16 name_id; u8 unknown_02[2]; u8 mp_cost; u8 unknown_05[23]; };
typedef char EntryStride[(sizeof(struct AbilityListEntry)==8)?1:-1];
typedef char DefinitionStride[(sizeof(struct AbilityDefinition)==28)?1:-1];
typedef char ContextIndicesOffset[((u32)&((struct AbilityMenuContext*)0)->indices==148)?1:-1];
typedef char ContextEnabledOffset[((u32)&((struct AbilityMenuContext*)0)->enabled==152)?1:-1];
extern struct ActiveAbilitySelection *gActiveAbilitySelection ;
extern const struct AbilityDefinition gAbilityDefinitions[] ;
extern const u8 *const gAbilityNames[] ;
extern u8 IsAbilityAvailable(const u8 *,u8);
extern u32 GetAbilityProperty(u16,u8);
extern u8 UnitStateEBHasBit3(const u8 *);
extern u32 ReadEncodedTextTileWidth(const u8 *);
