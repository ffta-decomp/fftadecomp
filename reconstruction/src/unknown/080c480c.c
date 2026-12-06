#define ADDRESS_0836D4B8 0x0836d4b8

typedef unsigned int u32;
typedef void (*ClearAiCandidateBytes)(void *, u32);
extern void ReleaseAiCandidateBytes(void *context);


void ReleaseAiAbilityCandidateContext(void *context)
    __asm__("CoreRegion30_000C480C");

/* The AI transaction publishes its candidate arrays before this cleanup. */
void ReleaseAiAbilityCandidateContext(void *context)
{
    (*(ClearAiCandidateBytes *)ADDRESS_0836D4B8)(context, 0x5684);
    ReleaseAiCandidateBytes(context);
}
