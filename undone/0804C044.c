typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;
typedef signed int s32;

extern volatile s8 data_030009E0[];

typedef struct FrameRow {
    u16 image_index;
    u16 duration;
} FrameRow;

typedef struct AnimationRecord {
    const FrameRow *frames;
    const u8 *data;
    u16 frame;
    u16 mode;
    u8 type;
    u8 active;
    u8 frame_count;
    u8 tick;
    u8 x;
    u8 y;
    u8 style;
    u8 flags;
    u8 extra;
    u8 pad21;
    u16 value22;
    const u8 *asset;
} AnimationRecord;


void DrawSprite0(const void *, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32) __asm__("RetailCall_08001cf0");
void DrawSprite1(const void *, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32) __asm__("RetailCall_08001f34");
void UpdateCursor(void *, u32, u32, u32) __asm__("RetailCall_0804c788");
u32 SignedRemainder(s32, s32) __asm__("RetailCall_08142950");
u32 CursorRemainder(u32, u32) __asm__("RetailCall_08142b28");


typedef struct AnimationPool {
    volatile u16 count;
    u16 reserved;
    AnimationRecord *records;
} AnimationPool;


typedef char AnimationRecordMustBe28[(sizeof(AnimationRecord) == 28) ? 1 : -1];
typedef char FrameRowMustBe4[(sizeof(FrameRow) == 4) ? 1 : -1];

void CoreRegion_0004C044(u32 unused_r0, u8 *incoming_task_context)
{
    u8 *task_context = incoming_task_context;
    volatile AnimationPool *pool;
    AnimationRecord *record;
    register u32 index __asm__("r6");
    register u32 flag_offset __asm__("r9");
    u8 * volatile *root_slot;
    register u8 * volatile *saved_root_slot __asm__("r8");
    u8 type;
    const FrameRow *frame_row;
    const u8 *image;
    u16 image_index;
    u32 image_offset;
    u16 tuple[4];
    u8 *root;
    u8 *view;
    u8 *coordinate;
    u8 flags;
    u32 next_tick;
    u8 tick_for_compare;
    u16 tick_frame_index;
    const FrameRow *tick_frame_base;
    u32 tick_frame_offset;
    u32 tick_frame_address;
    register const FrameRow *duration_row __asm__("r1");
    register const FrameRow *image_row_r0 __asm__("r0");
    register const u8 *asset_base_r1 __asm__("r1");
    s32 x;
    s32 y;
    s32 displacement;
    s32 signed_value;
    volatile s8 *scene_value_address;
    register s32 scene_value __asm__("r2");

    /* Keep the incoming context as an ordinary ABI-preserved C value. */
    pool = (volatile AnimationPool *)0x03000E30;
    record = pool->records;
    index = 0;
    __asm__ volatile ("" : "+r" (index));
    while (index < *(volatile u16 *)0x03000E30) {
        if (record->active != 0) {
            type = record->type;
            if (type <= 6) {
                switch (type) {
                case 0:
                case 1:
                    image_index = record->frame;
                    frame_row = record->frames;
                    image_row_r0 = frame_row + image_index;
                    image_index = image_row_r0->image_index;
                    image_offset = (u32)image_index * 4;
                    asset_base_r1 = record->asset;
                    image_offset = *(const u32 *)(asset_base_r1 + image_offset);
                    image = asset_base_r1 + image_offset;
                    if (*(volatile u8 *)&record->type == 1) {
                        DrawSprite0(image, record->x, record->y, 0, 0, 0, 0, 0,
                                    record->value22, record->flags, 0);
                    } else {
                        DrawSprite1(image, record->x, record->y, 0, 0, 0, 0, 0,
                                    record->value22, record->flags, record->style);
                    }
                    next_tick = (u32)record->tick + 1;
                    record->tick = (u8)next_tick;
                    tick_for_compare = (u8)next_tick;
                    tick_frame_index = record->frame;
                    tick_frame_base = record->frames;
                    tick_frame_offset = (u32)tick_frame_index * 4;
                    tick_frame_address = tick_frame_offset + (u32)tick_frame_base;
                    duration_row = (const FrameRow *)tick_frame_address;
                    if (tick_for_compare >= duration_row->duration) {
                        record->tick = 0;
                        if (record->mode == 1) {
                            record->frame = (u16)SignedRemainder((s32)record->frame + 1,
                                                                 record->frame_count);
                        } else {
                            register s32 next_frame __asm__("r1") =
                                (s32)record->frame + 1;
                            __asm__ volatile ("" : "+r" (next_frame));
                            if (next_frame < record->frame_count)
                                record->frame = (u16)next_frame;
                        }
                    }
                    break;
                case 2:
                    tuple[0] = 1;
                    tuple[1] = 0;
                    tuple[2] = 0;
                    tuple[3] = record->frame;
                    DrawSprite1(tuple, record->x, record->y, record->extra,
                                0, 0, 0, 0, 0, record->flags, record->style);
                    break;
                case 3:
                    DrawSprite1(record->data, record->x, record->y, 0,
                                0, 0, 0, 0, 0, record->flags, record->style);
                    break;
                case 4:
                    DrawSprite0(record->data, record->x, record->y, 0,
                                0, 0, 0, 0, 0, record->flags, record->style);
                    break;
                case 6:
                    image_index = record->frame;
                    frame_row = record->frames;
                    image_row_r0 = frame_row + image_index;
                    image_index = image_row_r0->image_index;
                    image_offset = (u32)image_index * 4;
                    asset_base_r1 = record->asset;
                    image_offset = *(const u32 *)(asset_base_r1 + image_offset);
                    image = asset_base_r1 + image_offset;
                    DrawSprite1(image, record->x, record->y, 0, 0, 0, 0, 0,
                                record->value22, record->flags, 0);
                    break;
                case 5:
                    DrawSprite1(record->data + ((u32)record->tick * 8),
                                record->x, record->y, 0,
                                0, 0, 0, 0, 0, record->flags, record->style);
                    record->mode = (u16)(record->mode + 1);
                    if (record->mode >= record->frame) {
                        record->mode = 0;
                        record->tick = (u8)(record->tick + 1);
                        if (record->tick >= record->frame_count)
                            record->tick = 0;
                    }
                    break;
                }
            }
        }
        index = index + 1;
        record++;
    }

    if (*task_context == 0) {
        root = *(u8 **)0x03002810;
        view = *(u8 **)(root + 4);
        UpdateCursor(*(AnimationRecord * volatile *)0x03000E34, 2, 212, view[24]);
        root = *(u8 **)0x03002810;
        view = *(u8 **)(root + 4);
        if ((view[0] & 64) != 0) {
            signed_value = (s8)view[25];
            if (signed_value <= 23)
                view[25] = (u8)(view[25] + 2);
        } else {
            signed_value = (s8)view[25];
            if (signed_value > 0)
                view[25] = (u8)(view[25] - 2);
        }
        root = *(u8 **)0x03002810;
        view = *(u8 **)(root + 4);
        UpdateCursor(*(AnimationRecord * volatile *)0x03000E34, 1, 4, view[25]);
        scene_value = 0x119;
        __asm__ volatile ("" : "+r" (scene_value));
        scene_value_address = data_030009E0 + scene_value;
        scene_value = 0;
        scene_value = scene_value_address[scene_value];
        scene_value = scene_value * 8 + 1;
        DrawSprite0((const void *)0x083919B0, 156, (u32)scene_value,
                    0, 0, 0, 0, 0, 0, 0, 0);
        scene_value = 0;
        scene_value = scene_value_address[scene_value];
        scene_value = scene_value * 8 + 1;
        DrawSprite0((const void *)0x083919BE, 224, (u32)scene_value,
                    0, 0, 0, 0, 0, 0, 0, 0);
    }

    root_slot = (u8 * volatile *)0x03002810;
    root = *root_slot;
    flag_offset = 0xF21;
    __asm__ volatile ("" : : "r" (flag_offset));
    flags = root[flag_offset];
    saved_root_slot = root_slot;
    if ((flags & 1) != 0 && (flags & 16) == 0) {
        coordinate = root + 0xEDC + ((u32)root[0xF1F] * 4);
        if ((flags & 128) != 0) {
            displacement = (s8)((const s8 *)0x08393D02)[root[0xF1D]];
            DrawSprite1((const void *)0x083919CE, coordinate[0], coordinate[1], 0,
                        0, 0, 0, 0, (u32)displacement, 0, 0);
            root = *saved_root_slot;
            flags = root[flag_offset];
            if ((flags & 2) != 0) {
                root[0xF1D] = (u8)(root[0xF1D] + 1);
                root[0xF1D] = (u8)CursorRemainder(root[0xF1D], 40);
            } else {
                root[0xF1D] = 0;
            }
        } else {
            displacement = (s8)((const s8 *)0x08393CA2)[root[0xF1D]];
            if ((flags & 8) != 0)
                x = (s32)coordinate[0] + displacement;
            else
                x = (s32)coordinate[0] - (displacement - 8);
            root = *saved_root_slot;
            flags = root[flag_offset];
            coordinate = root + 0xEDC + ((u32)root[0xF1F] * 4);
            y = coordinate[1];
            flags = (u8)(1 & ~((u8)flags >> 3));
            DrawSprite0((const void *)0x083919C6, (u32)x, (u32)y, 0,
                        0, 0, flags, 0, 0, 0, 0);
            root = *saved_root_slot;
            flags = root[flag_offset];
            if ((flags & 2) != 0) {
                root[0xF1D] = (u8)(root[0xF1D] + 1);
                root[0xF1D] = (u8)CursorRemainder(root[0xF1D], 48);
            } else {
                root[0xF1D] = 24;
            }
        }
    }
}
