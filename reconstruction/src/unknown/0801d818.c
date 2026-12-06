typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct TransferDescriptor {
    u8 enabled;
    u8 mode;
    u8 unknown2[2];
    u8 priority;
    u8 unknown5;
    u16 tileOffset;
    u16 scaleX;
    u16 scaleY;
    u8 unknown12[18];
    u16 format;
    u8 unknown32[8];
    u16 x;
    u16 y;
    u8 unknown44[4];
} TransferDescriptor;

typedef struct TransferContext {
    u8 prefix[8];
    u16 format;
    u16 x;
    u16 y;
    u8 unknown[2];
    u32 tiles;
    u8 unknown2[4];
    u32 map;
    u32 palette;
} TransferContext;

extern TransferContext CurrentTransfer;
extern void RetailCall_0801b7f8(TransferDescriptor *, u32, u32, u32, u32, int);

void TaskConstructor45_0001D818(void)
{
    TransferDescriptor descriptor;
    TransferContext *display = &CurrentTransfer;
    u8 *shadow;

    descriptor.priority = 0;
    descriptor.tileOffset = 2048;
    descriptor.scaleX = 256;
    descriptor.scaleY = 256;
    descriptor.enabled = 1;
    descriptor.mode = 0;
    descriptor.x = display->x;
    descriptor.y = display->y;
    descriptor.format = display->format;
    RetailCall_0801b7f8(&descriptor, display->map, display->palette,
                       display->tiles, display->tiles + 8192, 1);
    shadow = (u8 *)display - 552;
    ;
    *(u16 *)(shadow + 44) &= 0xFFFD;
}
