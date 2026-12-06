#include "ffta/unsigned_types.h"
typedef signed char s8;
typedef signed short s16;
extern int ReadValidatedGridHeight(s8,s8);
extern u32 IsGridCellPopulated(u32,u32);
extern u32 ReadGridFlags(u32,u32);
extern u32 GetAbilityProperty(u16,u8);
extern u32 CheckWeaponTargetRange(const void *,s8,s8,s8,s8,u16,u8);
extern u32 ReadAbilityTargetShape(const void *,u16,u16,u8);
extern u32 ReadGridHeight(u8,u8);
