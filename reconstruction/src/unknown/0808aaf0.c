typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;
struct Rectangle { s8 left, top, right, bottom; };
struct Window {
 u8 unknown_00[16];
 u16 *first_tiles;
 u16 *second_tiles;
 u8 unknown_18[8];
 const u16 *first_buffer;
 const u16 *second_buffer;
 u8 unknown_28[8];
 struct Rectangle current;
 u8 unknown_34[16];
 struct Rectangle saved;
 u8 unknown_48[4];
};
typedef char WindowSize76[(sizeof(struct Window) == 76) ? 1 : -1];
typedef char SavedAt68[((u32)&((struct Window *)0)->saved == 68) ? 1 : -1];
typedef char CurrentAt48[((u32)&((struct Window *)0)->current == 48) ? 1 : -1];
typedef char FirstBufferAt32[((u32)&((struct Window *)0)->first_buffer == 32) ? 1 : -1];
extern struct Window gWindows8AAF0[];
extern void RetailCall_08000f48(const void *, void *, u16 count);
extern void RetailCall_0814186c(const void *, void *, u32 control);
static inline s32 TileOffset(s32 x, s32 y)
{
 register s32 row asm("r0") = y * 32;
 register s32 offset asm("r1");
 asm("" : : "r"(row));
 offset = x + row;
 asm("" : : "r"(offset));
 return offset;
}
static inline u16 *OffsetSecondTiles(u16 *base, s32 offset)
{
 register u16 *loaded asm("r0") = base;
 asm("" : : "r"(loaded));
 return loaded + offset;
}
void CoreRegion_0008AAF0(u32 index)
{
 register const u16 *initial_buffer asm("r9");
 register const u16 *buffer_test asm("r0");
 buffer_test = gWindows8AAF0[index].first_buffer;
 initial_buffer = buffer_test;
 asm("" : : "r"(initial_buffer), "r"(buffer_test));
 if (buffer_test != 0) {
  s32 x = gWindows8AAF0[index].saved.left;
  s32 y = gWindows8AAF0[index].saved.top;
  s32 offset = TileOffset(x, y);
  register u16 *first asm("r8") = gWindows8AAF0[index].first_tiles + offset;
  register u16 *second asm("r6") = OffsetSecondTiles(gWindows8AAF0[index].second_tiles, offset);
  register const u16 *first_buffer asm("r10") = initial_buffer;
  register const u16 *second_buffer asm("r9");
  s32 width;
  s32 height;
  asm("" : : "r"(first_buffer));
  second_buffer = gWindows8AAF0[index].second_buffer;
  width = gWindows8AAF0[index].saved.right - x;
  height = gWindows8AAF0[index].saved.bottom - y;
  asm("" : "+r"(first), "+r"(second));
  while (height != 0) {
   RetailCall_08000f48(first_buffer, first, width);
   first += 32;
   first_buffer += width;
   RetailCall_08000f48(second_buffer, second, width);
   second += 32;
   second_buffer += width;
   --height;
  }
 } else {
  s32 x = gWindows8AAF0[index].current.left;
  s32 y = gWindows8AAF0[index].current.top;
  s32 offset = TileOffset(x, y);
  register u16 *first asm("r8") = gWindows8AAF0[index].first_tiles + offset;
  register u16 *second asm("r6") = OffsetSecondTiles(gWindows8AAF0[index].second_tiles, offset);
  s32 width = gWindows8AAF0[index].current.right - x;
  s32 height = gWindows8AAF0[index].current.bottom - y;
  u16 first_zero;
  u16 second_zero;
  register u16 *first_fill asm("r10");
  register u32 second_fill_address asm("r7");
  u16 *second_fill;
  register u32 fill_zero asm("r9");
  u32 control;
  asm("" : "+r"(first), "+r"(second));
  if (height != 0) {
   first_fill = &first_zero;
   asm("" : : "r"(first_fill));
   fill_zero = 0;
   asm("" : : "r"(fill_zero));
   control = 0x01000000 | (width & 0x1fffff);
   second_fill_address = (u32)&second_zero;
   asm("" : "+r"(second_fill_address));
   second_fill = (u16 *)second_fill_address;
   do {
   {
    register u32 store_value asm("r0") = fill_zero;
    asm("" : : "r"(store_value));
    *first_fill = store_value;
   }
   RetailCall_0814186c(&first_zero, first, control);
   {
    register u32 row_bytes asm("r1") = 64;
    asm("" : "+r"(row_bytes));
    first = (u16 *)((u8 *)first + row_bytes);
   }
   {
    register u32 store_value asm("r0") = fill_zero;
    asm("" : : "r"(store_value));
    *second_fill = store_value;
   }
   RetailCall_0814186c(second_fill, second, control);
   second += 32;
   --height;
   } while (height != 0);
  }
 }
}
