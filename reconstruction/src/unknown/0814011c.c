#include "ffta/unsigned_types.h"
struct Keys {u16 h0,h2;};
struct DmaChannel {volatile const void * volatile source;volatile void * volatile destination;volatile u32 control;};
extern void *scene_screen_token;
extern u8 scene_mode;
extern struct Keys scene_keys;
extern u16 display_control;
extern struct DmaChannel dma_channel3;
extern void PrepareSceneScreen(void);
extern void *CreateSceneScreen(void);
extern u32 PollSceneScreen(void *,u32,u32);
extern void FinalizeSceneScreen(void *);
void AdvancePairedSceneScreen(void *,u8 *) asm("Registered39_0014011C");
void AdvancePairedSceneScreen(void *unused,u8 *state)
{
    u16 zero;
    register u16 *zero_target asm("r1");
    switch (*state) {
    case 0:
        PrepareSceneScreen();
        scene_screen_token=CreateSceneScreen();
        *state=1;
        break;
    case 1:
        if (!(u8)PollSceneScreen(scene_screen_token,scene_keys.h2,scene_keys.h0))
            *state=2;
        break;
    case 2:
        FinalizeSceneScreen(scene_screen_token);
        scene_mode=255;
        *state=3;
        zero_target=&zero;
        /* Actual write target precedes zero; DMA source is separately formed. */
        asm("" : "+r"(zero_target));
        *zero_target=0;
        dma_channel3.source=&zero;
        dma_channel3.destination=(void *)0x06000000;
        dma_channel3.control=0x8100C000;
        (void)dma_channel3.control;
        display_control=64;
        break;
    }
}
asm("\n\n\n\n.global dma_channel3\n.set dma_channel3,0x040000d4\n\n\n\n");
