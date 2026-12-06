typedef unsigned char u8;
typedef unsigned int u32;
extern u8 *gMenuContext asm("MenuContext");
extern const u8 gFirstA[] asm("FirstA");
extern const u8 gFirstB[] asm("FirstB");
extern const u8 gSecondA[] asm("SecondA");
extern const u8 gSecondB[] asm("SecondB");
extern void ConfigureResourcePair(void *,const void *,const void *,u32,u32) asm("RetailCall_0802b3a8");
void ConfigureSelectorResources(u8 selector,u8 mode) asm("SceneTaskDependency_0005C4BC");
void ConfigureSelectorResources(u8 selector,u8 mode) {
 if(selector<=78)ConfigureResourcePair(gMenuContext+0x33e8,gFirstA,gFirstB,0,mode);
 else ConfigureResourcePair(gMenuContext+0x33e8,gSecondA,gSecondB,0,mode);
}
