struct BattleSequenceView;
extern void StepBattleObjectSequence(struct BattleSequenceView *state);

/* Existing battle-object continuation forwards its live object unchanged. */
void ContinueBattleObjectSequence(struct BattleSequenceView *state)
{
    StepBattleObjectSequence(state);
}
