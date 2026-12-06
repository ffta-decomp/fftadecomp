typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;
typedef struct {
 u8 unknown_00[14];
 s16 x, y;
} Object;
typedef struct {
 Object *object;
 u8 selector, magnitude, period, unknown_07;
 s16 duration;
} Parameters;
typedef struct {
 u16 phase, unknown_02;
 Parameters *parameters;
 u8 unknown_08[12];
 u16 delay;
} Descriptor;
typedef struct {
 Object *object;
 u8 toggle, unknown_05;
 u16 period_count;
 u16 x, y;
 u8 selector, magnitude, period, unknown_0f;
 s16 duration;
 u16 delay, final_wait, unknown_16;
} Payload;
#define OFFSET(T, M) ((unsigned long)&(((T *)0)->M))
typedef char CheckPayloadSize[(sizeof(Payload) == 24) ? 1 : -1];
typedef char CheckDuration[(OFFSET(Payload, duration) == 16) ? 1 : -1];
typedef char CheckFinalWait[(OFFSET(Payload, final_wait) == 20) ? 1 : -1];
extern s8 RetailCall_080dbc88(Object *object);
u32 RemainingBand43_000DEC84(void *task, Descriptor *descriptor, Payload *payload)
{
 switch (descriptor->phase) {
 case 0: {
  Parameters *parameters = descriptor->parameters;
  payload->object = parameters->object;
  payload->selector = parameters->selector;
  payload->magnitude = parameters->magnitude;
  payload->period = parameters->period;
  payload->duration = parameters->duration;
  payload->delay = descriptor->delay;
  break;
 }
 case 1: {
  Object *object = payload->object;
  object->x = 0;
  object->y = 0;
  break;
 }
 case 0x100: {
  s8 direction;
  if (payload->delay != 0 && --payload->delay != 0)
   break;
  direction = RetailCall_080dbc88(payload->object);
  switch (payload->selector) {
  case 0:
   if (direction == 0 || direction == 2)
    payload->y = payload->magnitude;
   else
    payload->x = payload->magnitude;
   break;
  case 1:
   if (direction == 0 || direction == 2)
    payload->x = payload->magnitude;
   else
    payload->y = payload->magnitude;
   break;
  case 2:
   payload->x = payload->magnitude;
   break;
  case 3:
   payload->y = payload->magnitude;
   break;
  case 4:
   payload->x = payload->magnitude;
   payload->y = -payload->magnitude;
   break;
  case 5:
   payload->x = payload->magnitude;
   payload->y = payload->magnitude;
   break;
  }
  payload->period_count = payload->period;
  descriptor->phase++;
  break;
 }
 case 0x101: {
  s16 x, y;
  Object *object;
  u16 remaining;
  if (--payload->period_count == 0) {
   payload->toggle = !payload->toggle;
   payload->period_count = payload->period;
  }
  x = payload->x;
  y = payload->y;
  if (payload->toggle) {
   x = -x;
   y = -y;
  }
  object = payload->object;
  if (object->x != (s16)x || object->y != (s16)y) {
   object->x = x;
   object->y = y;
  }
  remaining = payload->duration;
  if (payload->duration != -1) {
   payload->duration = remaining - 1;
   if (payload->duration == 0) {
    object->x = 0;
    object->y = 0;
    descriptor->phase++;
   }
  }
  break;
 }
 case 0x102:
  if (payload->final_wait == 0 || --payload->final_wait == 0)
   descriptor->phase = 2;
  break;
 }
 return 0;
}
