typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;
struct BattleRecordView { u8 *unit; };
extern struct BattleRecordView **RetailCall_08022840(u32);
extern void RetailCall_08022854(void *);
extern void RetailCall_0814224c(void *,u32,u32);
extern s32 RetailCall_08099d34(void *,struct BattleRecordView **);
extern u32 RetailCall_080c82b8(const u8 *);
extern const u32 gClearDispatchWord_0836D4B8;


struct BattleRecordView *SelectFirstStatus14Actor(void *context)
    __asm__("CoreClosure31_0009966C");

struct BattleRecordView *SelectFirstStatus14Actor(void *context)
{
    register struct BattleRecordView **records asm("r5")=RetailCall_08022840(52);
    s32 count;
    struct BattleRecordView *selected;
    s32 index;
    struct BattleRecordView **cursor;
    /* Keep the actual allocated array root across collection/selection/free. */
    asm("" : "+r"(records));
    RetailCall_0814224c(records,52,gClearDispatchWord_0836D4B8);
    count=RetailCall_08099d34(context,records);
    selected=records[0];
    index=0;
    cursor=records;
    while(index<count) {
        if ((u8)RetailCall_080c82b8((*cursor)->unit)) {
            selected=*cursor;
            break;
        }
        cursor++;
        index++;
    }
    RetailCall_08022854(records);
    return selected;
}
