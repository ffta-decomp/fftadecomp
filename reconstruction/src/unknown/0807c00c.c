#define ADDRESS_03002818 0x03002818
#define ADDRESS_03002740 0x03002740
#define ADDRESS_030009E0 0x030009e0
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;
struct SceneSources { u8 unknown_00[20]; const void *second; const void *first; };
struct WorkBuffers { u8 unknown_00[32]; u8 *tiles; };
typedef char SceneFirstAt24[((u32)&((struct SceneSources *)0)->first == 24) ? 1 : -1];
typedef char WorkTilesAt32[((u32)&((struct WorkBuffers *)0)->tiles == 32) ? 1 : -1];
#define SCENE_SOURCES (*(struct SceneSources **)ADDRESS_03002818)
#define WORK_BUFFERS ((struct WorkBuffers *)ADDRESS_03002740)
#define WINDOWS ((u8 *)ADDRESS_030009E0)
extern void *RetailCall_0808a268(s32 index, u8 kind, const void *first,
 const void *second, void *first_tiles, void *second_tiles, void *third,
 void *fourth, u8 left, u8 top, u8 width, u8 height, u8 x, u8 y,
 u8 first_width, u8 first_height, u8 second_width, u8 second_height);
extern void RetailCall_0814186c(const void *source, void *destination, u32 control);
extern void RetailCall_08016344(u16 *tiles, u8 width, u8 height, u16 flags,
 u8 stride, u16 tile, u8 palette);
extern void RetailCall_08016560(u16 *tiles, u8 width, u8 height, u16 flags,
 u8 stride, u16 tile, u8 palette);
extern u16 *RetailCall_0808b8e4(u32 index, u32 plane, s32 x, s32 y);
extern void RetailCall_0808b7c0(s32 index, u16 *destination, u16 tile,
 u16 count, u16 flags);
void CoreScene34_0007C00C(u32 enabled)
{
 u16 zero;
 u16 *zero_source;
 u16 *tile_destination;
 u8 *flag_destination;
 u32 tile;
 register u32 one asm("r5");
 register u32 attributes asm("r0");
 u8 *windows;
 u16 *destination;
 u8 *tiles;
 const void *first;
 const void *second;
 first = SCENE_SOURCES->first;
 second = SCENE_SOURCES->second;
 tiles = WORK_BUFFERS->tiles;
 RetailCall_0808a268(8, 12, first, second,
  tiles, tiles + 168, 0, 0,
  20, 8, 12, 7, 20, 8, 12, 7, 12, 7);
 windows = WINDOWS;
 windows[0x294] = enabled;
 windows[0x295] = 8;
 zero_source = &zero;
 asm("" : "+r"(zero_source));
 *zero_source = 0;
 RetailCall_0814186c(zero_source, (void *)0x0600c560, 0x010002c0);
 tile_destination = (u16 *)(windows + 0x26e);
 asm("" : "+r"(tile_destination));
 tile = 0x22b;
 asm("" : : "r"(tile));
 *tile_destination = tile;
 windows[0x261] = 0;
 flag_destination = windows + 0x2a8;
 asm("" : "+r"(flag_destination));
 one = 1;
 asm("" : : "r"(one));
 *flag_destination = one;
 windows[0x2a9] = one;
 windows[0x2aa] = 11;
 windows[0x2ab] = 4;
 RetailCall_08016344(*(u16 **)(windows + 0x27c),
  (u8)(windows[0x288] - 2), (u8)(windows[0x289] - 2), 0xc0,
  windows[0x288], 5, 12);
 RetailCall_08016560(*(u16 **)(windows + 0x278), 10, 5, 0xc0, 12, one, 12);
 destination = RetailCall_0808b8e4(8, 1, 1, 2);
 attributes = 0xe000;
 asm("" : : "r"(attributes));
 RetailCall_0808b7c0(8, destination, tile, 11, attributes);
}
