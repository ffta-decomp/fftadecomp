#define ADDRESS_0836D4B8 0x0836d4b8

typedef unsigned char u8;
typedef unsigned int u32;
struct BattleUnitListContext;
struct BattleRecordWorkset {
    const struct BattleUnitListContext *context;
    u32 *record_addresses;
    u8 unknown_08[9];
    u8 count;
    u8 unknown_18[74];
};
typedef char WorksetSize[sizeof(struct BattleRecordWorkset)==92?1:-1];
typedef char CountOffset[(u32)&(((struct BattleRecordWorkset *)0)->count)==17?1:-1];
typedef void (*ClearBytesFunction)(void *, u32);
extern void *AllocateGlobalPoolBytes(u32);
extern u32 CollectBattleUnitRecordAddresses(const struct BattleUnitListContext *, u32 *);
struct BattleRecordWorkset *CreateBattleRecordWorkset(const struct BattleUnitListContext *context)
{
    struct BattleRecordWorkset *workset;
    u32 *records;
    workset = AllocateGlobalPoolBytes(92);
    (*(ClearBytesFunction *)ADDRESS_0836D4B8)(workset, 92);
    workset->context = context;
    records = AllocateGlobalPoolBytes(52);
    workset->record_addresses = records;
    workset->count = CollectBattleUnitRecordAddresses(context, records);
    return workset;
}
