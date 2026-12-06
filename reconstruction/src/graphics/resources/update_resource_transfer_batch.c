/* Source reuse: shubshub/fftadecomp aac1e1343862fc1cfc96148120ca2c6e1336334b, Parked/080D791C/080D791C.c.
 * No independent-authorship claim or additional license grant; original notices retained. */
#include "ffta/types.h"

enum {
    GRAPHICS_BATCH_INITIALIZE = 0,
    GRAPHICS_BATCH_NOOP_EVENT = 1,
    GRAPHICS_BATCH_COMPLETE = 2,
    GRAPHICS_BATCH_PREPARE_ENTRY = 0x100,
    GRAPHICS_BATCH_PREPARE_OUTPUT = 0x101,
    GRAPHICS_BATCH_SUBMIT = 0x102,
    GRAPHICS_BATCH_SCHEDULE_RELEASE = 0x103,
    GRAPHICS_BATCH_WAIT_AND_RELEASE = 0x104,
    GRAPHICS_TRANSFER_CLEAR_OUTPUT = 1,
    GRAPHICS_TRANSFER_CLEAR_TILE_PAIR = 0x03FF03FF,
    GRAPHICS_TRANSFER_PATTERN_WITH_MODE = 4,
    GRAPHICS_TRANSFER_PATTERN = 5,
    GRAPHICS_TRANSFER_SCRATCH_BYTES = 0x3000,
    GRAPHICS_TRANSFER_OUTPUT_BYTES = 0x4000,
    GRAPHICS_TRANSFER_FILL_CONTROL = 0x01001000,
};

struct Task;
struct Scheduler;

struct GraphicsTransferEntry {
    u8 kind;
    u8 flags;
    u16 size;
    const void *resource;
    const void *destination;
};

struct GraphicsTransferRequest {
    u16 state;
    u8 unknown_02[2];
    const struct GraphicsTransferEntry *data;
    u8 unknown_08[12];
    u16 entry_count;
    u8 unknown_16[6];
};

struct GraphicsTransferWork {
    const struct GraphicsTransferEntry *entries;
    u16 release_delay;
    u8 entry_count;
    u8 index;
    u8 unknown_08[16];
    const void *source;
    void *destination;
    void *scratch_buffer;
    void *output_buffer;
};

extern struct Scheduler *GraphicsTransferScheduler __asm__("data_0200F430");
extern void *AllocateSchedulerTransferScratch(struct Scheduler *scheduler, u32 size) __asm__("func_08005B00");
extern void FreeSchedulerTransferScratch(struct Scheduler *scheduler, void *allocation) __asm__("func_08005B0C");
extern void *AllocateGraphicsTransferOutput(u32 size) __asm__("func_0800A654");
extern void FreeGraphicsTransferOutput(void *allocation) __asm__("func_0800A668");
extern void BiosCpuFastSet(const void *source, void *destination, u32 control) __asm__("func_08141868");
extern u8 DecodeGraphicsTransferSource(struct GraphicsTransferWork *effect) __asm__("func_080D758C");
extern u8 PrepareGraphicsTransferOutput(struct GraphicsTransferWork *effect) __asm__("func_080D7798");
extern u8 SubmitGraphicsTransferEntryChunk(struct GraphicsTransferWork *effect) __asm__("func_080D7864");

/* Three actual four-byte BIOS source subobjects occupy the complete 12-byte local bank. */
typedef struct {
    u32 word_03ff;
    u32 word_ffff;
    u32 word_zero;
} FillSources;
typedef char FillSourcesMustBe12[(sizeof(FillSources) == 12) ? 1 : -1];

/* Complete target 0x080D791C..0x080D7A70, 340 bytes. */
int UpdateGraphicsResourceTransferBatch(struct Task *task, struct GraphicsTransferRequest *request, struct GraphicsTransferWork *effect) __asm__("func_080D791C");

int UpdateGraphicsResourceTransferBatch(struct Task *task, struct GraphicsTransferRequest *request, struct GraphicsTransferWork *effect)
{
    FillSources fill_sources;

    switch (request->state) {
    case GRAPHICS_BATCH_INITIALIZE:
        effect->entries = request->data;
        effect->entry_count = request->entry_count;
        effect->scratch_buffer = AllocateSchedulerTransferScratch(GraphicsTransferScheduler, GRAPHICS_TRANSFER_SCRATCH_BYTES);
        effect->output_buffer = AllocateGraphicsTransferOutput(GRAPHICS_TRANSFER_OUTPUT_BYTES);
        break;
    case GRAPHICS_BATCH_NOOP_EVENT:
        break;
    case GRAPHICS_BATCH_PREPARE_ENTRY: {
        u8 index;
        const struct GraphicsTransferEntry *entries;
        const struct GraphicsTransferEntry *entry;

        effect->source = 0;
        index = effect->index;
        entries = effect->entries;
        entry = (const struct GraphicsTransferEntry *)(index * sizeof(*entries) + (u32)entries);
        if (entry->flags & GRAPHICS_TRANSFER_CLEAR_OUTPUT) {
            switch (entry->kind) {
            case GRAPHICS_TRANSFER_PATTERN_WITH_MODE: {
                fill_sources.word_03ff = GRAPHICS_TRANSFER_CLEAR_TILE_PAIR;
                BiosCpuFastSet(&fill_sources.word_03ff, effect->output_buffer, GRAPHICS_TRANSFER_FILL_CONTROL);
                break;
            }
            case GRAPHICS_TRANSFER_PATTERN: {
                fill_sources.word_ffff = 0xFFFFFFFF;
                BiosCpuFastSet(&fill_sources.word_ffff, effect->output_buffer, GRAPHICS_TRANSFER_FILL_CONTROL);
                break;
            }
            default: {
                fill_sources.word_zero = 0;
                BiosCpuFastSet(&fill_sources.word_zero, effect->output_buffer, GRAPHICS_TRANSFER_FILL_CONTROL);
                break;
            }
            }
        }
        request->state = GRAPHICS_BATCH_PREPARE_OUTPUT;
        if (DecodeGraphicsTransferSource(effect))
            break;
        /* Fall through to setup and transfer when ready. */
    }
    case GRAPHICS_BATCH_PREPARE_OUTPUT:
        if (!PrepareGraphicsTransferOutput(effect))
            break;
        request->state = GRAPHICS_BATCH_SUBMIT;
        /* fall through */
    case GRAPHICS_BATCH_SUBMIT:
        if (!SubmitGraphicsTransferEntryChunk(effect))
            break;
        if (++effect->index == effect->entry_count)
            request->state = GRAPHICS_BATCH_SCHEDULE_RELEASE;
        else
            request->state = GRAPHICS_BATCH_PREPARE_ENTRY;
        break;
    case GRAPHICS_BATCH_SCHEDULE_RELEASE:
        effect->release_delay = 1;
        ++request->state;
        break;
    case GRAPHICS_BATCH_WAIT_AND_RELEASE:
        if (--effect->release_delay == 0) {
            FreeSchedulerTransferScratch(GraphicsTransferScheduler, effect->scratch_buffer);
            effect->scratch_buffer = 0;
            FreeGraphicsTransferOutput(effect->output_buffer);
            effect->output_buffer = 0;
            request->state = GRAPHICS_BATCH_COMPLETE;
        }
        break;
    }
    return 0;
}
