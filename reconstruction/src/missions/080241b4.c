#include "missions/interfaces/080241b4_bindings.h"
/* These helpers suspend/resume task slots and own a 0xC600-byte buffer.
 * The original header names are retained as assembler bindings only. */
extern void SuspendSceneTasksAndAllocateBuffer(u8 reset) __asm__("SetSceneLayer");
extern void ResumeSceneTasksAndReleaseBuffer(u8 reset) __asm__("SetSceneOverlay");

/* Keep the existing site-specific ABI views and adjacency of context getter,
 * ResetNode and no-argument readiness/preparation calls. Their provider views
 * differ; naming these states does not normalize those calling conventions. */
enum SceneSuspendResumeState {
 SCENE_TRANSITION_RETURN_254 = 8,
 SCENE_TRANSITION_INITIALIZE_AND_REGISTER_SLOT3 = 10,
 SCENE_TRANSITION_WAIT_CONTEXT_BIT15_CLEAR = 11,
 SCENE_TRANSITION_SET_CONTEXT_BIT14 = 12,
 SCENE_TRANSITION_WAIT_CONTEXT_BIT13_SET = 13,
 SCENE_TRANSITION_WAIT_BRIGHTNESS15_TO_STATE0 = 15,
 SCENE_TRANSITION_WAIT_BRIGHTNESS16_BEFORE_EXIT = 16,
 SCENE_TRANSITION_REQUEST_BRIGHTNESS16_EXIT = 17,
 SCENE_TRANSITION_REQUEST_CONTEXT_EXIT = 18,
 SCENE_TRANSITION_WAIT_BRIGHTNESS16_BEFORE_SUSPEND = 19,
 SCENE_TRANSITION_SUSPEND_TASKS_WITH_RESET = 20,
 SCENE_TRANSITION_REGISTER_RESET_SLOT8 = 21,
 SCENE_TRANSITION_WAIT_RESET_SUSPEND_DELAY = 22,
 SCENE_TRANSITION_WAIT_RESET_SLOT8_FF = 23,
 SCENE_TRANSITION_RESUME_TASKS_WITH_RESET = 24,
 SCENE_TRANSITION_WAIT_RESET_RESOURCES_READY = 25,
 SCENE_TRANSITION_CLEAR_AND_PREPARE_RESET_RESOURCES = 26,
 SCENE_TRANSITION_WAIT_PALETTE16_BEFORE_SUSPEND = 27,
 SCENE_TRANSITION_SUSPEND_TASKS_WITHOUT_RESET = 28,
 SCENE_TRANSITION_REGISTER_RETAINED_SLOT8 = 29,
 SCENE_TRANSITION_WAIT_RETAINED_SLOT8 = 30,
 SCENE_TRANSITION_RESUME_TASKS_WITHOUT_RESET = 31,
 SCENE_TRANSITION_WAIT_RETAINED_RESOURCES_READY = 32,
 SCENE_TRANSITION_WAIT_PALETTE15_TO_STATE0 = 33,
 SCENE_TRANSITION_CLEAR_AND_PREPARE_RETAINED_RESOURCES = 34
};

u32 StepSceneSuspendResumeTransitions(void) __asm__("CoreGlobal36_000241B4");
u32 StepSceneSuspendResumeTransitions(void)
{
 u8 first_display_mask_index,second_display_mask_index;u16 fill_a,fill_b,fill_c,fill_d;
 struct Node *node;
 if(ReadSave(13)==1 && (gScene.flags&1024)) return 2;
 switch(gScene.state) {
 case SCENE_TRANSITION_RETURN_254:return 254;
 case SCENE_TRANSITION_INITIALIZE_AND_REGISTER_SLOT3:
  InitializeScene(ReadSave(7),0);RegisterTask(&gTasks,3,CallbackA);gScene.state=SCENE_TRANSITION_WAIT_CONTEXT_BIT15_CLEAR;break;
 case SCENE_TRANSITION_WAIT_CONTEXT_BIT15_CLEAR:
  if(!PollEnter()) break;
  BeginEnter();GetChoices(&first_display_mask_index,&second_display_mask_index);
  if(PollPrimary()) {
   u32 mask=ChoiceMask(first_display_mask_index);
   register u32 merged __asm__("r1")=gDisplayFlags|mask;
   __asm__ volatile("" : "+r"(merged) : "r"(mask));
   gDisplayFlags=merged;
  }
  if(PollSecondary()) {
   u32 mask=ChoiceMask(second_display_mask_index);
   register u32 merged __asm__("r1")=gDisplayFlags|mask;
   __asm__ volatile("" : "+r"(merged) : "r"(mask));
   gDisplayFlags=merged;
  }
  {
   register u32 old_control __asm__("r1")=gDisplayFlags;
   register u32 merged_control __asm__("r0");
   register u32 display_bits __asm__("r3");
   __asm__ volatile("" : "+r"(old_control));
   display_bits=7232;
   __asm__ volatile("" : "+r"(display_bits));
   merged_control=display_bits|old_control;
   __asm__ volatile("" : "+r"(merged_control));
   gDisplayFlags=merged_control;
  }
  SetMode(6);gKeys.flags|=1;gScene.state=14;break;
 case SCENE_TRANSITION_SET_CONTEXT_BIT14:BeginExit();gScene.state=SCENE_TRANSITION_WAIT_CONTEXT_BIT13_SET;break;
 case SCENE_TRANSITION_WAIT_CONTEXT_BIT13_SET:
  if(!PollExit()) break;
  FinishExit();if(gScene.return_early) gScene.state=SCENE_TRANSITION_RETURN_254;else gScene.state=14;break;
 case SCENE_TRANSITION_WAIT_BRIGHTNESS15_TO_STATE0:if(PollTransition(15)) gScene.state=0;break;
 case SCENE_TRANSITION_WAIT_BRIGHTNESS16_BEFORE_EXIT:if(PollTransition(16)) gScene.state=SCENE_TRANSITION_SET_CONTEXT_BIT14;break;
 case SCENE_TRANSITION_REQUEST_BRIGHTNESS16_EXIT:gScene.return_early=1;SetTransition(16,16);gScene.state=SCENE_TRANSITION_WAIT_BRIGHTNESS16_BEFORE_EXIT;break;
 case SCENE_TRANSITION_REQUEST_CONTEXT_EXIT:gScene.return_early=1;gScene.state=SCENE_TRANSITION_SET_CONTEXT_BIT14;break;
 case SCENE_TRANSITION_WAIT_BRIGHTNESS16_BEFORE_SUSPEND:if(PollTransition(16)) gScene.state=SCENE_TRANSITION_SUSPEND_TASKS_WITH_RESET;break;
 case SCENE_TRANSITION_SUSPEND_TASKS_WITH_RESET:gScene.timer=8;SuspendSceneTasksAndAllocateBuffer(1);gScene.state=SCENE_TRANSITION_WAIT_RESET_SUSPEND_DELAY;break;
 case SCENE_TRANSITION_WAIT_RESET_SUSPEND_DELAY:
  if(gScene.timer) {if(--gScene.timer) break;}
  gScene.state=SCENE_TRANSITION_REGISTER_RESET_SLOT8;break;
 case SCENE_TRANSITION_REGISTER_RESET_SLOT8:RegisterTask(&gTasks,8,CallbackB);gScene.state=SCENE_TRANSITION_WAIT_RESET_SLOT8_FF;break;
 case SCENE_TRANSITION_WAIT_RESET_SLOT8_FF:if(gTasks.states[8]==255)gScene.state=SCENE_TRANSITION_RESUME_TASKS_WITH_RESET;break;
 case SCENE_TRANSITION_RESUME_TASKS_WITH_RESET:ResumeSceneTasksAndReleaseBuffer(1);gScene.state=SCENE_TRANSITION_CLEAR_AND_PREPARE_RESET_RESOURCES;break;
 case SCENE_TRANSITION_CLEAR_AND_PREPARE_RESET_RESOURCES:
  fill_a=0;CpuSet(&fill_a,(void*)0x0600E000,0x01000800);
  fill_b=0;CpuSet(&fill_b,(void*)0x06005000,0x01000800);
  ResetNode(GetActor());PrepareAssets();gScene.state=SCENE_TRANSITION_WAIT_RESET_RESOURCES_READY;break;
 case SCENE_TRANSITION_WAIT_RESET_RESOURCES_READY:
  ResetNode(GetActor());if(!PollAssets()) break;
  ClearAssets();FinishAssets();
  if(gPending) {
   node=FindNode(GetActor(),gPending);
   if(node)ApplyNode(node,10,node->direction,0);
   gPending=0;
  }
  SetTransition(8,15);gScene.state=SCENE_TRANSITION_WAIT_BRIGHTNESS15_TO_STATE0;break;
 case SCENE_TRANSITION_WAIT_PALETTE16_BEFORE_SUSPEND:if(PollTransitionOut(16))gScene.state=SCENE_TRANSITION_SUSPEND_TASKS_WITHOUT_RESET;break;
 case SCENE_TRANSITION_SUSPEND_TASKS_WITHOUT_RESET:SuspendSceneTasksAndAllocateBuffer(0);gScene.state=SCENE_TRANSITION_REGISTER_RETAINED_SLOT8;break;
 case SCENE_TRANSITION_REGISTER_RETAINED_SLOT8:RegisterTask(&gTasks,8,CallbackB);gScene.state=SCENE_TRANSITION_WAIT_RETAINED_SLOT8;break;
 case SCENE_TRANSITION_WAIT_RETAINED_SLOT8:
  if(ReadFlag(74)) {if(gTasks.states[8]==253)gScene.state=SCENE_TRANSITION_RESUME_TASKS_WITHOUT_RESET;}
  else {if(gTasks.states[8]==255)gScene.state=SCENE_TRANSITION_RESUME_TASKS_WITHOUT_RESET;}
  break;
 case SCENE_TRANSITION_RESUME_TASKS_WITHOUT_RESET:ResumeSceneTasksAndReleaseBuffer(0);gScene.state=SCENE_TRANSITION_CLEAR_AND_PREPARE_RETAINED_RESOURCES;break;
 case SCENE_TRANSITION_CLEAR_AND_PREPARE_RETAINED_RESOURCES:
  fill_c=0;CpuSet(&fill_c,(void*)0x0600E000,0x01000800);
  fill_d=0;CpuSet(&fill_d,(void*)0x06005000,0x01000800);
  ResetNode(GetActor());PrepareAssets();gScene.state=SCENE_TRANSITION_WAIT_RETAINED_RESOURCES_READY;break;
 case SCENE_TRANSITION_WAIT_RETAINED_RESOURCES_READY:
  ResetNode(GetActor());if(!PollAssets())break;
  SetTransitionOut(8,15);gScene.state=SCENE_TRANSITION_WAIT_PALETTE15_TO_STATE0;break;
 case SCENE_TRANSITION_WAIT_PALETTE15_TO_STATE0:if(PollTransitionOut(15))gScene.state=0;break;
 case 0:case 1:case 2:case 3:case 4:case 5:case 6:case 7:case 9:case 14:break;
 }
 return 2;
}
