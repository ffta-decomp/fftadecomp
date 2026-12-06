typedef unsigned int u32;
extern void FillNativeDisplayTilePattern(u32,u32,u32) asm("RetailCall_08138014");
void InitializeSaveRestoreTilePattern(void) asm("Remaining38_001380A8");
void InitializeSaveRestoreTilePattern(void)
{
    FillNativeDisplayTilePattern(0,0,2);
}
