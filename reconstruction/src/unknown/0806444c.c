typedef unsigned char u8;
typedef unsigned short u16;
struct ChoiceState { u16 state, count, stack[0]; };
extern struct ChoiceState *gChoiceContext;
extern void PrepareChoiceMessage(void);
extern void ShowChoiceMessage(unsigned int);

void ShowMultiplayerChoiceMessage(void)
{
    struct ChoiceState *state;
    PrepareChoiceMessage();
    ShowChoiceMessage(((u8 *)gChoiceContext)[78]);
    state=gChoiceContext;
    state->state=state->stack[--state->count];
}
