#include "abi/upstream/shubshub/headers-abf21d825bd8/ffta.h" /* Imported from https://github.com/shubshub/fftadecomp, commit ce9961e68f9b1895829cf0e982d911f5959c1cd2; src/0800CE08.c; SHA256 7504057f4525b7737c7af1c98ecbd07a99a7bfd18788495b16a6394cede2f24e; original notices retained. */

// Target: complete [0x0800CE08, 0x0800CF06), 254 bytes.

enum {
    SCANLINE_COUNT = 160,
    SCANLINE_LAYOUT_ONE_COMPONENT = 0,
    SCANLINE_LAYOUT_TWO_COMPONENTS = 1,
    SCANLINE_LAYOUT_FOUR_COMPONENTS = 2,
};

typedef void (*LineCallback)(void *state, u16 *destination);

typedef struct {
    u16 lines[SCANLINE_COUNT];
} ScanlineComponentTable;

typedef struct {
    LineCallback callbacks[3];
} ScanlineLayoutCallbackTable;

extern const ScanlineLayoutCallbackTable ScanlineLayoutCallbacks __asm__("data_0814980C");
extern const u16 ScanlinePayloadByteCounts[3] __asm__("data_08149818");
extern const u16 ScanlineElementByteCounts[3] __asm__("data_08149806");
extern void *CopyScanlineLayoutBytes(void *destination, const void *source, u32 size) __asm__("func_081443FC");
extern void *CreateBufferedScanlineTransfer(LineCallback callback, u16 payload_bytes,
                           u16 element_size, u16 *destination) __asm__("func_0800C3CC");
extern ScanlineComponentTable *GetScanlineTransferPayload(void *object) __asm__("func_0800C614");

void *CreateUniformScanlineTransfer(u8 mode, u16 value, u16 *destination) __asm__("func_0800CE08");

void *CreateUniformScanlineTransfer(u8 mode, u16 value, u16 *destination)
{
    ScanlineComponentTable *tables[4];
    s32 count = 0;
    ScanlineLayoutCallbackTable callbacks = ScanlineLayoutCallbacks;
    u16 payload_bytes[3];
    u16 element_sizes[3];
    void *object;
    s32 i;
    s32 j;

    CopyScanlineLayoutBytes(payload_bytes, ScanlinePayloadByteCounts, sizeof(payload_bytes));
    CopyScanlineLayoutBytes(element_sizes, ScanlineElementByteCounts, sizeof(element_sizes));
    object = CreateBufferedScanlineTransfer(callbacks.callbacks[mode], payload_bytes[mode],
                           element_sizes[mode], destination);
    switch (mode) {
    case SCANLINE_LAYOUT_ONE_COMPONENT:
        tables[0] = GetScanlineTransferPayload(object);
        count = 1;
        break;
    case SCANLINE_LAYOUT_TWO_COMPONENTS:
        tables[0] = GetScanlineTransferPayload(object);
        tables[1] = tables[0] + 1;
        count = 2;
        break;
    case SCANLINE_LAYOUT_FOUR_COMPONENTS:
        tables[0] = GetScanlineTransferPayload(object);
        tables[1] = tables[0] + 1;
        tables[2] = tables[0] + 2;
        tables[3] = tables[0] + 3;
        count = 4;
        break;
    }
    for (i = 0; i < count; i++)
        for (j = 0; j < SCANLINE_COUNT; j++)
            tables[i]->lines[j] = value;
    return object;
}
