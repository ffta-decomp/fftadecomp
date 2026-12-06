typedef unsigned char u8;
typedef unsigned int u32;
struct BattleNodeEffectPair {
    u8 unaccessed_prefix[84];
    void *primary_object;
    void *secondary_object;
};
typedef char BattleNodeEffectPairMustBe92Bytes[
    sizeof(struct BattleNodeEffectPair) == 92 ? 1 : -1];
typedef void (*BattleObjectEffect)(void *object, u32 state);
extern BattleObjectEffect gBattleObjectEffect;

u32 SetBattleNodeEffectStateAndContinue(struct BattleNodeEffectPair *node,
                                       u8 state)
{
    void *object = node->primary_object;
    if (object != 0)
        gBattleObjectEffect(object, state);
    {
        /* The first effect may replace the secondary object. */
        void *secondary_object = node->secondary_object;
        if (secondary_object != 0)
            gBattleObjectEffect(secondary_object, state);
    }
    return 1;
}
