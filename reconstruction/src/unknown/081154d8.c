#define ADDRESS_03000940 0x03000940
#define ADDRESS_0894DC2C 0x0894DC2C

typedef unsigned short u16;
typedef unsigned int u32;
typedef struct {u16 counter,pad;u32 untouched;void *child;} TimedWork;
extern void *CreateScript(const void *,void *) __asm__("CreateScript");
extern void *PollScript(void *) __asm__("PollScript");
extern u32 LayerMask(u32) __asm__("LayerMask");
u32 RemainingBand43_001154D8(void *parent,u16 *event,TimedWork *work)
{
    switch(*event) {
    case 0:
        work->counter=30;
        break;
    case 256:
        if(!--work->counter) {
            work->child=CreateScript((const void *)ADDRESS_0894DC2C,parent);
            ++*event;
        }
        break;
    case 257:
        work->child=PollScript(work->child);
        if(!work->child) {
            *(u16 *)ADDRESS_03000940&=~LayerMask(3);
            ++*event;
        }
        break;
    case 258:
        *event=2;
        break;
    }
    return 0;
}
