typedef unsigned char u8;
typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;
typedef signed int s32;
extern u32 CheckBattleAmountSuppression(void *, void *);
extern u32 ReadUnitEquipmentItems(void *, u16 *);
extern s32 CalculateBattleActionAmount(void *, void *, u16, u16, u16, u8, u8);
extern u32 ReadUnitField(void *, u8);
extern s32 DivideSignedValues(s32, s32);
/* Declaration-only original direct-call bindings. */

