typedef unsigned short u16;
struct ExchangeApplication { u16 stage, depth; u16 continuations[116]; void (*callback)(unsigned); };
extern struct ExchangeApplication *gExchangeApplication;
extern void UpdateExchangeApplication(unsigned);

void RestoreExchangeApplicationContinuation(void)
{
    struct ExchangeApplication *state;
    UpdateExchangeApplication(0);
    state = gExchangeApplication;
    state->callback = UpdateExchangeApplication;
    state->stage = state->continuations[--state->depth];
}
