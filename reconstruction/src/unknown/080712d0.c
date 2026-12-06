#ifndef ROSTER_PAGE_H
#define ROSTER_PAGE_H
typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;
extern u8 gUnitMemory[];
extern u8 *gRosterView;
extern u8 gRosterScratch[];
extern const u8 gRosterTileArchive[];
extern void ReadRosterTileChunk(const void *,void *,u32,u32);
extern void CopyRosterHalfwords(const void *,void *,u32);
#endif

void RefreshRosterPages(void) __asm__("CoreRegion_000712D0");
void RefreshRosterPages(void)
{
    u8 *scratch=gRosterScratch;
    void *destination=(void *)0x06017b00U;
    const u8 *archive=gRosterTileArchive;
    s32 halfwords,count,index,pages;
    u8 *page_view;
    ReadRosterTileChunk(archive,scratch,52,1);
    halfwords=320;
    CopyRosterHalfwords(scratch,destination,halfwords);
    destination=(void *)0x06017d80U;
    ReadRosterTileChunk(archive,scratch,53,1);
    CopyRosterHalfwords(scratch,destination,halfwords);
    count=0;
    for(index=0;index<24;index++) {
        if(gUnitMemory[132+264*index]!=0) count++;
    }
    gRosterView[0x95c]=count;
    page_view=gRosterView;
    pages=count/4;
    if(count&3) pages++;
    page_view[0x98a]=pages;
}
