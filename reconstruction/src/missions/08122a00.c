/* Method-local interface declarations from the frozen build. */
typedef unsigned char u8;
typedef unsigned short u16;
struct Record {void *unit;};
extern void * GetContentContext(void);
extern int CollectRecords(void *,struct Record **);
extern u8 Check8240(void *);
extern u8 Check8260(void *);
extern u8 Check8298(void *);
extern int ReadUnitValue(void *,int);
extern u8 CheckD92C(void *);
extern u8 CheckD95C(void *);
extern u8 CheckD9A4(void *);
extern u8 CheckD9BC(void *);

unsigned int BranchWhenNoUnexcludedUnitRemains(u16 *position,u8 *command)
{
    struct Record *records[13];
    int count = CollectRecords(GetContentContext(),records);
    int index = 0;
    struct Record *record;
    int value;
    for (; index < count; index++) {
        record = records[index];
        if (Check8240(record->unit)) continue;
        if (Check8260(record->unit)) continue;
        if (Check8298(record->unit)) continue;
        value = ReadUnitValue(record->unit,1);
        if (value == 94) continue;
        if (value == 10) continue;
        if (value == 9) continue;
        if (value == 4) continue;
        if (value == 12) continue;
        if (CheckD92C(record->unit)) continue;
        if (CheckD95C(record->unit)) continue;
        if (CheckD9A4(record->unit)) continue;
        if (!CheckD9BC(record->unit)) return 272;
    }
    *position += command[1] | command[2] << 8;
    return 272;
}
