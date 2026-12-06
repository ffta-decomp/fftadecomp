struct ContentUnitRecord;
typedef int (*ContentUnitVisitor)(struct ContentUnitRecord *record,
                                  struct ContentUnitRecord **selected);
extern int SelectUnitWithField27Bit12(struct ContentUnitRecord *record,
                                     struct ContentUnitRecord **selected);
extern void VisitContextUnitRecords(void *context, ContentUnitVisitor visitor,
                                    struct ContentUnitRecord **selected);
/* Existing traversal stops on the unchanged unit-flag predicate callback. */
struct ContentUnitRecord *FindContentEntryWithUnitFlag12(void *context)
{
    struct ContentUnitRecord *selected = 0;
    VisitContextUnitRecords(context, SelectUnitWithField27Bit12, &selected);
    return selected;
}
