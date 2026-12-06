typedef unsigned short u16;
typedef signed short s16;
extern int ReadRandomValue(void);


/* Signed RNG remainders are preserved before each unsigned halfword wrap. */
unsigned RollBattleProbability(u16 probability)
{
    if (probability == 0)
        return 0;
    if (probability <= 99) {
        probability *= 100;
        probability += (s16)ReadRandomValue() % 100;
        if (probability < (u16)((s16)ReadRandomValue() % 10000 + 1))
            return 0;
    }
    return 1;
}
