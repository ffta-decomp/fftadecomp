#include "ffta/unsigned_types.h"
extern u8 NameEditorScratch[] ;
extern u8 NameEditorSurface[] ;
extern u16 NameEditorPaletteBank[] ;
extern const u8 NameEditorPrimaryTiles[] ;
extern const u8 NameEditorSecondaryTiles[] ;
extern const u16 NameEditorPageMap[] ;
extern void DecodeNameEditorResource(void *,const void *) asm("RetailCall_0800543c");
extern void CopyNameEditorMap(void *,u32,u32,const void *,u32,u32) asm("RetailCall_0802b4a8");
extern const void *GetNameEditorPrimaryPalette(u32) asm("RetailCall_080cbabc");
extern const void *GetNameEditorSecondaryPalette(u32) asm("RetailCall_080cba84");
extern void BiosCopyNameEditorData(const void *,void *,u32) asm("RetailCall_0814186c");

void InitializeNativeNameEditorResources(void) asm("CoreRegion_0012B258");
void InitializeNativeNameEditorResources(void)
{
    u8 saved_surface_byte;
    const void *palette;
    u16 *palette_destination;
    DecodeNameEditorResource(NameEditorScratch,NameEditorPrimaryTiles);
    BiosCopyNameEditorData(NameEditorScratch,(void *)0x06015800,1408);
    DecodeNameEditorResource(NameEditorScratch,NameEditorSecondaryTiles);
    BiosCopyNameEditorData(NameEditorScratch,(void *)0x06009c00,832);
    saved_surface_byte=NameEditorSurface[12];
    NameEditorSurface[12]=32;
    CopyNameEditorMap(NameEditorSurface,1,1,NameEditorPageMap,22,17);
    NameEditorSurface[12]=saved_surface_byte;
    palette=GetNameEditorPrimaryPalette(24);
    palette_destination=NameEditorPaletteBank;
    BiosCopyNameEditorData(palette,palette_destination,16);
    palette=GetNameEditorSecondaryPalette(11);
    palette_destination+=64;
    BiosCopyNameEditorData(palette,palette_destination,16);
}
