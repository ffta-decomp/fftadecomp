typedef unsigned short u16;
typedef unsigned int u32;
extern u16 *GetTaskPayload(void*);

void SetFollowupDelay(void *task,u32 delay_word) __asm__("RemainingBand43_000DF950");
void SetFollowupDelay(void *task,u32 delay_word)
{
    u16 delay=(u16)delay_word;
    GetTaskPayload(task)[6]=delay;
}
