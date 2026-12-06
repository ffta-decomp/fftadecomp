#define ADDRESS_03003900 0x03003900
#define ADDRESS_083A69E8 0x083A69E8
#define ADDRESS_0894C758 0x0894C758

#include "ffta/unsigned_types.h"
struct SceneContext {u16 state;};
struct PaletteSceneSequence {u8 unknown00[8];void *asset,*overlay;};
struct ScenePalette {u8 unknown00[318];u16 entry159;};
struct SceneRecord {u8 bytes[12];};
extern struct ScenePalette gScenePalette;
extern const struct SceneRecord gCompletionRecords[];

extern u32 ResumeScene(void) asm("RetailCall_080D35D8");
extern void *StartSceneAsset(const void*,void*) asm("RetailCall_080D4704");
extern void *StartSceneOverlay(const void*,u32,u32,u32,void*) asm("RetailCall_080DFD8C");
extern void *PollSceneAsset(void*) asm("RetailCall_080D4774");
extern u32 HasScenePalette(void) asm("RetailCall_080D39F0");
extern void *GetScenePalette(void) asm("RetailCall_080D3904");
extern u32 TransferScenePalette(const void*,void*,u32) asm("RetailCall_0814186C");
extern void *GetSceneTransferSource(void) asm("RetailCall_080D3AF8");
extern u32 TransferSceneData(const void*,u32,void*,u32) asm("RetailCall_08000B68");
extern u32 CommitSceneRecord(const struct SceneRecord*,u32,u32) asm("RetailCall_0801B73C");
typedef char WorkSize[(sizeof(struct PaletteSceneSequence)==16)?1:-1];
typedef char RecordSize[(sizeof(struct SceneRecord)==12)?1:-1];
u32 AdvancePaletteCompletionScene(void*,struct SceneContext*,struct PaletteSceneSequence*) asm("OriginalCallbackQuestion_0011B1C8");
u32 AdvancePaletteCompletionScene(void *owner,struct SceneContext *context,struct PaletteSceneSequence *work)
{
    switch(context->state) {
    case 0:
        break;
    case 1:
        ResumeScene();
        break;
    case 256:
        work->asset=StartSceneAsset((void*)ADDRESS_0894C758,owner);
        work->overlay=StartSceneOverlay((void*)ADDRESS_083A69E8,1,4,0,owner);
        context->state++;
        break;
    case 257: {
        void *pending;
        u8 ordinal;
        pending=PollSceneAsset(work->asset);
        work->asset=pending;
        if(pending) break;
        if((u8)HasScenePalette()) {
            u8 *destination=GetScenePalette();
            destination+=158;
            TransferScenePalette((void*)ADDRESS_03003900,destination,16);
        }
        TransferSceneData(GetSceneTransferSource(),0xFFFFFFFF,(void*)0x06004FE0,8);
        /* The original reuses the completed asset's actual zero value. */
        gScenePalette.entry159=(u16)(u32)pending;
        {
            u32 record_parameter=0x927F;
            for(ordinal=0;ordinal<2;ordinal++)
                CommitSceneRecord(gCompletionRecords+ordinal,1,record_parameter);
        }
        context->state=2;
        break;
    }
    }
    return 0;
}
