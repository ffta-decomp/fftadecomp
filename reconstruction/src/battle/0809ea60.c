/* Method-local interface declarations from the frozen build. */
#include "ffta/unsigned_types.h"
/* ED38 reads these flags from the subject at +0x28, not from its unit. */
struct BattleEffectSubjectView {
    u8 unknown00[40];
    u32 events;
};
struct BattleEffectReturnStack {
    u16 current;
    u16 depth;
    u16 return_states[0];
};
struct BattleEffectSequenceInitView {
    const struct BattleEffectSubjectView *subject;
    u8 unknown04[96];
    u32 saved_random_seed;
    u8 unknown68[100];
    struct BattleEffectReturnStack progress;
};
typedef char SeedOffset[(u32)&((struct BattleEffectSequenceInitView*)0)->saved_random_seed==100?1:-1];
typedef char ProgressOffset[(u32)&((struct BattleEffectSequenceInitView*)0)->progress==204?1:-1];
typedef char HistoryOffset[(u32)&((struct BattleEffectSequenceInitView*)0)->progress.return_states==208?1:-1];
extern void (*const ClearEffectSequence)(void *,int);
extern volatile u32 *GetRandomSeedAddress(void);
extern u32 ReadSaveByte(u16);


/* These state values agree with StepBattleEffectSequence. Other states
 * retain numeric identities until their helper contracts are established. */
enum BattleEffectInitialState {
    BATTLE_EFFECT_RECOVER_HP = 2,
    BATTLE_EFFECT_APPLY_RANDOM_DAMAGE = 5,
    BATTLE_EFFECT_SET_HALF_MAX_HP = 8,
    BATTLE_EFFECT_CHECK_EVENTS_0006 = 10,
    BATTLE_EFFECT_CHECK_EVENTS_0008 = 11,
    BATTLE_EFFECT_CHECK_EVENTS_0010 = 12,
    BATTLE_EFFECT_CHECK_EVENTS_0020 = 13,
    BATTLE_EFFECT_CHECK_EVENTS_0040 = 14,
    BATTLE_EFFECT_CHECK_EVENTS_0080 = 15,
    BATTLE_EFFECT_CHECK_EVENTS_0300 = 16,
    BATTLE_EFFECT_CHECK_EVENTS_0400 = 17,
    BATTLE_EFFECT_CHECK_EVENTS_0800 = 18,
    BATTLE_EFFECT_CHECK_EVENTS_1000 = 19,
    BATTLE_EFFECT_CHECK_EVENTS_4000 = 20,
    BATTLE_EFFECT_START_EVENT8000_ACTION = 32,
    BATTLE_EFFECT_FINISH = 39
};

static inline void PushBattleEffectReturnState(struct BattleEffectSequenceInitView *sequence)
{
    struct BattleEffectReturnStack *progress=&sequence->progress;
    /* The consumer restores current from return_states[--depth]. */
    progress->return_states[progress->depth++]=progress->current;
}
void InitializeBattleEffectSequence(struct BattleEffectSequenceInitView *sequence,const struct BattleEffectSubjectView *subject);
void InitializeBattleEffectSequence(struct BattleEffectSequenceInitView *sequence,const struct BattleEffectSubjectView *subject)
{
    ClearEffectSequence(sequence,276);
    sequence->saved_random_seed=*GetRandomSeedAddress();
    sequence->subject=subject;
    sequence->progress.current=BATTLE_EFFECT_FINISH;
    PushBattleEffectReturnState(sequence);
    sequence->progress.current=31;
    PushBattleEffectReturnState(sequence);
    sequence->progress.current=38;
    PushBattleEffectReturnState(sequence);
    sequence->progress.current=26;
    PushBattleEffectReturnState(sequence);
    sequence->progress.current=24;
    PushBattleEffectReturnState(sequence);
    sequence->progress.current=6;
    PushBattleEffectReturnState(sequence);
    sequence->progress.current=4;
    PushBattleEffectReturnState(sequence);
    sequence->progress.current=BATTLE_EFFECT_APPLY_RANDOM_DAMAGE;
    PushBattleEffectReturnState(sequence);
    sequence->progress.current=BATTLE_EFFECT_RECOVER_HP;
    PushBattleEffectReturnState(sequence);
    sequence->progress.current=6;
    PushBattleEffectReturnState(sequence);
    sequence->progress.current=0;
    if (sequence->subject->events&0x0006) {
        PushBattleEffectReturnState(sequence);
        sequence->progress.current=BATTLE_EFFECT_CHECK_EVENTS_0006;
    }
    if (sequence->subject->events&0x0008) {
        PushBattleEffectReturnState(sequence);
        sequence->progress.current=BATTLE_EFFECT_CHECK_EVENTS_0008;
    }
    if (sequence->subject->events&0x0010) {
        PushBattleEffectReturnState(sequence);
        sequence->progress.current=BATTLE_EFFECT_CHECK_EVENTS_0010;
    }
    if (sequence->subject->events&0x0020) {
        PushBattleEffectReturnState(sequence);
        sequence->progress.current=BATTLE_EFFECT_CHECK_EVENTS_0020;
    }
    if (sequence->subject->events&0x0040) {
        PushBattleEffectReturnState(sequence);
        sequence->progress.current=BATTLE_EFFECT_CHECK_EVENTS_0040;
    }
    if (sequence->subject->events&0x0080) {
        PushBattleEffectReturnState(sequence);
        sequence->progress.current=BATTLE_EFFECT_CHECK_EVENTS_0080;
    }
    if (sequence->subject->events&0x0300) {
        PushBattleEffectReturnState(sequence);
        sequence->progress.current=BATTLE_EFFECT_CHECK_EVENTS_0300;
    }
    if (sequence->subject->events&0x0400) {
        PushBattleEffectReturnState(sequence);
        sequence->progress.current=BATTLE_EFFECT_CHECK_EVENTS_0400;
    }
    if (sequence->subject->events&0x0800) {
        PushBattleEffectReturnState(sequence);
        sequence->progress.current=BATTLE_EFFECT_CHECK_EVENTS_0800;
    }
    if (sequence->subject->events&0x1000) {
        PushBattleEffectReturnState(sequence);
        sequence->progress.current=BATTLE_EFFECT_CHECK_EVENTS_1000;
    }
    if (sequence->subject->events&0x2000) {
        PushBattleEffectReturnState(sequence);
        sequence->progress.current=BATTLE_EFFECT_SET_HALF_MAX_HP;
        PushBattleEffectReturnState(sequence);
        sequence->progress.current=22;
    }
    if (sequence->subject->events&0x4000) {
        PushBattleEffectReturnState(sequence);
        sequence->progress.current=BATTLE_EFFECT_CHECK_EVENTS_4000;
    }
    if (sequence->subject->events&0x8000) {
        PushBattleEffectReturnState(sequence);
        sequence->progress.current=BATTLE_EFFECT_START_EVENT8000_ACTION;
    }
    PushBattleEffectReturnState(sequence);
    sequence->progress.current=36;
    if ((u8)ReadSaveByte(13)) {
        PushBattleEffectReturnState(sequence);
        sequence->progress.current=40;
    }
}
