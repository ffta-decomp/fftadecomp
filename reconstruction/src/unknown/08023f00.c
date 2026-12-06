#include "ffta/unsigned_types.h"
extern u8 gTransitionGroup[],gTransitionWorkspace[],gTransitionNode[],gTransitionMode;
extern void ResetMenuTransition(void);
extern void PrepareMenuTransition(void);
extern void InitializeTransitionGroup(void *,void *,void *,u32);
extern void SetTransitionCallback(void *,u32,void *);
extern void TransitionPrimaryCallback(void);
extern void TransitionSecondaryCallback(void);
extern void FillTransitionTiles(const void *,void *,u32);
extern void StartTransitionDisplay(void);
extern void PollMenuTransition(void);
extern void AdvanceTransitionGroup(void *,u32);
extern u32 AdvanceMenuController(void);
extern u8 CompleteTransitionCleanup(void);
void AdvanceMenuTransition(void *task,u8 *state)
{
 switch(*state) {
 case 0:
  ResetMenuTransition();
  *state=1;
  break;
 case 1: {
  u16 background_zero;
  u16 text_zero;
  u32 clear_value;
  register u8 *mode_address __asm__("r1");
  PrepareMenuTransition();
  InitializeTransitionGroup(gTransitionGroup,gTransitionWorkspace,gTransitionNode,9);
  SetTransitionCallback(gTransitionGroup,0,TransitionPrimaryCallback);
  SetTransitionCallback(gTransitionGroup,1,TransitionSecondaryCallback);
  mode_address=&gTransitionMode;
  __asm__("" : "+r"(mode_address));
  clear_value=0;
  *mode_address=9;
  background_zero=clear_value;
  FillTransitionTiles(&background_zero,(void *)0x0600e000,0x01000800);
  text_zero=clear_value;
  FillTransitionTiles(&text_zero,(void *)0x06005000,0x01000800);
  StartTransitionDisplay();
  *state=2;
  break;
 }
 case 2:
  PollMenuTransition();
  AdvanceTransitionGroup(gTransitionGroup,9);
  *state=AdvanceMenuController();
  break;
 case 255:break;
 case 254:
  if(CompleteTransitionCleanup())*state=255;
  break;
 }
}
asm(".global CoreGlobal36_00023F00\n.thumb_set CoreGlobal36_00023F00, AdvanceMenuTransition\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n");
