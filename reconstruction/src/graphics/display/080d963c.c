#include "ffta/types.h"

enum {
    AFFINE_SCANLINE_COUNT = 160,
    AFFINE_SCANLINE_SOURCE_BYTES = 3200,
    AFFINE_SCANLINE_DESTINATION_STRIDE = 16,
    AFFINE_SCANLINE_SOURCE_HALFWORDS = 10,
    AFFINE_SCANLINE_SECOND_FIELD_STEP = 256,
    SCANLINE_COMMAND_INITIALIZE = 0,
    SCANLINE_COMMAND_RELEASE = 1,
    SCANLINE_COMMAND_SUSPEND = 0x100,
    SCANLINE_COMMAND_SUSPEND_FINISH = 0x101,
    SCANLINE_COMMAND_IDLE = 2,
};

typedef struct ScanlineTask ScanlineTask;
typedef void (*ScanlineTransfer)(const void *buffer, volatile void *target);

struct TransferConfiguration {
    u32 first;
    u32 second;
    u16 values[5];
};

struct TransferRequest {
    u16 phase;
    u16 reserved02;
    const struct TransferConfiguration *configuration;
    u32 reserved08[3];
    s16 channel;
};

struct TransferWork {
    u8 ready;
    u8 reserved[3];
    ScanlineTask *transfer;
};

struct TransferTargets {
    volatile void *entries[2];
};

#include "abi/symbolized/080d963c.h"

extern ScanlineTask *CreateBufferedScanlineTransfer(ScanlineTransfer callback, u16 bytes,
                                       u16 transfer_size, volatile void *target) __asm__("RetailCall_0800c3cc");
extern struct TransferConfiguration *GetScanlineTransferPayload(ScanlineTask *transfer) __asm__("RetailCall_0800c614");
extern void CpuSetScanlineSource(const void *source, void *destination, u32 control) __asm__("RetailCall_0814186c");
extern void ReleaseBufferedScanlineTransfer(ScanlineTask *transfer) __asm__("RetailCall_0800c668");
extern void SuspendBufferedScanlineTransfer(ScanlineTask *transfer) __asm__("RetailCall_0800c6c0");

extern void TransformAffineScanlineSources(const void *buffer, volatile void *target)
    __asm__("func_080D9BC0");

int UpdateAffineScanlineCommand(void *unused, struct TransferRequest *request,
                                struct TransferWork *work) __asm__("RemainingBand43_000D963C");

int UpdateAffineScanlineCommand(void *unused, struct TransferRequest *request,
                                struct TransferWork *work)
{
    switch (request->phase) {
    case SCANLINE_COMMAND_INITIALIZE: {
        struct TransferConfiguration configuration;
        struct TransferTargets targets;
        struct TransferConfiguration *row;
        ScanlineTask *transfer;
        u16 line;

        targets = data_08149B24;
        transfer = CreateBufferedScanlineTransfer(TransformAffineScanlineSources,
                                      AFFINE_SCANLINE_SOURCE_BYTES,
                                      AFFINE_SCANLINE_DESTINATION_STRIDE,
                                      targets.entries[request->channel - 2]);
        work->transfer = transfer;
        row = GetScanlineTransferPayload(transfer);
        CpuSetScanlineSource(request->configuration, &configuration, AFFINE_SCANLINE_SOURCE_HALFWORDS);
        line = 0;
        do {
            CpuSetScanlineSource(&configuration, row, AFFINE_SCANLINE_SOURCE_HALFWORDS);
            configuration.second += AFFINE_SCANLINE_SECOND_FIELD_STEP;
            ++row;
            ++line;
        } while (line <= AFFINE_SCANLINE_COUNT - 1);
        break;
    }
    case SCANLINE_COMMAND_RELEASE:
        ReleaseBufferedScanlineTransfer(work->transfer);
        break;
    case SCANLINE_COMMAND_SUSPEND:
        if (work->ready) {
            SuspendBufferedScanlineTransfer(work->transfer);
            ++request->phase;
        }
        break;
    case SCANLINE_COMMAND_SUSPEND_FINISH:
        request->phase = SCANLINE_COMMAND_IDLE;
        break;
    }
    return 0;
}
