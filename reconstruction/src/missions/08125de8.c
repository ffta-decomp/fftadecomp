#include "abi/upstream/shubshub/pin-f6df61ff/control_flags.h"
enum ModeFiveDialogPhase {
    MODE5_DIALOG_INITIALIZE_DISPLAY = 0,
    MODE5_DIALOG_RELEASE_ON_TEARDOWN = 1,
    MODE5_DIALOG_CREATE = 256,
    MODE5_DIALOG_STEP = 257,
    MODE5_DIALOG_WAIT_RELEASE_DELAY = 258,
    MODE5_DIALOG_RESTORE_DISPLAY = 259,
    MODE5_DIALOG_COMPLETE = 3,
};

enum ModeFiveDialogConstant {
    MODE5_DIALOG_WINDOW_BYTES = 1940,
    MODE5_DIALOG_SAVED_DISPLAY_BYTES = 80,
    MODE5_DIALOG_REQUEST_STORAGE_BYTES = 84,
    MODE5_DIALOG_RELEASE_TICKS = 30,
    MODE5_DIALOG_CLEAR_HALFWORDS = 640,
    MODE5_DIALOG_RESTORE_FIELD_FLAG = 594
};

typedef struct {
    u8 unknown_00[6];
    u8 done;
} ModeFiveDialogOwnerView;

typedef struct {
    u16 phase;
    u16 unknown_02;
    ModeFiveDialogOwnerView *owner;
    u8 unknown_08[12];
    u16 dialog_record;
    u16 unknown_16;
    u32 unknown_18;
} ModeFiveDialogEvent;
typedef struct {
    ModeFiveDialogOwnerView *owner;
    u32 unknown_04;
    void *dialog_object;
    u8 timer;
    u8 unknown_0d;
    u8 dialog_record;
    u8 saved_field_bits;
    u8 fill_request_storage[MODE5_DIALOG_REQUEST_STORAGE_BYTES];
    u8 saved_display[MODE5_DIALOG_SAVED_DISPLAY_BYTES];
} ModeFiveDialogWork;
extern void *AllocateSceneTaskBytes(u32) __asm__("Allocate");
extern void ReleaseSceneTaskAllocation(void*) __asm__("Release");
extern void CopyBytes(void*,const void*,u32) ;
extern u8 GetGameFlag(u16) __asm__("ReadFlag");
extern void SetGameFlag(u16,u16) __asm__("WriteFlag");
extern void InitializeManagedDialogObject(void*,u32,u32,void*,void*,s32,s32,u32,u32,u32) __asm__("OpenDialog");
extern u32 StepManagedDialogWindow(void) __asm__("PollDialog");
extern void QueueDmaFixedSource16(void*,u32,void*,u32) __asm__("StartCopy");
typedef __typeof__(g_control_flags_03000940) ModeFiveDialogDisplay;
extern ModeFiveDialogDisplay DisplayShadow;
typedef struct {
    u8 unknown_0000[0x2174];
    u16 field_2174;
    u8 unknown_2176[0xe4a];
    u16 unknown_bits0_2 : 3;
    u16 field_2fc0_bits3_4 : 2;
} ModeFiveDialogGameFields;
extern ModeFiveDialogGameFields GameData ;
typedef struct {u8 pad0[20];void *buffer;}DialogContext;
extern DialogContext DialogState ;
#include "abi/symbolized/08125de8.h"
s32 StepSceneModeFiveDialog(void *,ModeFiveDialogEvent *,ModeFiveDialogWork *) __asm__("CoreRegion_00125DE8");
s32 StepSceneModeFiveDialog(void *unused,ModeFiveDialogEvent *event,ModeFiveDialogWork *work)
{
 s32 phase=event->phase;
 switch(phase){
 case MODE5_DIALOG_RELEASE_ON_TEARDOWN:
  if(work->dialog_object){ReleaseSceneTaskAllocation(work->dialog_object);work->dialog_object=0;}break;
 case MODE5_DIALOG_INITIALIZE_DISPLAY:{
  ModeFiveDialogDisplay *display;
  work->owner=event->owner;work->dialog_record=event->dialog_record;
  display=&DisplayShadow;
  CopyBytes(work->saved_display,display,MODE5_DIALOG_SAVED_DISPLAY_BYTES);
  display->display |= 0x0c00u;
  display->bldcnt_lo=display->bldcnt_lo&0xf3;
  if((u8)GetGameFlag(MODE5_DIALOG_RESTORE_FIELD_FLAG)){
   work->saved_field_bits=GameData.field_2fc0_bits3_4;
   GameData.field_2fc0_bits3_4=0;
  }
  break;
 }
 case MODE5_DIALOG_CREATE:
  work->dialog_object=AllocateSceneTaskBytes(MODE5_DIALOG_WINDOW_BYTES);
  InitializeManagedDialogObject(work->dialog_object,5,work->dialog_record,&DialogState,&SecondaryDialogState,-1,-1,0,6,576);
  event->phase=MODE5_DIALOG_STEP;break;
 case MODE5_DIALOG_STEP:
  if((u16)StepManagedDialogWindow()){
   register u32 flag_setup =MODE5_DIALOG_RESTORE_FIELD_FLAG;
   register u32 flag_id ;
   ;
   flag_id=flag_setup;
   ;
   if((u8)GetGameFlag(flag_id)){
    ModeFiveDialogGameFields *game=&GameData;
    game->field_2fc0_bits3_4 = work->saved_field_bits;
    SetGameFlag(flag_id,0);
    {
     register u32 pending_offset =0x2174;
     ;
     *(u16*)((u8*)game+pending_offset)=0;
    }
   }
   QueueDmaFixedSource16(work->fill_request_storage,0,DialogState.buffer,MODE5_DIALOG_CLEAR_HALFWORDS);
   work->timer=MODE5_DIALOG_RELEASE_TICKS;event->phase=MODE5_DIALOG_WAIT_RELEASE_DELAY;
  }
  break;
 case MODE5_DIALOG_WAIT_RELEASE_DELAY:
  if(work->timer){work->timer--;if(work->timer)break;}
  ReleaseSceneTaskAllocation(work->dialog_object);work->dialog_object=0;event->phase=MODE5_DIALOG_RESTORE_DISPLAY;break;
 case MODE5_DIALOG_RESTORE_DISPLAY:{
  ModeFiveDialogDisplay *display=&DisplayShadow;
  display->display=*(u16*)work->saved_display;
  display->bldcnt_lo=work->saved_display[74];
  work->owner->done=1;event->phase=MODE5_DIALOG_COMPLETE;break;
 }
 }
 return 0;
}
