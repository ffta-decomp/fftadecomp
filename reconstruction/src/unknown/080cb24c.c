#define ADDRESS_02002B08 0x02002b08
#define ADDRESS_080CB635 0x080cb635
typedef unsigned int u32;

extern int CompactSaveRecords64(void);
extern void DispatchCompactSaveRecords(void *context, const void *records,
                                       int count, int record_size,
                                       const void *completion_callback);

/* Notify the supplied save-operation context after compacting the 64-record table. */
void CompactSaveRecordsAndDispatch(void *context)
{
    int count = CompactSaveRecords64();

    if (count != 0) {
        DispatchCompactSaveRecords(context, (const void *)ADDRESS_02002B08,
                                   count, 4, (const void *)ADDRESS_080CB635);
    }
}
