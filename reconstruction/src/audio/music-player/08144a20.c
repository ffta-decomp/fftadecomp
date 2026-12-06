#include "ffta/types.h"

typedef struct { u32 words[3]; } AudioDispatchRecord;
typedef struct { u8 unknown00[48]; const AudioDispatchRecord *records; } AudioDispatchContext;
typedef struct {
    u8 unknown00[36];
    u32 selected[3];
    u8 unknown30[16];
    const u8 *stream;
} AudioDispatchChannel;

void SelectAudioDispatchRecord(AudioDispatchContext *, AudioDispatchChannel *) asm("CoreLibrary42_00144A20");


__attribute__((naked))
void SelectAudioDispatchRecord(AudioDispatchContext *incoming_context, AudioDispatchChannel *incoming_channel)
{
    register AudioDispatchContext *context asm("r0") = incoming_context;
    register AudioDispatchChannel *channel asm("r1") = incoming_channel;
    register const u8 *cursor asm("r2");
    register u32 value asm("r3");
    register void *return_address asm("ip");
    register u32 record_offset asm("r2");
    register const AudioDispatchRecord *record_base asm("r3");

    /* This dispatch ABI carries the caller return in IP across custom helpers. */
    asm volatile ("mov %0, lr" : "=r" (return_address));
    cursor = channel->stream;
    value = *cursor;
    cursor++;
    channel->stream = cursor;
    /* Cursor lifetime ends at the stream update. Native next reuses R2
       for the 12-byte index before reading the table base into R3. */
    record_offset = value * sizeof(AudioDispatchRecord);
    asm ("" : "+r" (record_offset));
    record_base = context->records;
    asm ("" : "+r" (record_base), "+r" (record_offset));
    cursor = (const u8 *)(record_offset + (u32)record_base);
    value = ((const AudioDispatchRecord *)cursor)->words[0];
    /* Helper validates cursor, preserves R0/R1/R2/IP and returns value in R3. */
    asm volatile ("bl RetailCall_08144946" : "+r" (context), "+r" (channel), "+r" (cursor), "+r" (value), "+r" (return_address) : : "lr", "cc", "memory");
    channel->selected[0] = value;
    value = ((const AudioDispatchRecord *)cursor)->words[1];
    asm volatile ("bl RetailCall_08144946" : "+r" (context), "+r" (channel), "+r" (cursor), "+r" (value), "+r" (return_address) : : "lr", "cc", "memory");
    channel->selected[1] = value;
    value = ((const AudioDispatchRecord *)cursor)->words[2];
    asm volatile ("bl RetailCall_08144946" : "+r" (context), "+r" (channel), "+r" (cursor), "+r" (value), "+r" (return_address) : : "lr", "cc", "memory");
    channel->selected[2] = value;
    asm volatile ("bx %0" : : "r" (return_address), "r" (context), "r" (channel), "r" (cursor), "r" (value) : "memory");
}
