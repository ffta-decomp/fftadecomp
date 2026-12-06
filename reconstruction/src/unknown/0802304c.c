#include "ffta/unsigned_types.h"
struct TransitionEvent {u8 unknown0[8];u8 active;};
struct TransitionGroup {u8 unknown0[12];struct TransitionEvent *event;};
struct TransitionTimer {u8 unknown0[2];u8 mode;u8 unknown3[285];u16 active,duration;};
extern struct TransitionGroup gTransitionGroup;
extern struct TransitionTimer gTransitionTimer;
extern u8 ReadMenuMode(u16);
extern void UpdateMenuTransition(void);
extern void TriggerMenuTransition(void);
void PollMenuTransitionTimer(void)
{
 u32 mode=ReadMenuMode(13);
 if(mode==1) {
  UpdateMenuTransition();
  if(gTransitionGroup.event->active) {
   if(gTransitionTimer.active || (gTransitionTimer.duration>60 && gTransitionTimer.mode!=3)) {
    TriggerMenuTransition();
    gTransitionTimer.active=mode;
    gTransitionTimer.duration=300;
   }
  }
 }
}
asm(".global CoreGlobal36_0002304C\n.thumb_set CoreGlobal36_0002304C, PollMenuTransitionTimer\n\n\n\n\n");
