typedef unsigned char u8;
typedef signed short s16;
extern int ReadTargetDefense(void *target, int category);
extern int ReadRandomValue(void);


/* The helper return is signed; the original halves with an arithmetic shift. */
int CoreContinuation_0013010C(int baseAmount, void *target, u8 suppressVariation)
{
    int adjustedAmount = baseAmount - (ReadTargetDefense(target, 1) >> 1);
    if (suppressVariation == 0) {
        int spread = adjustedAmount / 10;
        if (spread < 0)
            spread = -spread;
        adjustedAmount += (s16)ReadRandomValue() % (spread * 2 + 1) - spread;
    }
    return adjustedAmount;
}
