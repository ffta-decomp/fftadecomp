#define ADDRESS_02009148 0x02009148
#define ADDRESS_03000940 0x03000940
#define ADDRESS_03000942 0x03000942
#define ADDRESS_03003860 0x03003860

typedef unsigned char u8;
typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;
typedef struct BufferRecord {
    void (*update)(void *parameter, u8 *buffer);
    u32 destination;
    u32 control;
    u16 flags;
    u16 buffer_index;
    u16 parameter_enabled;
    u16 byte_count;
    void *parameter;
    u8 *buffers[2];
} BufferRecord;
typedef struct BufferState {
    BufferRecord *records[4];
    s16 channels[4];
} BufferState;
extern BufferRecord *gBufferedTransferRecords[4];
extern void CopyHalfwords(const void *, void *, u32) asm("RetailCall_0814186c");
extern void CancelChannel(u32) asm("RetailCall_08000d90");
extern int StageTransfer(u32, u32, u32) asm("RetailCall_080009ac");
void UpdateBufferedTransfers(void) asm("CoreFrontier_0000C4B4");
void UpdateBufferedTransfers(void)
{
    BufferState *state;
    BufferRecord **first_table;
    BufferRecord *record;
    u8 *buffer;
    register u8 *selected_buffer asm("r0");
    void *parameter;
    u16 parameter_enabled;
    int i;
    int channel;
    u32 destination;
    i = 0;
    first_table = (BufferRecord **)ADDRESS_02009148;
    for (; i < 4; i++) {
        record = first_table[i];
        if (!record || (record->flags & 2) || !record->update || !(record->flags & 5))
            continue;
        record->flags &= 0xfffe;
        if (record->buffer_index == 0)
            selected_buffer = record->buffers[1];
        else
            selected_buffer = record->buffers[0];
        asm("" : "+r"(selected_buffer));
        buffer = selected_buffer;
        parameter_enabled = record->parameter_enabled;
        parameter = 0;
        if (parameter_enabled)
            parameter = record->parameter;
        record->update(parameter, buffer);
        CopyHalfwords(buffer, buffer + ((u32)record->byte_count << 7) + ((u32)record->byte_count << 5), record->byte_count >> 1);
        record->buffer_index = record->buffer_index == 0;
        first_table = (BufferRecord **)ADDRESS_02009148;
    }
    i = 0;
    state = (BufferState *)ADDRESS_02009148;
    for (; i < 4; i++) {
        u32 channel_offset = (u32)i << 1;
        s16 *channel_slot;
        register u32 channel_base asm("r1");
        asm("" : "+r"(channel_offset));
        channel_base = (u32)&state->channels[0];
        asm("" : "+r"(channel_base));
        channel_slot = (s16 *)(channel_offset + channel_base);
        if (*channel_slot != -1)
            CancelChannel(*channel_slot);
        record = state->records[i];
        if (!record || (record->flags & 2))
            continue;
        buffer = record->buffers[record->buffer_index];
        channel = StageTransfer((u32)(buffer + record->byte_count), record->destination, record->control);
        *channel_slot = channel;
        if ((s16)channel == -1)
            continue;
        destination = record->destination;
        if (destination == 0x04000000)
            *(u16 *)ADDRESS_03000940 = *(u16 *)buffer;
        else if (destination - 0x04000008 <= 75) {
            register u32 shadow_base asm("r3") = ADDRESS_03000942;
            register u32 adjusted_shadow_base asm("r0");
            asm("" : "+r"(shadow_base));
            adjusted_shadow_base = shadow_base - 0x04000008;
            asm("" : "+r"(adjusted_shadow_base));
            shadow_base = destination + adjusted_shadow_base;
            asm("" : "+r"(shadow_base));
            CopyHalfwords(buffer, (void *)shadow_base, record->byte_count >> 1);
        }
        else if (destination - 0x05000000 <= 0x3ff)
            *(u16 *)ADDRESS_03003860 = *(u16 *)buffer;
    }
}
