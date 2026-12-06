/* Method-local interface declarations from the frozen build. */
#include "ffta/unsigned_types.h"
struct LiveSave {
 u8 unknown00[0x1f64]; u32 balance;
 u8 unknown1f68[0x219e - 0x1f68]; u16 field219e;
 u8 unknown21a0[0x3c24 - 0x21a0]; u32 field3c24; u16 field3c28; u8 field3c2a;
};
union ControllerState {
 struct {u16 current; u16 depth; u16 first;} navigation;
 struct {u8 unknown00[84]; u32 flags;} transaction;
 struct {u8 unknown00[0x884]; void *buffer;} display;
};
struct SceneStatus {u8 unknown00[5]; u8 active;};
extern struct LiveSave live_save;
extern union ControllerState *controller;
extern struct SceneStatus scene_status;
extern u8 graphics_context[], palette_context[];
extern void ReleaseOwnedBuffer(void *);
extern void WriteSaveByte(u16,u8);
extern void ResetSceneHardware(void);
extern void *Allocate(u32);
extern void InitializeSceneDisplay(void *,u8,u16,void *,void *,u16,u16,u8,u8,u16);
extern void SetSceneDisplayFlags(u16);
extern void SetSceneDisplayBounds(u8,u8,u8,u8);
typedef char LiveSaveStorage[(sizeof(struct LiveSave)==0x3c2c)?1:-1];












void ResetSelectionAndCreateDisplay(void)
{
    void *buffer;
    scene_status.active=1;
    live_save.field3c24=0;
    live_save.field219e=0;
    live_save.field3c28=0;
    live_save.field3c2a=0;
    if(controller->transaction.flags&64) {
        live_save.balance+=5000;
        controller->transaction.flags&=~64;
    }
    ReleaseOwnedBuffer((u8 *)controller+108);
    WriteSaveByte(13,0);
    ResetSceneHardware();
    buffer=Allocate(0xa04);
    controller->display.buffer=buffer;
    InitializeSceneDisplay(buffer,1,12,graphics_context,palette_context,2,2,24,4,928);
    SetSceneDisplayFlags(2);
    SetSceneDisplayBounds(2,2,26,6);
    controller->navigation.depth=1;
    controller->navigation.first=1;
    controller->navigation.current=52;
}
