struct EffectSequence;
struct UnitEffectView;
extern struct EffectSequence gPendingBattleEffectSequence;
extern void InitializeBattleEffectSequence(struct EffectSequence *sequence,
    const struct UnitEffectView *unit);

/* Preserve the singleton address across initialization, then hand it to polling. */
struct EffectSequence *BeginPendingBattleEffectSequence(const struct UnitEffectView *unit)
{
    struct EffectSequence *sequence = &gPendingBattleEffectSequence;
    InitializeBattleEffectSequence(sequence, unit);
    return sequence;
}
