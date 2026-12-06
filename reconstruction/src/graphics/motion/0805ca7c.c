typedef unsigned char u8;typedef signed char s8;typedef unsigned short u16;typedef signed short s16;typedef unsigned int u32;typedef signed int s32;
typedef struct {u8 unknown0[8];void *actors[2],*parents[2];u8 unknown24[8194];u8 chance[2],counter[2],unknown201e[2],position[2],unknown2022[2],state[2],direction[2],current_x[2],current_y[2],destination_x[2],destination_y[2];s16 screen_x[2],screen_y[2];}Wandering;
typedef struct {u8 count,unknown1[3];u8 *coordinates;}Route;

extern Wandering *CurrentWandering asm("CurrentWandering");
extern Route Routes[2] asm("Routes");
extern s8 Directions[4][2] asm("Directions");
extern s32 RandomWord(void) asm("RandomWord"),SignedRemainder(s32,s32) asm("SignedRemainder");
extern void *ReplaceActor(void*,void*,u32,u32,u32,u32,u32) asm("ReplaceActor");
extern u32 ActorComplete(void*) asm("ActorComplete"),GetActorProperty(void*) asm("GetActorProperty");
extern void SetParentState(void*,u32,u32) asm("SetParentState"),SetActorProperty(void*,u32) asm("SetActorProperty");
extern s32 Interpolate(s16,s16,u16,u16) asm("Interpolate");
extern void ConvertTile(u8,u8,volatile s16*,volatile s16*) asm("ConvertTile");
/* The second projection defines an adjacent X/Y pair at SP24/SP26.
 * The word view below is address-only for the LEA island; it is never read. */
typedef union {
 struct { s16 x,y; } axes;
 u32 address_anchor;
} ProjectedTarget;
typedef char ProjectedTargetSize[sizeof(ProjectedTarget)==4?1:-1];
void UpdateAuthoredRouteWandering(u8 slot) __asm__("SceneTaskDependency_0005CA7C");
void UpdateAuthoredRouteWandering(u8 slot)
{
 u8 candidate_indices[4],candidate_directions[4];
 s16 initial_x,initial_y;
 ProjectedTarget target;
 s32 state=CurrentWandering->state[slot];
 switch(state){
 case 0:{
  u32 random=(u16)SignedRemainder((s16)RandomWord(),255);
  u8 direction,match_count;
  u32 property;
  if(random>99){
   if((s32)random<CurrentWandering->chance[slot]+100){
    void *created=ReplaceActor(CurrentWandering->parents[slot],CurrentWandering->actors[slot],0,20,CurrentWandering->position[slot],CurrentWandering->direction[slot]+24,state);
    CurrentWandering->actors[slot]=created;
    SetParentState(CurrentWandering->parents[slot],2,1);
    CurrentWandering->state[slot]=3;
    break;
   }
  }else{
   if((s32)random<CurrentWandering->chance[slot]+100){
    goto enter_idle;
   }
  }
  CurrentWandering->counter[slot]=0;
  direction=0;match_count=0;
  do{
   u8 index=0;
   while(index<Routes[slot].count){
    if(CurrentWandering->current_x[slot]+Directions[direction][0]==Routes[slot].coordinates[index] && CurrentWandering->current_y[slot]+Directions[direction][1]==Routes[slot].coordinates[index+1]){
     candidate_indices[match_count]=index;
     candidate_directions[match_count]=direction;
     match_count++;
     break;
    }
    index+=2;
   }
   direction++;
  }while(direction<=3);
  if(match_count==0)break;
  random=(u16)SignedRemainder((s16)RandomWord(),match_count);
  CurrentWandering->destination_x[slot]=Routes[slot].coordinates[candidate_indices[random]];
  CurrentWandering->destination_y[slot]=Routes[slot].coordinates[candidate_indices[random]+1];
  CurrentWandering->direction[slot]=candidate_directions[random];
  property=GetActorProperty(CurrentWandering->actors[slot]);
  {
   void *created=ReplaceActor(CurrentWandering->parents[slot],CurrentWandering->actors[slot],0,20,CurrentWandering->position[slot],CurrentWandering->direction[slot]+4,0);
   CurrentWandering->actors[slot]=created;
  }
  SetParentState(CurrentWandering->parents[slot],0,2);
  SetActorProperty(CurrentWandering->actors[slot],property);
  CurrentWandering->state[slot]=2;
  break;
enter_idle:
  CurrentWandering->counter[slot]=state;
  CurrentWandering->state[slot]=1;
  break;
 }
 case 1:{
  register Wandering *idle_root __asm__("r1");
  register u8 *idle_counter_address __asm__("r2");
  CurrentWandering->counter[slot]++;
  idle_root=CurrentWandering;__asm__("" : "+r"(idle_root));
  idle_counter_address=(u8 *)idle_root+0x201c;__asm__("" : "+r"(idle_counter_address));
  idle_counter_address+=slot;__asm__("" : "+r"(idle_counter_address));
  if(*idle_counter_address>254){
   register u8 *reset_address __asm__("r0")=(u8 *)idle_root+0x2024;
   __asm__("" : "+r"(reset_address));
   reset_address+=slot;__asm__("" : "+r"(reset_address));
   *reset_address=0;
  }
  break;
 }
 case 2:{
  register s32 screen __asm__("r0");
  Wandering *after_first,*after_second,*projection_root;
  register u32 x_field_offset __asm__("r5");
  register s16 *initial_x_out __asm__("r6");
  s16 *initial_y_out;
  register s16 *target_x_out __asm__("r5");
  register s16 *target_y_argument __asm__("r3");
  register s16 *target_y_saved __asm__("r8");
  u8 current_x_argument,current_y_argument;
  u8 destination_x_argument,destination_y_argument;
  register u8 *destination_x_address __asm__("r0");
  register u32 destination_y_offset __asm__("r2");
  register u8 *destination_y_address __asm__("r1");
  CurrentWandering->counter[slot]++;
  projection_root=CurrentWandering;__asm__("" : "+r"(projection_root));
  x_field_offset=0x2028;__asm__("" : "+r"(x_field_offset));
  current_x_argument=*((u8 *)projection_root+x_field_offset+slot);
  current_y_argument=projection_root->current_y[slot];
  initial_x_out=&initial_x;
  initial_y_out=&initial_y;
  /* Both real OUT addresses are simultaneously live here. X survives the
   * second projection, Y survives the first interpolation as in the retail. */
  __asm__("" : "+r"(initial_x_out) : "r"(initial_y_out));
  ConvertTile(current_x_argument,current_y_argument,initial_x_out,initial_y_out);
  projection_root=CurrentWandering;__asm__("" : "+r"(projection_root));
  x_field_offset+=4;__asm__("" : "+r"(x_field_offset));
  /* Native target byte addresses are distinct from their input field
   * offsets and from the OUT addresses created after both byte loads. */
  destination_x_address=(u8 *)projection_root+x_field_offset+slot;
  __asm__("" : "+r"(destination_x_address));
  destination_x_argument=*destination_x_address;
  __asm__("" : : "r"(destination_x_argument));
  destination_y_offset=0x202e;
  __asm__("" : "+r"(destination_y_offset));
  destination_y_address=(u8 *)projection_root+destination_y_offset;
  __asm__("" : "+r"(destination_y_address));
  destination_y_address+=slot;
  __asm__("" : "+r"(destination_y_address));
  destination_y_argument=*destination_y_address;
  /* x_field_offset has ended at the real byte load. The target X OUT now
   * occupies its native R5 interval; target Y has distinct argument/survivor
   * identities R3/R8 because it is read after the first interpolation. */
  target_x_out=&target.axes.x;
  /* Owned mixed island: original CDC6..CDCA, exactly 4 instruction bytes.
   * At this fixed frame the genuine target Y OUT is SP+26. The memory
   * operand names its real pair storage (LEA-style address only).
   * SP is read only; the two instructions define the actual R3 pointer.
   * Accept only with local44 / saved32 and all four OUT locations proved. */
  __asm__("mov %0, #26\n\tadd %0, sp @ pair address-only %1"
          : "=l"(target_y_argument) : "m"(target.address_anchor) : "cc");
  target_y_saved=target_y_argument;
  __asm__("" : : "r"(target_x_out),"r"(target_y_argument),"r"(target_y_saved));
  ConvertTile(destination_x_argument,destination_y_argument,
              target_x_out,target_y_argument);
  __asm__("" : : "r"(target_x_out));
  screen=Interpolate(*initial_x_out,*target_x_out,30,CurrentWandering->counter[slot]);
  __asm__("" : "+r"(screen));
  after_first=CurrentWandering;
  after_first->screen_x[slot]=screen;
  {
   s32 current_y_value=*initial_y_out;
   register s16 *target_y_read __asm__("r6")=target_y_saved;
   s32 target_y_value;
   /* The first X OUT has died. Native R6 now holds the distinct target Y
    * read address, formed after the current Y signed load, until its load. */
   __asm__("" : "+r"(target_y_read) : "r"(current_y_value));
   target_y_value=*target_y_read;
   screen=Interpolate(current_y_value,target_y_value,30,after_first->counter[slot]);
  }
  __asm__("" : "+r"(screen));
  after_second=CurrentWandering;
  after_second->screen_y[slot]=screen;
  if(after_second->counter[slot]>29){
   after_second->state[slot]=0;
   CurrentWandering->current_x[slot]=CurrentWandering->destination_x[slot];
   CurrentWandering->current_y[slot]=CurrentWandering->destination_y[slot];
  }
  break;
 }
 case 3:
  if(ActorComplete(CurrentWandering->actors[slot])!=0){
   void *created=ReplaceActor(CurrentWandering->parents[slot],CurrentWandering->actors[slot],0,20,CurrentWandering->position[slot],CurrentWandering->direction[slot]+4,0);
   CurrentWandering->actors[slot]=created;
   SetParentState(CurrentWandering->parents[slot],0,2);
   CurrentWandering->state[slot]=0;
  }
  break;
 }
}
