/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/08006878.c
 * Original SHA-256: 9e159536f63c3c6e7bcfc298c56b1e1cddfadf133c5d99888ef22c975aacabe6
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
/* 0x08006878: 52 bytes, including the scheduler callback literal. */
#include "abi/upstream/shubshub/ffta.h"

typedef struct TransferEntry {
    u8 unknown_00[10];
    u8 kind;
    u8 value;
} TransferEntry;

typedef struct TransferEvent {
    u16 state;
    u8 unknown_02[2];
    const TransferEntry *entries;
    u8 unknown_08[12];
    u16 count;
    u8 unknown_16[6];
} TransferEvent;

typedef struct TransferPayload TransferPayload;
typedef u32 (*TaskCallback)(void *task, void *descriptor, void *payload);

u32 func_08005EF8(void *task, TransferEvent *event, TransferPayload *payload);
void *func_08005B6C(TaskCallback callback, u16 payload_size,
                  void *descriptor, void *parent);

void *func_08006878(const TransferEntry *entries, u16 count, void *parent)
{
    u16 entry_bytes = count * sizeof(TransferEntry);
    TransferEvent descriptor;

    descriptor.entries = entries;
    descriptor.count = count;
    return func_08005B6C((TaskCallback)func_08005EF8,
                         entry_bytes + 0x40,
                         &descriptor, parent);
}
