typedef unsigned char u8;
typedef unsigned short u16;
struct ApplicationExchangeState {
    u16 stage;
    u8 unknown2[90];
    void *payload;
    u8 unknown96[12];
    u8 sequence[96];
};
extern struct ApplicationExchangeState *gExchangeState __asm__("gExchangeState");
extern void RequestPolicyMode(u16) __asm__("RetailCall_080c71b4");
extern void InitializeTransfer(void *,void *,u16,u8) __asm__("RetailCall_080c73c4");

void RemainingCore48_000641A8(void)
{
    struct ApplicationExchangeState **cell;
    struct ApplicationExchangeState *state;
    RequestPolicyMode(1);
    cell = &gExchangeState;
    state = *cell;
    InitializeTransfer(state->sequence,state->payload,264,2);
    (*cell)->stage = 45;
}
