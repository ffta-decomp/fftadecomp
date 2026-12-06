#include "abi/upstream/shubshub/control_flags.h"
#define ADDRESS_0836D4BC 0x0836d4bc
#define ADDRESS_083947B4 0x083947b4
#define ADDRESS_03003860 0x03003860
struct State { u16 phase; };
struct Payload {
 u8 busy;
 u8 unknown_01;
 u16 flags;
 u8 unknown_04[2252];
 void *sprites[16];
 void *child;
 u8 unknown_914[452];
 u8 display[80];
};
typedef char SpritesAt8D0[((u32)&((struct Payload *)0)->sprites == 0x8d0) ? 1 : -1];
typedef char ChildAt910[((u32)&((struct Payload *)0)->child == 0x910) ? 1 : -1];
typedef char DisplayAtAD8[((u32)&((struct Payload *)0)->display == 0xad8) ? 1 : -1];
typedef void (*MemoryCopy)(void *, const void *, u32);
#define COPY (*(MemoryCopy *)ADDRESS_0836D4BC)
#define SHADOW g_control_flags_03000940
typedef char ShadowSize80[(sizeof(SHADOW) == 80) ? 1 : -1];
extern u16 RetailCall_080035a8(u8 layer);
extern void *RetailCall_0808f79c(void);
extern void RetailCall_0808f7cc(void *sprite);
extern void *RetailCall_080d7a70(const void *, u8, void *parent);
extern u8 RetailCall_080d7a9c(void *);
extern void RetailCall_080d7ab0(void *);
extern void RetailCall_080d3994(void);
extern void RetailCall_080d39d4(void);
extern void *RetailCall_080d3af8(void);
extern void RetailCall_08000b68(void *, u32, u32, u16);
extern void RetailCall_08000b20(void *, u16, u32, u16);
extern u16 RetailCall_0801ae00(void);
extern void RetailCall_08141868(const void *, void *, u32);
static inline u32 AlternatePalette(void)
{
 switch (RetailCall_0801ae00()) {
 case 4:
 case 63:
  return 1;
 default:
  return 0;
 }
}
u32 CoreClosure31_000D3208(void *parent, struct State *state, struct Payload *payload)
{
 switch (state->phase) {
 case 0: {
  u8 i;
  void *copy_destination;
  SHADOW.display &= ~RetailCall_080035a8(2);
  SHADOW.display &= ~RetailCall_080035a8(3);
  copy_destination = payload->display;
  asm("" : "+r"(copy_destination));
  COPY(copy_destination, &SHADOW, 80);
  for (i = 0; i < 16; ++i)
   payload->sprites[i] = RetailCall_0808f79c();
  payload->child = RetailCall_080d7a70((const void *)ADDRESS_083947B4, 3, parent);
  payload->busy = 1;
  break;
 }
 case 1:
  break;
 case 256:
  if ((payload->flags & 4) == 0) {
   u32 first_palette;
   u32 palette_count;
   u32 alternate;
   register u32 first_offset asm("r0");
   register u8 *palette_work asm("r4");
   register u8 *first_destination asm("r1");
   register u32 palette_bytes asm("r2");
   u32 first_zero;
   u32 second_zero;
   RetailCall_08000b68(RetailCall_080d3af8(), 0, 0x0600ffc0, 16);
   first_palette = 6;
   palette_count = 4;
   alternate = AlternatePalette();
   asm("" : : "r"(alternate));
   if (alternate) {
    first_palette = 8;
    palette_count = 2;
   }
   first_zero = 0;
   first_offset = first_palette * 32;
   asm("" : "+r"(first_offset));
   palette_work = (u8 *)ADDRESS_03003860;
   asm("" : "+r"(palette_work));
   first_destination = (u8 *)(first_offset + (u32)palette_work);
   asm("" : "+r"(first_destination));
   palette_bytes = palette_count * 32;
   asm("" : "+r"(palette_bytes));
   RetailCall_08141868(&first_zero, first_destination,
    0x01000000 | ((palette_bytes >> 2) & 0x1fffff));
   second_zero = 0;
   RetailCall_08141868(&second_zero, palette_work + 704, 0x01000038);
  }
  payload->flags &= ~4;
  ++state->phase;
  break;
 case 257:
  if (RetailCall_080d7a9c(payload->child)) {
   RetailCall_080d7ab0(payload->child);
   payload->child = 0;
   RetailCall_080d3994();
   RetailCall_080d39d4();
   ++state->phase;
  }
  break;
 case 258:
  if (payload->busy == 0) {
   u8 i;
   if ((payload->flags & 8) == 0) {
    const void *copy_source;
    u16 scroll_1h;
    u32 blend_control_low = 0;
    u32 blend_control_high = 0;
    u32 blend_alpha_low = 0;
    u32 blend_alpha_high = 0;
    u32 blend_y = 0;
    u16 scroll_1v;
    u16 scroll_0h;
    u16 scroll_0v;
    scroll_1h = SHADOW.bg1hofs;
    scroll_1v = SHADOW.bg1vofs;
    scroll_0h = SHADOW.bg0hofs;
    scroll_0v = SHADOW.bg0vofs;
    if (payload->flags & 16) {
     blend_control_low = SHADOW.bldcnt_lo;
     blend_control_high = SHADOW.bldcnt_hi;
     blend_alpha_low = SHADOW.bldalpha_lo;
     blend_alpha_high = SHADOW.bldalpha_hi;
     blend_y = SHADOW.bldy_lo;
    }
    copy_source = payload->display;
    asm("" : "+r"(copy_source));
    COPY(&SHADOW, copy_source, 80);
    if (payload->flags & 16) {
     SHADOW.bldcnt_lo = blend_control_low;
     SHADOW.bldcnt_hi = blend_control_high;
     SHADOW.bldalpha_lo = blend_alpha_low;
     SHADOW.bldalpha_hi = blend_alpha_high;
     SHADOW.bldy_lo = blend_y;
    }
    SHADOW.bg1hofs = scroll_1h;
    SHADOW.bg1vofs = scroll_1v;
    SHADOW.bg0hofs = scroll_0h;
    SHADOW.bg0vofs = scroll_0v;
   }
   for (i = 0; i < 16; ++i)
    RetailCall_0808f7cc(payload->sprites[i]);
   if ((payload->flags & 8) == 0) {
    RetailCall_08000b20(RetailCall_080d3af8(), 0, 0x06005800, 1024);
    ++state->phase;
   } else {
    state->phase = 262;
   }
  }
  break;
 case 259:
  RetailCall_08000b20(RetailCall_080d3af8(), 0, 0x06005000, 1024);
  ++state->phase;
  break;
 case 260:
  RetailCall_08000b20(RetailCall_080d3af8(), 0, 0x0600c800, 7168);
  ++state->phase;
  break;
 case 261:
  ++state->phase;
  break;
 case 262:
  state->phase = 2;
  break;
 }
 return 0;
}
