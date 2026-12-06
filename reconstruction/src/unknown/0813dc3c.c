#include "abi/upstream/shubshub/control_flags.h"
typedef struct {
 s16 x, y, width, height;
} Rectangle;
typedef char RectangleSize8[(sizeof(Rectangle) == 8) ? 1 : -1];
extern void RetailCall_0814186c(const void *source, void *destination, u32 control);
#define SHADOW g_control_flags_03000940
void CoreRegistered40_0013DC3C(const Rectangle *source, u8 window)
{
 Rectangle rectangle;
 RetailCall_0814186c(source, &rectangle, 4);
 if (rectangle.x <= 239 && rectangle.y <= 159) {
  if (rectangle.x < 0) {
   rectangle.width += rectangle.x;
   rectangle.width = rectangle.width < 0 ? 0 : rectangle.width;
   rectangle.x = 0;
  }
  if (rectangle.x + rectangle.width > 240)
   rectangle.width = 239 - rectangle.x;
  if (rectangle.y < 0) {
   rectangle.height += rectangle.y;
   rectangle.height = rectangle.height < 0 ? 0 : rectangle.height;
   rectangle.y = 0;
  }
  if (rectangle.y + rectangle.height > 160)
   rectangle.height = 159 - rectangle.y;
 } else {
  rectangle.x = rectangle.y = rectangle.width = rectangle.height = 0;
 }
 if (window == 0) {
  SHADOW.win0h_hi = rectangle.x;
  SHADOW.win0h_lo = rectangle.x + (u8)rectangle.width;
  SHADOW.win0v_hi = rectangle.y;
  SHADOW.win0v_lo = rectangle.y + (u8)rectangle.height;
 } else {
  SHADOW.win1h_hi = rectangle.x;
  SHADOW.win1h_lo = rectangle.x + (u8)rectangle.width;
  SHADOW.win1v_hi = rectangle.y;
  SHADOW.win1v_lo = rectangle.y + (u8)rectangle.height;
 }
}
