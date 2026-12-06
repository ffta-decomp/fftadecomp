#define ADDRESS_020101F0 0x020101f0
#define ADDRESS_0836D4B8 0x0836d4b8

typedef unsigned int u32;
struct BattleAuxiliaryState { unsigned char opaque[536]; };
typedef void (*MemoryClear)(void *, u32);
extern void *AllocateBattleAuxiliaryBytes(u32);

/* Only allocation/publication/clearing are established for this object. */
void InitializeBattleAuxiliaryState(void)
{
    struct BattleAuxiliaryState **slot = (struct BattleAuxiliaryState **)ADDRESS_020101F0;
    struct BattleAuxiliaryState *state = AllocateBattleAuxiliaryBytes(sizeof(struct BattleAuxiliaryState));
    *slot = state;
    (*(const MemoryClear *)ADDRESS_0836D4B8)(state, sizeof(struct BattleAuxiliaryState));
}
