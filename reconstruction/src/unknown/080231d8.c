typedef unsigned char u8;
extern void ResetInputCallbackState(void);
extern u8 PollMenuInputState(void);
void PollMenuInputCallback(void)
{
 ResetInputCallbackState();
 PollMenuInputState();
}
asm(".global Registered39_000231D8\n.thumb_set Registered39_000231D8,PollMenuInputCallback\n\n");
