#define ADDRESS_080DE819 0x080de819

typedef unsigned short u16;
struct Event { u16 state,field2; void *record; unsigned field8,field12,field16; u16 delay,field22; unsigned field24; };
extern void *CreateTask(void *,unsigned,const struct Event *,void *);

void *RemainingBand43_000DF90C(void *record,unsigned delay,void *parent) { struct Event event; event.record=record; event.delay=delay; return CreateTask((void *)ADDRESS_080DE819,48,&event,parent); }
