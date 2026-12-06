typedef unsigned char u8;
extern u8 *gMenuOutcomeContext;

unsigned QueryMenuOutcome(void)
{
    return gMenuOutcomeContext[22];
}
