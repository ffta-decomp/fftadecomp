typedef unsigned char u8;typedef unsigned int u32;
extern u32 RefreshAvailability(void*) asm("RetailCall_080504bc");
extern void DrawSelected(void*,u32) asm("RetailCall_080505bc");
void RefreshChangedSelection(u8 *menu) asm("CoreRegion_00050E54");
void RefreshChangedSelection(u8 *menu) {if((u8)RefreshAvailability(menu))DrawSelected(menu,menu[121]);}
