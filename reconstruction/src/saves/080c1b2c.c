/* Method-local interface declarations from the frozen build. */
typedef unsigned char u8;
typedef unsigned int u32;
extern u8 RelatedUnitContextFlags asm("contextFlags");
struct BattleRecordView { u8 *unit; u8 unknown04[124]; void *context; };
extern u32 RetailCall_080c95a8(u32);
extern u32 RetailCall_0809aa10(const struct BattleRecordView *);
extern u32 RetailCall_08133bc4(const u8 *);
extern struct BattleRecordView *RetailCall_080970e8(void *,const u8 *);


u32 RecordPassesRelatedUnitRule(struct BattleRecordView *record)
{
    struct BattleRecordView *candidate;
    if (!(u8)RetailCall_080c95a8(13) || (u8)RetailCall_0809aa10(record))
        goto rejected;
    if ((u8)RetailCall_08133bc4(record->unit))
        goto accepted;
    candidate=RetailCall_080970e8(record->context,record->unit);
    if (candidate != 0) {
        if ((u8)RetailCall_0809aa10(candidate))
            goto rejected;
        goto accepted;
    } else {
        if ((RelatedUnitContextFlags & 8))
            goto accepted;
    }
rejected:
    return 0;
accepted:
    return 1;
}
