#define ADDRESS_0200F4B0 0x0200f4b0
#define ADDRESS_0200F4B4 0x0200f4b4
#define ADDRESS_0200F4B8 0x0200f4b8
#define ADDRESS_0836D4B8 0x0836d4b8

typedef unsigned char u8;
typedef unsigned int u32;
struct BattleContext;
typedef void (*MemoryClear)(void *, u32);
extern u32 ComputeBattleRecordPoolBytes(u32);
extern u32 BattleObjectIndexOffset(u8);
extern void *AllocateBattleBacking(u32);
extern void *InitializePublishedBattleHeap(void *, u32);
extern struct BattleContext *CreatePublishedBattleContext(void *);

void InitializeBattleRuntimeStorage(void)
{
    u32 record_bytes = ComputeBattleRecordPoolBytes(52);
    u32 byte_count = BattleObjectIndexOffset(1);
    void **backing_slot;
    void *backing;
    void *pool;
    struct BattleContext *context;
    byte_count += record_bytes;
    byte_count += 0x1668;
    byte_count &= ~31U;
    backing_slot = (void **)ADDRESS_0200F4B8;
    byte_count += 1056;
    backing = AllocateBattleBacking(byte_count);
    *backing_slot = backing;
    (*(const MemoryClear *)ADDRESS_0836D4B8)(backing, byte_count);
    pool = InitializePublishedBattleHeap(*backing_slot, byte_count);
    *(void **)ADDRESS_0200F4B4 = pool;
    context = CreatePublishedBattleContext(pool);
    *(struct BattleContext **)ADDRESS_0200F4B0 = context;
}
