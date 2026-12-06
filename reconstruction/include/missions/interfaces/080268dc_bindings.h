#include "ffta/unsigned_types.h"
struct __attribute__((packed)) SavedCollectionRecord {
    u32 presence_word;
    u8 remaining_data[12];
};
typedef char SavedCollectionStride[(sizeof(struct SavedCollectionRecord) == 16) ? 1 : -1];
extern struct SavedCollectionRecord gProgressCollectionRecords[20];
