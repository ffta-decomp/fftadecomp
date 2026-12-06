#define ADDRESS_0200F428 0x0200F428
#define ADDRESS_03000990 0x03000990

#include "ffta/unsigned_types.h"
typedef signed char s8;
typedef signed int s32;
struct NativeShopTextList { u8 unknown00[21]; u8 width; };
struct NativeShopTextBuffers { u8 unknown00[16]; u8 *buffer; };
extern u32 GetNativeShopTileOffset(struct NativeShopTextList *, s32);
extern void ClearNativeShopTextCells(void *, u16);
extern u32 ProcessNativeShopText(void *, u32, const u8 *, u32, u32);

void DrawNativeShopTextLine(const u8 *, struct NativeShopTextList *, s8, u8)
    __asm__("SceneTaskDependency_0006E60C");
void DrawNativeShopTextLine(const u8 *text, struct NativeShopTextList *list, s8 row, u8 mode)
{
    u32 offset = GetNativeShopTileOffset(list, row);
    struct NativeShopTextBuffers *buffers = (struct NativeShopTextBuffers *)ADDRESS_03000990;
    u8 *buffer = buffers->buffer + ((u32)(u16)offset << 5);
    ClearNativeShopTextCells(buffer, list->width * 2);
    ProcessNativeShopText(*(u8 **)ADDRESS_0200F428 + 0x39F4, (u32)buffer, text, mode, 1);
}
