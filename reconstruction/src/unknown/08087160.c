#include "abi/upstream/shubshub/control_flags.h"
#define ADDRESS_03003860 0x03003860
#define ADDRESS_030027F0 0x030027f0
#define ADDRESS_03000EB0 0x03000eb0
#define ADDRESS_03000E60 0x03000e60
#define ADDRESS_03000E80 0x03000e80
#define ADDRESS_030008B0 0x030008b0
#define ADDRESS_03000990 0x03000990
struct BackgroundLayer {
 u32 unknown_00;
 u32 scroll_y;
 u32 scroll_x;
 u8 width, height;
 u16 unknown_0e;
 u32 tiles, map;
};
typedef char LayerSize24[(sizeof(struct BackgroundLayer) == 24) ? 1 : -1];
typedef char LayerTilesAt16[((u32)&((struct BackgroundLayer *)0)->tiles == 16) ? 1 : -1];
typedef char LayerMapAt20[((u32)&((struct BackgroundLayer *)0)->map == 20) ? 1 : -1];
extern void RetailCall_0814186c(const void *source, void *destination, u32 control);
#define SHADOW g_control_flags_03000940
#define INITIALIZE_LAYER(layer, map_address, width_value) \
 (layer)->tiles = tile_base; \
 (layer)->map = (map_address); \
 (layer)->scroll_x = 0; \
 (layer)->scroll_y = 0; \
 (layer)->width = (width_value); \
 (layer)->height = 32
void CoreScene34_00087160(void)
{
 u16 first_zero;
 register u32 tile_base asm("r3");
 register u32 wide_width asm("r4");
 register u32 fill_zero asm("r6");
 u16 *fill_source;
 register u16 *palette_work asm("r4");
 u32 fill_mode;
 u16 second_zero;
 fill_source = &first_zero;
 asm("" : "+r"(fill_source));
 fill_zero = 0;
 asm("" : "+r"(fill_zero));
 *fill_source = fill_zero;
 palette_work = (u16 *)ADDRESS_03003860;
 asm("" : "+r"(palette_work));
 fill_mode = 0x01000100;
 RetailCall_0814186c(fill_source, palette_work, fill_mode);
 second_zero = fill_zero;
 palette_work += 256;
 asm("" : "+r"(palette_work));
 RetailCall_0814186c(&second_zero, palette_work, fill_mode);
 SHADOW.bg1vofs = 4;
 SHADOW.bg0vofs = SHADOW.bg1vofs;
 SHADOW.bg1hofs = 0;
 SHADOW.bg0hofs = SHADOW.bg1hofs;
 SHADOW.bg3hofs = 0;
 SHADOW.bg3vofs = SHADOW.bg3hofs;
 SHADOW.bg2hofs = SHADOW.bg3vofs;
 SHADOW.bg2vofs = SHADOW.bg2hofs;
 SHADOW.bg0cnt = 0xae0b;
 SHADOW.bg1cnt = 0xac0a;
 SHADOW.bg2cnt = 0x2b0a;
 SHADOW.bg3cnt = 0x2a08;
 SHADOW.bldcnt_lo = 0x44;
 SHADOW.bldcnt_hi = 0x11;
 *(volatile u16 *)ADDRESS_030027F0 = 0x1144;
 *(volatile u16 *)ADDRESS_03000EB0 = 0x1144;
 SHADOW.bldy_lo = fill_zero;
 SHADOW.bldalpha_lo = 11;
 SHADOW.bldalpha_hi = 8;
 SHADOW.win0v_lo = fill_zero;
 SHADOW.win0v_hi = SHADOW.win0v_lo;
 SHADOW.win0h_lo = SHADOW.win0v_hi;
 SHADOW.win0h_hi = SHADOW.win0h_lo;
 SHADOW.win1v_hi = fill_zero;
 SHADOW.win1v_lo = SHADOW.win1v_hi;
 SHADOW.win1h_hi = SHADOW.win1v_lo;
 SHADOW.win1h_lo = SHADOW.win1h_hi;
 SHADOW.display = 0x1f40;
 SHADOW.winout_lo = 0x3f;
 SHADOW.winout_hi = fill_zero;
 {
  register struct BackgroundLayer *first asm("r1");
  first = (struct BackgroundLayer *)ADDRESS_03000E60;
  asm("" : "+r"(first));
  tile_base = 0x06008000;
  asm("" : : "r"(tile_base));
  first->tiles = tile_base;
  first->map = 0x06007000;
  first->scroll_x = 0;
  first->scroll_y = 0;
  wide_width = 64;
  asm("" : : "r"(wide_width));
  first->width = wide_width;
  first->height = 32;
 }
 {
  register struct BackgroundLayer *second asm("r0");
  second = (struct BackgroundLayer *)ADDRESS_03000E80;
  asm("" : "+r"(second));
  INITIALIZE_LAYER(second, 0x06006000, wide_width);
 }
 {
  register struct BackgroundLayer *third asm("r0");
  third = (struct BackgroundLayer *)ADDRESS_030008B0;
  asm("" : "+r"(third));
  INITIALIZE_LAYER(third, 0x06005800, 32);
 }
 {
  register struct BackgroundLayer *fourth asm("r0");
  fourth = (struct BackgroundLayer *)ADDRESS_03000990;
  asm("" : "+r"(fourth));
  INITIALIZE_LAYER(fourth, 0x06005000, 32);
 }
}
