#define ADDRESS_03003920 0x03003920
#define ADDRESS_0896BDEC 0x0896bdec
#define ADDRESS_08998140 0x08998140
#define ADDRESS_08999134 0x08999134

#include "ffta/unsigned_types.h"
struct DisplayShadow { u8 unknown00[14]; volatile u16 half14,half16; };
struct SceneState { u32 unknown00[5]; u32 word20; };
extern struct DisplayShadow SceneDisplayShadow;
extern struct SceneState CurrentSceneState;
extern void *CurrentSceneResourceContext;
extern u32 SceneResourceFormat;
extern void InitializeResourceBlock(void *,const void *,u32,u32);
extern u32 QuerySceneResource(void *,const void *);
extern void TransferSceneResource(void *,void *,u32);
extern void InitializeSceneResourceObject(const void *,u32,u32,u32,u32);
void InitializeAuthoredSceneResources(void)
{
    struct DisplayShadow *shadow=&SceneDisplayShadow;
    u32 zero;
    void *context;
    u32 cache_address;
    u32 resource_word;
    const u32 *format_address;
    shadow->half14=0xff78;
    zero=0;
    shadow->half16=0xfff0;
    context=CurrentSceneResourceContext;
    format_address=&SceneResourceFormat;
    asm("" : "+r"(format_address));
    cache_address=ADDRESS_03003920;
    asm("" : "+r"(cache_address));
    InitializeResourceBlock((void *)cache_address,(const void *)ADDRESS_08998140,96,*format_address);
    *(u16 *)(cache_address-192)=zero;
    resource_word=QuerySceneResource(context,(const void *)ADDRESS_0896BDEC);
    TransferSceneResource(context,(void *)0x06002400,(resource_word<<9)>>11);
    InitializeSceneResourceObject((const void *)ADDRESS_08999134,CurrentSceneState.word20,210,15,zero);
}
