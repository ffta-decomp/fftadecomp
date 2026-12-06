#define ADDRESS_08394028 0x08394028
#define ADDRESS_08394024 0x08394024
#define ADDRESS_03005F28 0x03005f28
#define ADDRESS_03005F2C 0x03005f2c
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;
typedef signed int s32;
struct Sprite {
 u16 flags;
 s16 depth, y;
 s16 saved_x, saved_y, saved_z;
 s16 screen_x, screen_y;
 s16 offset_x, offset_y;
 s8 flip_x, flip_y;
 u8 unknown_16[40];
 u8 pending;
 u8 unknown_3f[273];
 void *tree;
 const void *previous_graphics;
 const void *graphics;
 u8 unknown_15c[12];
 u32 dirty;
};
struct PositionQuery {
 s16 x, y;
 s32 valid : 16;
 u32 reserved : 16;
};
typedef char QuerySize8[(sizeof(struct PositionQuery) == 8) ? 1 : -1];
typedef char TreeAt336[((u32)&((struct Sprite *)0)->tree == 336) ? 1 : -1];
typedef char GraphicsAt344[((u32)&((struct Sprite *)0)->graphics == 344) ? 1 : -1];
typedef char DirtyAt360[((u32)&((struct Sprite *)0)->dirty == 360) ? 1 : -1];
typedef s32 (*PositionCallback)(const void *, s16, s16, u8, u8);
typedef void (*DrawCallback)(void *, struct Sprite *);
extern void RetailCall_0801c984(s16, s16, s16, s16 *, s16 *);
extern void *RetailCall_08021d9c(const void *tree);
extern void RetailCall_08021d48(const void *node, s16 *, s16 *);
extern const void *RetailCall_08021da8(const void *node, u8 *, u8 *);
extern void RetailCall_08021fb4(void *tree, void (*callback)(const void *, struct PositionQuery *), struct PositionQuery *);
extern void QueryNode_0808f804(const void *, struct PositionQuery *);
#define POSITION_CALLBACK (*(PositionCallback *)ADDRESS_08394028)
#define DRAW_CALLBACK (*(DrawCallback *)ADDRESS_08394024)
void CoreFrontier_0008EFCC(struct Sprite *incoming, u32 x_word, u32 y_word, u32 z_word)
{
 register struct Sprite *initial_context asm("r4");
 struct Sprite *sprite;
 s16 x, y, z;
 s16 offset_x;
 s16 offset_y;
 u8 flip_x;
 u8 flip_y;
 struct PositionQuery query;
 void *node;
 initial_context = incoming;
 asm("" : : "r"(initial_context));
 x = (s16)x_word;
 y = (s16)y_word;
 z = (s16)z_word;
 sprite = initial_context;
 RetailCall_0801c984(x, y, z, &sprite->screen_x, &sprite->screen_y);
 offset_x = 0;
 offset_y = 0;
 if (sprite->tree != 0) {
  s32 query_x;
  s32 query_y;
  s32 screen_x, delta_x, screen_y, delta_y;
  void *query_tree;
  node = RetailCall_08021d9c(sprite->tree);
  if (node == 0)
   return;
  RetailCall_08021d48(node, &offset_x, &offset_y);
  sprite->graphics = RetailCall_08021da8(node, &flip_x, &flip_y);
  screen_x = sprite->screen_x;
  delta_x = offset_x;
  screen_y = sprite->screen_y;
  delta_y = offset_y;
  asm("" : : "r"(screen_x), "r"(delta_x), "r"(screen_y), "r"(delta_y));
  query_tree = sprite->tree;
  asm("" : : "r"(query_tree));
  query_x = screen_x + delta_x;
  query_y = screen_y + delta_y;
  query.x = query_x;
  query.y = query_y;
  query.valid = 0;
  RetailCall_08021fb4(query_tree, QueryNode_0808f804, &query);
  if (query.valid == 0)
   return;
  if (sprite->flip_x != (s8)flip_x || sprite->flip_y != (s8)flip_y) {
   sprite->flip_x = flip_x;
   sprite->flip_y = flip_y;
   if ((sprite->flags & 8) == 0)
    sprite->flags &= ~2;
  }
 } else {
  sprite->offset_x = 0;
  sprite->offset_y = 0;
  if (sprite->graphics == 0)
   return;
  if (POSITION_CALLBACK(sprite->graphics, sprite->screen_x, sprite->screen_y, 0, 0) == 0)
   return;
 }
 sprite->depth = x + z;
 sprite->y = y;
 if (sprite->saved_x != x || sprite->saved_y != y || sprite->saved_z != z
  || offset_x != sprite->offset_x || offset_y != sprite->offset_y
  || sprite->graphics != sprite->previous_graphics) {
  if ((sprite->flags & 8) == 0) {
   sprite->flags &= ~2;
   if (sprite->previous_graphics == 0)
    *(u8 *)ADDRESS_03005F28 = 0;
   sprite->previous_graphics = 0;
   sprite->pending = 0;
  }
  sprite->flags &= ~16;
  sprite->saved_x = x;
  sprite->saved_y = y;
  sprite->saved_z = z;
 }
 sprite->offset_x = offset_x;
 sprite->offset_y = offset_y;
 sprite->dirty = 0;
 DRAW_CALLBACK(*(void **)ADDRESS_03005F2C, sprite);
}
