struct NestedRecord;
struct RecordWithNestedPointer { struct NestedRecord *nested; };
extern struct RecordWithNestedPointer *GetRecordIdentity(void *record);

struct NestedRecord *GetRecordNestedPointer(void *record) __asm__("sub_080DD47C");
struct NestedRecord *GetRecordNestedPointer(void *record)
{
    return GetRecordIdentity(record)->nested;
}
