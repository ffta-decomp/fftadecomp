typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;
typedef signed int s32;
extern void CopyDefinitionRecordCoordinates(const u16*,u16*,u16*,u16*);
extern void RequestCoordinateCommand(u32,s32,s32,s32,u32);

void RequestRecordCoordinateCommand21(const u16 *record) __asm__("RemainingBand43_000DD304");
void RequestRecordCoordinateCommand21(const u16 *record)
{
    u16 z;
    u16 y;
    u16 x;
    CopyDefinitionRecordCoordinates(record,&x,&y,&z);
    RequestCoordinateCommand(0,(s16)x,(s16)(y+56),(s16)z,21);
}
