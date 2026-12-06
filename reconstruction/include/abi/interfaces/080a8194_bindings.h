#include "ffta/unsigned_types.h"
typedef signed char s8;
typedef signed int s32;
typedef struct {u8 bytes[0x3498];} BattleRecord;
typedef void (*ClearFunction)(void*,u32);
extern ClearFunction ClearBytesCell __asm__("ClearBytesCell");
BattleRecord *AllocateRecord(u32) __asm__("AllocateRecord");
void FreeRecord(BattleRecord*) __asm__("FreeRecord");
void ProcessRecords(BattleRecord*,void*,s32,s32,u32,u32,u32,u32) __asm__("ProcessRecords");

/* Non-emitting binding for the original Thumb indirect-call veneer. */
