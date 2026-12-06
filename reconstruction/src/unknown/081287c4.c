typedef unsigned char u8;
typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;
typedef signed int s32;
typedef struct {
 u8 unknown_00[6];
 u8 active;
} MotionOwner;
typedef struct {
 u16 phase, unknown_02;
 MotionOwner *object;
 u8 unknown_08[12];
 s16 x, y, divisor;
} Descriptor;
typedef struct {
 s32 target_x, target_y, current_x, current_y;
 s32 angle, turn_percent, speed, divisor, span;
} Motion;
typedef struct {
 MotionOwner *object;
 s32 x, y, divisor;
 Motion motion;
} Payload;
typedef char CheckPayloadSize[(sizeof(Payload) == 52) ? 1 : -1];
typedef char CheckMotionSize[(sizeof(Motion) == 36) ? 1 : -1];
extern void RetailCall_0801e6f0(s16 *x, s16 *y);
extern u32 RetailCall_08128708(Motion *motion);
extern u16 RetailCall_08141860(s16 horizontal, s16 vertical);
u32 CoreRegion_001287C4(void *task, Descriptor *descriptor, Payload *payload)
{
 switch (descriptor->phase) {
 case 0: {
  s16 current[2];
  s16 *current_values;
  register s16 *query_first __asm__("r0");
  s32 dx, dy;
  s32 divisor;
  Motion *motion;
  payload->object = descriptor->object;
  payload->x = descriptor->x;
  payload->y = descriptor->y;
  divisor = descriptor->divisor;
  payload->divisor = divisor;
  motion = &payload->motion;
  motion->target_x = payload->x << 8;
  motion->target_y = payload->y << 8;
  if (motion->speed == 0)
   motion->speed = 256;
  /* Original 0812881A establishes the first OUT before forming SP+2. */
  query_first = &current[0];
  __asm__("" : "+r"(query_first));
  RetailCall_0801e6f0(query_first, &current[1]);
  /* Original 08128824 reforms the OUT-object base after the query; no
   * address from the argument-preparation phase survives the call. */
  current_values = &current[0];
  __asm__("" : "+r"(current_values));
  motion->current_x = *current_values << 8;
  ++current_values;
  __asm__("" : "+r"(current_values));
  motion->current_y = *current_values << 8;
  motion->divisor = divisor;
  motion->turn_percent = 100;
  dx = motion->target_x - motion->current_x;
  if (dx < 0)
   dx = -dx;
  dy = motion->target_y - motion->current_y;
  if (dy < 0)
   dy = -dy;
  if (dx > dy)
   motion->span = dx;
  else
   motion->span = dy;
  motion->angle = RetailCall_08141860((s16)(dx >> 8), (s16)(dy >> 8)) >> 8;
  motion->speed = 256;
  break;
 }
 case 1:
  break;
 case 0x100:
  if ((u8)RetailCall_08128708(&payload->motion))
   break;
 case 0x101:
  payload->object->active = 1;
  descriptor->phase = 3;
  break;
 }
 return 0;
}
