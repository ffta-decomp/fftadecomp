#include "graphics/dma.h" /* Imported from https://github.com/shubshub/fftadecomp, commit a36df49823c136dff16ff4dca748caa6d83a113d; src/0800620C.c; SHA256 900bde9898cdb66d9974c287ec4a807b8de0491dcb79c778050393c9a7f27b1d; original notices retained. */

/* Target: complete [0x0800620C, 0x0800664A), 1086 bytes, 522 instructions,
 * including the literal words at 0x08006270, 0x080062F4, 0x0800644C-0x08006454
 * and 0x080065C4 (data_0836D498, g_callbacks_0836D4B8).
 * f0b557464e464546e0b487b0894690460988012928d0012902dc002905d0f3e0
 * 8020400081422ad0eee048464568808a414608800004002400280ed021014246
 * 50184919303010223ef1d2f8601c0004040c43461b889c42f0d302484546a881
 * e881d1e0ff03000041468868002800d1cae0fff75ffc002042469060c4e04346
 * 58881d88a84201d30220bbe0424650880001303015182a7b3021114089080320
 * 10400f181049b800401841884346988888420ed099809868002804d0fff73afc
 * 00204146886042469088fff727fc43469860287b30210140002907d0102916d0
 * 4646103621e0000098d4360841468888410843469a68464610364346d8891080
 * 0232481e0004010c0029f6d10de0404681888268464610364346d88910700132
 * 481e0004010c0029f6d12c7bc0202040402822d130202040002802d0102810d0
 * 59e04146888842088b68287869780902014319800233501e0004020c002af4d1
 * 49e0424691889268287810700132481e0004010c0029f7d13de003aaa979e879
 * 03020b43d38030202040102805d1111c80221202101c0343cb8003a928790871
 * 687948712978687800020843a97809040143e87800060843039005ac03a8c188
 * 802000020840e0801d49b80040180178217140786071434698680590697ba87b
 * ea7b120202439b894546e8890090019403a8fff7e1fd13480268301c04213bf1
 * 1fff1148494608804a4611880e48814200d00be100239a464546688800013030
 * 2f18397b302008400006030e800e03220a408518002b09d0102b00d1bee0eae0
 * 98d43608b8d436080101000000230024012a18d0012a02dc002a05d096e0022a
 * 2cd0032a43d091e040468468397a787a00020843b97a09040143f87a03060b43
 * 01218a4682e04246108a002802d0012803d07be043469c6839e041468868041c
 * 4034397a787a00020843b97a09040143f87a000608438022120114e04146088a
 * 002822d0012861d143469868802212018418397a787a00020843b97a09040143
 * f87a000608438318012082464ee04146088a012816d0012802dc002805d045e0
 * 022821d003282fd040e042469468397a787a00020843b97a09040143f87a0306
 * 0b4333e043469868041c4034397a787a00020843b97a09040143f87a00060843
 * 80210901431821e042469068802252018418397a787a00020843b97a09040143
 * f87a0006084310e043469868822149014418397a787a00020843b97a09040143
 * f87a00060843c022520183184146088a013008824046143020210091064aa900
 * 891809784900019140210291211c1a1c2023faf7f5fa2ee098d4360842469088
 * 118a401a0004000c031c80210901884200d90b1c1b041d0c4046068a81688919
 * 3a7a787a00021043bc7a24040443fa7a120622439219404614305b0cfaf746fa
 * 4146088a2d180d822d042d0c8a88954201d301239a465546002d07d041464888
 * 01304880802040004a461080002007b038bc9846a146aa46f0bc02bc0847
 */
enum {
    TILE_BATCH_INITIALIZE = 0,
    TILE_BATCH_RELEASE = 1,
    TILE_BATCH_COMPLETE = 2,
    TILE_BATCH_PREPARE = 0x100,
    TILE_BATCH_QUEUE = 0x101,
    TILE_BATCH_SCREEN_SIZE_MASK = 3,
    TILE_BATCH_FORMAT_MASK = 0x30,
    TILE_BATCH_TEXT_MAP = 0,
    TILE_BATCH_AFFINE_MAP = 0x10,
    TILE_BATCH_FILL_MASK = 0xC0,
    TILE_BATCH_FILL = 0x40,
    TILE_DESCRIPTOR_BYTE_ENTRIES = 0x8000,
    TEXT_MAP_TILE_INDEX_MASK = 0x3FF,
    TEXT_MAP_BLOCK_BYTES = 0x800,
    TEXT_MAP_BLOCK_ROW_BYTES = 0x40,
    TEXT_MAP_TWO_BLOCK_BYTES = 0x1000,
    TEXT_MAP_BOTTOM_RIGHT_SOURCE = 0x1040,
    TEXT_MAP_THREE_BLOCK_BYTES = 0x1800,
    TEXT_MAP_BLOCK_ROW_TILES = 0x20,
    TEXT_MAP_BLOCK_ROWS = 0x20,
    AFFINE_MAP_DMA_CHUNK_BYTES = 0x800,
};

/* The packed descriptor of func_08005FC4 (src/08005FC4.c).  The two locals
 * below are word-aligned stack objects, so their members are stored whole
 * (strh/str at 0x08006390-0x080063E6); the entry copies of the same members
 * are read a byte at a time. */
typedef struct __attribute__((packed)) TileDescriptor {
    void *data;
    u8 width;
    u8 height;
    u16 flags;
} TileDescriptor;

/* One 16-byte record, copied into the payload by struct assignment (memcpy at
 * 0x08006254), as func_08005EF8 (src/08005EF8.c) copies its 12-byte ones.
 * kind: bits 0-1 screen size, bits 4-5 map type (0x00 text, 0x10 affine),
 * bits 6-7 0x40 for a plain fill whose value takes the place of the image. */
typedef struct __attribute__((packed)) TileEntry {
    union {
        TileDescriptor source;
        u16 fill;
    } image;
    u32 destination;
    u8 kind;
    u8 palette;
    u16 tile_offset;
} TileEntry;

/* Map width, height (tiles) and byte size per (type, screen size). */
typedef struct TileShape {
    u8 width;
    u8 height;
    u16 size;
} TileShape;

typedef struct TransferProgress {
    u16 consumed;
    u8 unknown_02[2];
} TransferProgress;

typedef struct TileMapTransferPayload {
    u16 count;
    u16 current;
    u16 size;
    u8 unknown_06[2];
    u8 *buffer;
    u16 transparent;
    u16 fill;
    TransferProgress progress;
    struct DmaRequest request;
    TileEntry entries[0];
} TileMapTransferPayload;

typedef struct TileMapTransferEvent {
    u16 state;
    u8 unknown_02[2];
    const TileEntry *entries;
    u8 unknown_08[12];
    u16 count;
} TileMapTransferEvent;

typedef void (*BufferInitializer)(void *destination, u32 size);

extern BufferInitializer const TileMapBufferInitializers[] __asm__("g_callbacks_0836D4B8");
extern const TileShape TileMapShapes[] __asm__("data_0836D498");

void *AllocateBoundPoolBuffer(u32 byte_count)
    __asm__("func_08005B28");
void FreeCurrentTaskGroupAllocation(void *object)
    __asm__("func_08005B40");
void CopyTileMatrix(const TileDescriptor *source, u8 palette, u16 tile_offset,
                   u16 transparent, u16 fill, const TileDescriptor *destination)
    __asm__("func_08005FC4");
void QueueDmaSequence16(struct DmaRequest *entry, u32 first, u32 second,
                   u16 count, u16 field_10, u16 field_12, u16 field_14)
    __asm__("func_08000BAC");
void QueueDmaCopy16(struct DmaRequest *entry, u32 source, u32 destination, u16 count)
    __asm__("func_08000A98");

u32 UpdateTileMapTransferBatch(void *task, TileMapTransferEvent *event, TileMapTransferPayload *payload) __asm__("func_0800620C");

u32 UpdateTileMapTransferBatch(void *task, TileMapTransferEvent *event, TileMapTransferPayload *payload)
{
    switch (event->state) {
    case TILE_BATCH_INITIALIZE:
    {
        const TileEntry *entries = event->entries;
        u16 index;

        payload->count = event->count;
        for (index = 0; index < payload->count; index++)
            payload->entries[index] = entries[index];
        payload->transparent = TEXT_MAP_TILE_INDEX_MASK;
        payload->fill = TEXT_MAP_TILE_INDEX_MASK;
        break;
    }
    case TILE_BATCH_RELEASE:
        if (payload->buffer != 0) {
            FreeCurrentTaskGroupAllocation(payload->buffer);
            payload->buffer = 0;
        }
        break;
    case TILE_BATCH_PREPARE:
        if (payload->current >= payload->count) {
            event->state = TILE_BATCH_COMPLETE;
        } else {
            TileEntry *entry = &payload->entries[payload->current];
            u32 shape = ((entry->kind & TILE_BATCH_FORMAT_MASK) >> 2) + (entry->kind & TILE_BATCH_SCREEN_SIZE_MASK);

            if (payload->size != TileMapShapes[shape].size) {
                payload->size = TileMapShapes[shape].size;
                if (payload->buffer != 0) {
                    FreeCurrentTaskGroupAllocation(payload->buffer);
                    payload->buffer = 0;
                }
                payload->buffer = AllocateBoundPoolBuffer(payload->size);
            }
            switch (entry->kind & TILE_BATCH_FORMAT_MASK) {
            case TILE_BATCH_TEXT_MAP:
            {
                u16 count = payload->size >> 1;
                u16 *output = (u16 *)payload->buffer;

                do {
                    *output++ = payload->fill;
                } while (--count != 0);
                break;
            }
            case TILE_BATCH_AFFINE_MAP:
            {
                u16 count = payload->size;
                u8 *output = payload->buffer;

                do {
                    *output++ = payload->fill;
                } while (--count != 0);
                break;
            }
            }
            if ((entry->kind & TILE_BATCH_FILL_MASK) == TILE_BATCH_FILL) {
                switch (entry->kind & TILE_BATCH_FORMAT_MASK) {
                case TILE_BATCH_TEXT_MAP:
                {
                    u16 count = payload->size >> 1;
                    u16 *output = (u16 *)payload->buffer;

                    do {
                        *output++ = entry->image.fill;
                    } while (--count != 0);
                    break;
                }
                case TILE_BATCH_AFFINE_MAP:
                {
                    u16 count = payload->size;
                    u8 *output = payload->buffer;

                    do {
                        *output++ = entry->image.fill;
                    } while (--count != 0);
                    break;
                }
                }
            } else {
                TileDescriptor source;
                TileDescriptor destination;

                source.flags = entry->image.source.flags;
                if ((entry->kind & TILE_BATCH_FORMAT_MASK) == TILE_BATCH_AFFINE_MAP)
                    source.flags |= TILE_DESCRIPTOR_BYTE_ENTRIES;
                source.width = entry->image.source.width;
                source.height = entry->image.source.height;
                source.data = entry->image.source.data;
                destination.flags = source.flags & TILE_DESCRIPTOR_BYTE_ENTRIES;
                destination.width = TileMapShapes[shape].width;
                destination.height = TileMapShapes[shape].height;
                destination.data = payload->buffer;
                CopyTileMatrix(&source, entry->palette, entry->tile_offset,
                              payload->transparent, payload->fill, &destination);
            }
            TileMapBufferInitializers[0](&payload->progress, sizeof(payload->progress));
            event->state = TILE_BATCH_QUEUE;
        }
        break;
    }

    if (event->state == TILE_BATCH_QUEUE) {
        u8 done = 0;
        TileEntry *entry = &payload->entries[payload->current];
        u8 mode = entry->kind & TILE_BATCH_FORMAT_MASK;
        u32 shape = (mode >> 2) + (entry->kind & TILE_BATCH_SCREEN_SIZE_MASK);

        switch (mode) {
        case TILE_BATCH_TEXT_MAP:
        {
            u32 destination = 0;
            u8 *source = 0;

            switch (entry->kind & TILE_BATCH_SCREEN_SIZE_MASK) {
            case 0:
                source = payload->buffer;
                destination = entry->destination;
                done = 1;
                break;
            case 1:
                switch (payload->progress.consumed) {
                case 0:
                    source = payload->buffer;
                    destination = entry->destination;
                    break;
                case 1:
                    source = payload->buffer + TEXT_MAP_BLOCK_ROW_BYTES;
                    destination = entry->destination + TEXT_MAP_BLOCK_BYTES;
                    done = 1;
                    break;
                }
                break;
            case 2:
                switch (payload->progress.consumed) {
                case 0:
                    source = payload->buffer;
                    destination = entry->destination;
                    break;
                case 1:
                    source = payload->buffer + TEXT_MAP_BLOCK_BYTES;
                    destination = entry->destination + TEXT_MAP_BLOCK_BYTES;
                    done = 1;
                    break;
                }
                break;
            case 3:
                switch (payload->progress.consumed) {
                case 0:
                    source = payload->buffer;
                    destination = entry->destination;
                    break;
                case 1:
                    source = payload->buffer + TEXT_MAP_BLOCK_ROW_BYTES;
                    destination = entry->destination + TEXT_MAP_BLOCK_BYTES;
                    break;
                case 2:
                    source = payload->buffer + TEXT_MAP_TWO_BLOCK_BYTES;
                    destination = entry->destination + TEXT_MAP_TWO_BLOCK_BYTES;
                    break;
                case 3:
                    /* BUG: no done = 1 (0x08006574-0x08006596), so a 64x64
                     * text map never completes: from progress 4 on the
                     * default arm queues source 0 and destination 0.  Not
                     * reachable in this ROM: the only spawner, func_080068D4,
                     * has no caller and no pointer to it.  docs/bugs/0800620C/
                     * has the case. */
                    source = payload->buffer + TEXT_MAP_BOTTOM_RIGHT_SOURCE;
                    destination = entry->destination + TEXT_MAP_THREE_BLOCK_BYTES;
#ifdef BUGFIX
                    done = 1;
#endif
                    break;
                }
                break;
            }
            payload->progress.consumed++;
            QueueDmaSequence16(&payload->request, (u32)source, destination,
                          TEXT_MAP_BLOCK_ROW_TILES, TEXT_MAP_BLOCK_ROWS,
                          TileMapShapes[shape].width * 2, TEXT_MAP_BLOCK_ROW_BYTES);
            break;
        }
        case TILE_BATCH_AFFINE_MAP:
        {
            u16 remaining = payload->size - payload->progress.consumed;
            u16 amount = remaining > AFFINE_MAP_DMA_CHUNK_BYTES ? AFFINE_MAP_DMA_CHUNK_BYTES : remaining;
            u8 *source = payload->buffer + payload->progress.consumed;
            u32 destination = entry->destination + payload->progress.consumed;

            QueueDmaCopy16(&payload->request, (u32)source, destination, amount >> 1);
            payload->progress.consumed += amount;
            if (payload->progress.consumed >= payload->size)
                done = 1;
            break;
        }
        }
        if (done) {
            payload->current++;
            event->state = TILE_BATCH_PREPARE;
        }
    }
    return 0;
}
