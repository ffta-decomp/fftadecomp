#include "abi/upstream/shubshub/ffta.h"

typedef struct DisplayLayerRecord {
    u32 binding0;
    u32 binding4;
    u32 binding8;
    u8 width;
    u8 height;
    u8 unknown_14[2];
    u32 source;
    u32 destination;
} DisplayLayerRecord;

/* Four byte-wide members of the IRQ-consumed LCD shadow at +0x4A.
 * Full-width bitfields preserve the native read before every byte store.
 * The retained ASM also accesses BLDY high as a bitfield; do not globally
 * change the upstream control_flags.h declaration from this local evidence. */
typedef struct DisplayShadowPrefix {
    u16 display;
    u8 unaccessed_registers[0x48];
    volatile u8 alpha_low : 8;
    volatile u8 alpha_high : 8;
    volatile u8 brightness_low : 8;
    volatile u8 brightness_high : 8;
} DisplayShadowPrefix;

typedef void (*BufferCopier)(void *destination, const void *source, u32 size);

extern void CoreFrontier_0001E458(u8 layer, u8 format, u8 mode, u16 x, u16 y,
                                  u32 source, u32 destination);
extern void BiosCpuSet(const void *source, void *destination, u32 control);
extern void *func_0804CA8C(void);
extern void QueueDmaFixedSource16(void *request, u16 source,
                                  u32 destination, u16 count);
extern const u8 *func_080CBA3C(u8 index);
extern const u8 *CoreFrontier_000CBA84(u8 index);
extern void func_08148318(const u16 *source, u16 *destination,
                          u16 count, u8 amount);
extern BufferCopier data_0836D4BC[];
extern u8 data_03000942[];
extern u16 data_03003860[];
extern DisplayLayerRecord data_03000E60;
extern DisplayLayerRecord data_03000E80;
extern DisplayLayerRecord data_030008B0;
extern DisplayLayerRecord data_03000990;
extern const u8 data_0841B280[];
extern const u8 data_0841BD60[];
extern const u8 data_0841A780[];
/* Native root02000000 + field offset2FC2, unrelated bytes not accessed. */
typedef struct __attribute__((packed)) SceneStatePrefix {
    u8 unaccessed_state[0x2FC2];
    u8 mode : 2;
    u8 remaining : 6;
} SceneStatePrefix;
extern const SceneStatePrefix data_02000000;

void CoreRegion_0004D9D0(void)
{
    u8 *register_base;
    DisplayShadowPrefix *control;
    DisplayLayerRecord *layer0;
    DisplayLayerRecord *layer1;
    DisplayLayerRecord *layer2;
    DisplayLayerRecord *layer3;
    /* SDK CpuFill16 source objects, with distinct native SP12/14/16/18 slots. */
    volatile u16 fill_pattern;
    volatile u16 zero0;
    volatile u16 zero1;
    volatile u16 zero2;
    void *request;
    const u8 *palette;

    CoreFrontier_0001E458(0, 2, 1, 0, 0, 0x06000000,
                          0x06005000);
    CoreFrontier_0001E458(1, 2, 2, 0, 0, 0x06008000,
                          0x06006000);
    CoreFrontier_0001E458(2, 0, 0, 0, 0, 0x06008000,
                          0x06007000);
    CoreFrontier_0001E458(3, 0, 0, 0, 0, 0x06008000,
                          0x06007800);

    layer0 = &data_03000E60;
    register_base = data_03000942;
    layer0->binding0 = (u32)(register_base + 0);
    layer0->binding4 = (u32)(register_base + 8);
    layer0->binding8 = (u32)(register_base + 10);
    layer1 = &data_03000E80;
    layer1->binding0 = (u32)(register_base + 2);
    layer1->binding4 = (u32)(register_base + 12);
    layer1->binding8 = (u32)(register_base + 14);
    layer2 = &data_030008B0;
    layer2->binding0 = (u32)(register_base + 4);
    layer2->binding4 = (u32)(register_base + 16);
    layer2->binding8 = (u32)(register_base + 18);
    layer3 = &data_03000990;
    layer3->binding0 = (u32)(register_base + 6);
    layer3->binding4 = (u32)(register_base + 20);
    layer3->binding8 = (u32)(register_base + 22);

    control = (DisplayShadowPrefix *)(register_base - 2);
    control->alpha_high = 0;
    control->alpha_low = control->alpha_high;
    control->brightness_high = 0;
    control->brightness_low = control->brightness_high;
    control->display = 0x0840;

    fill_pattern = 0x1111;
    BiosCpuSet((const void *)&fill_pattern,
               (void *)(layer3->source + 0x7FE0), 0x01000010);
    request = func_0804CA8C();
    QueueDmaFixedSource16(request, 0xC3FF, layer3->destination,
                          (u32)layer3->width * (u32)layer3->height);

    zero0 = 0;
    BiosCpuSet((const void *)&zero0, (void *)layer0->destination,
               0x01000000 | ((u32)layer0->width * (u32)layer0->height));
    zero1 = 0;
    BiosCpuSet((const void *)&zero1, (void *)layer1->destination,
               0x01000000 | ((u32)layer1->width * (u32)layer1->height));
    zero2 = 0;
    BiosCpuSet((const void *)&zero2, (void *)layer2->destination,
               0x01000000 | ((u32)layer2->width * (u32)layer2->height));

    data_0836D4BC[0](data_03003860 + 256, func_080CBA3C(0), 512);
    data_0836D4BC[0](data_03003860, CoreFrontier_000CBA84(0), 512);

    switch (data_02000000.mode) {
    case 2:
        palette = data_0841B280;
        break;
    case 1:
        palette = data_0841BD60;
        break;
    case 0:
    default:
        palette = data_0841A780;
        break;
    }

    data_0836D4BC[0](data_03003860, palette, 160);
    data_03003860[0] = 0;
    func_08148318(data_03003860 + 208,
                  data_03003860 + 96, 48, 6);
}
