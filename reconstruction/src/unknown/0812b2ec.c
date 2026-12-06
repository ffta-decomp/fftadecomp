typedef unsigned char u8;
typedef unsigned int u32;
typedef void (*CopyRoutine)(void *,const void *,u32);
extern u8 NamePageWorkspace[];
extern u8 NamePageShadow[];
extern CopyRoutine NamePageCopyRoutine;
extern u32 DecodeRecordAsset(void *,const void *);
extern void CopyHalfwords(const void *,void *,u32);
extern u32 LoadRecordSlot(const void *,u32);
extern void CopyRecordTable(void *,u32);
void UploadOriginalNamePage(const void *) asm("CoreRegion_0012B2EC");
void UploadOriginalNamePage(const void *record)
{
    u32 count=DecodeRecordAsset(NamePageWorkspace,record);
    CopyHalfwords(NamePageWorkspace,(void *)0x06014800,(count<<10)>>11);
    CopyRecordTable(NamePageWorkspace,(u8)LoadRecordSlot(record,1));
    NamePageCopyRoutine(NamePageShadow,NamePageWorkspace,96);
}
