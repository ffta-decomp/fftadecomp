typedef unsigned char u8;
typedef signed short s16;
typedef unsigned int u32;
typedef signed int s32;
struct UnitActionCandidateView { u8 unknown00[261]; u8 primary; u8 unknown106; u8 fallback; };
extern u32 CollectBattleAbilityEquipmentItems(const struct UnitActionCandidateView *,void *) __asm__("RetailCall_0812f0cc");
extern u32 ReadAbilitySlotBValue(const struct UnitActionCandidateView *) __asm__("RetailCall_080cd50c");
extern u32 NextRandom15(void) __asm__("RetailCall_08002804");
extern s32 SignedRemainder(s32,s32) __asm__("RetailCall_08142950");


u32 SelectUnitPrimaryOrFallbackCandidateCode(const struct UnitActionCandidateView *incoming_unit) __asm__("CoreConsumer_000C13C8");
u32 SelectUnitPrimaryOrFallbackCandidateCode(const struct UnitActionCandidateView *incoming_unit)
{
    register const struct UnitActionCandidateView *unit;
    u32 scratch;
    u32 count;
    u8 slot_b_value;
    const u8 *primary;
    register const u8 *fallback;
    count=(u8)CollectBattleAbilityEquipmentItems(incoming_unit,&scratch);
    unit=incoming_unit;
    slot_b_value=ReadAbilitySlotBValue(unit);
    if ((slot_b_value==8 && count==2) || count==1)
        return 0;
    primary=&unit->primary;
    if (*primary && (s16)SignedRemainder((s16)NextRandom15(),101)<=30)
        return *primary;
    fallback=&unit->fallback;
    if (*fallback)
        return *fallback;
    return 0;
}
