#include "ffta/unsigned_types.h"
typedef short s16;
struct PairCursorDescriptor { const void *asset; s16 x, y; };
struct BattlePairContext {
    u16 x, y; u8 mode, unknown_05, pending_count, selected_count, row_limit;
    u8 unknown_09[6]; u8 flags15; u8 unknown_10[656]; void *allocation;
    u8 unknown_2a4[456]; const void *asset_a, *asset_b;
    u8 unknown_474[4]; const void *asset_c; u8 unknown_47c[3532];
    struct PairCursorDescriptor cursor; u8 unknown_1250[4]; u8 alpha;
};
#define OFFSET(T, M) ((u32)&(((T *)0)->M))
typedef char allocation_offset[(OFFSET(struct BattlePairContext, allocation)==672)?1:-1];
typedef char assets_offset[(OFFSET(struct BattlePairContext, asset_a)==1132)?1:-1];
typedef char cursor_offset[(OFFSET(struct BattlePairContext, cursor)==4680)?1:-1];
typedef char alpha_offset[(OFFSET(struct BattlePairContext, alpha)==4692)?1:-1];
extern struct BattlePairContext *BattlePairContextCell;
extern u8 BattlePairWorkRam[];
extern const u8 PairAssetA[], PairAssetB[], PairAssetC[];
extern void (*const ClearPairContextCell)(void *, u32);
extern void CompactPendingRecords_080CC2B4(void);
extern void *AllocatePairContext_08022840(u32);
extern u32 CountPendingRecords_080CCA80(void);
extern u32 CountPairUnitRecords_0802D764(void);
extern void SetPairCursorDescriptor_08017FA8(struct PairCursorDescriptor *, const void *, s16, s16);
extern void RequestPairService_08141540(u32);
extern void SetupPairDisplay_0802F27C(u32);
void InitializeBattlePairSelectionContext(void)
{
    void *allocation;
    struct BattlePairContext *before_count, *after_count, *configured;
    u8 *count_base;
    CompactPendingRecords_080CC2B4();
    allocation = AllocatePairContext_08022840(7168);
    BattlePairContextCell = allocation;
    ClearPairContextCell(allocation, 4696);
    before_count = BattlePairContextCell;
    count_base = BattlePairWorkRam;
    asm("" : "+r"(count_base));
    before_count->row_limit = count_base[0x3c32] - 1;
    after_count = BattlePairContextCell;
    after_count->x = 3;
    after_count->y = 7 - after_count->row_limit;
    after_count->allocation = allocation;
    BattlePairContextCell->pending_count = CountPendingRecords_080CCA80();
    BattlePairContextCell->selected_count = CountPairUnitRecords_0802D764();
    BattlePairContextCell->flags15 = 0;
    configured = BattlePairContextCell;
    configured->asset_a = PairAssetA;
    configured->asset_b = PairAssetB;
    configured->asset_c = PairAssetC;
    {
        int cursor_x = (configured->x - 1) * 8 + 2;
        int cursor_y = configured->y + 2;
        SetPairCursorDescriptor_08017FA8(&configured->cursor, PairAssetC,
            (s16)cursor_x, (s16)(cursor_y * 8));
    }
    BattlePairContextCell->alpha = 160;
    RequestPairService_08141540(101);
    SetupPairDisplay_0802F27C(1);
    BattlePairContextCell->mode = 0;
}
