#include "ffta/unsigned_types.h"
typedef signed short s16;
struct MenuControl { u16 state; u8 unknown[18]; u16 mode; };
extern void *gMenuOwner;
extern void InitializeModeEight(void *);
extern u8 WaitForMenuOpening(void *);
extern u8 MenuReadyForInput(void *);
extern u8 ProcessModeEightInput(void *);
extern u8 ReleaseFinishedMenuResources(void *);
extern void ResetMenuResourceRequest(void *);
extern void BeginMenuClosing(void *);
extern void UpdateMenuMarkerWidgets(void *);
u32 AdvanceModeEightMenu(void *task, struct MenuControl *control, u8 *menu)
{
 switch(control->state) {
 case 0: menu[8]=control->mode; *(void **)menu=gMenuOwner; break;
 case 1: break;
 case 0x100: InitializeModeEight(menu); control->state=0x101; break;
 case 0x101:
  if(WaitForMenuOpening(menu)) {
   if(MenuReadyForInput(menu)) control->state=0x105;
   else control->state=0x103;
  } break;
 case 0x103:
  if(ProcessModeEightInput(menu)) {
   if(*(s16 *)(menu+6)==-3) { *(u16 *)(menu+6)=0; control->state=0x106; }
   else control->state=0x105;
  } break;
 case 0x106: ResetMenuResourceRequest(menu); control->state=0x103; break;
 case 0x105:
  if(*(u16 *)(menu+4)&128) { *(u16 *)(menu+4)&=0xff7f; control->state=3; }
  else if(*(u16 *)(menu+4)&64) { *(u16 *)(menu+4)&=0xffbf; BeginMenuClosing(menu); control->state=0x102; }
  else if(*(u16 *)(menu+4)&32) { *(u16 *)(menu+4)&=0xffdf; control->state=0x103; }
  break;
 case 0x102:
  if(ReleaseFinishedMenuResources(menu)) {
   register u32 completed_selection asm("r0")=0xfffe;
   asm("" : "+r" (completed_selection));
   *(u16 *)(menu+6)=completed_selection; control->state=0x105;
  } break;
 }
 UpdateMenuMarkerWidgets(menu);
 return 0;
}
