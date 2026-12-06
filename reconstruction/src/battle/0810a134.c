typedef unsigned char u8;typedef unsigned short u16;typedef signed short s16;typedef unsigned int u32;
typedef struct {u16 phase,pad;} Event;
typedef struct {u8 pad[4];u16 frame;u8 spawned,cadence;void *objects[15],*blend,*aux;} Work;
typedef struct {u8 frame,kind;s16 x;} Spawn;
extern u8 ResourceBytes088F669C[] __asm__("Import_0810A134_Bytes088F669C");
extern u8 ResourceBytes0894DDDC[] __asm__("Import_0810A134_Bytes0894DDDC");
extern u8 ResourceBytes083A1B30[] __asm__("Import_0810A134_Bytes083A1B30");
extern u8 ResourceBytes085080A8[] __asm__("Import_0810A134_Bytes085080A8");
extern const Spawn SpawnTable[] __asm__("Import_0810A134_SpawnTable");
extern void Model(const void*,int,int,int,int,int) __asm__("Import_0810A134_Model");
extern void *Blend(const void*,void*) __asm__("Import_0810A134_Blend");
extern void *Aux(const void*,int,int,int,void*) __asm__("Import_0810A134_Aux");
extern void *Sprite(const void*,int,int,int,int,int,int,void*) __asm__("Import_0810A134_Sprite");
extern void Position(void*,u16*,u16*,u16*) __asm__("Import_0810A134_Position");
extern void Move(void*,int,int,int) __asm__("Import_0810A134_Move");
extern u32 PollAll(void**,int) __asm__("Import_0810A134_PollAll");
extern void *PollBlend(void*) __asm__("Import_0810A134_PollBlend");
u32 RemainingBand43_0010A134(void *parent,Event *event,Work *work)
{
 switch(event->phase) {
 case 1:break;
 case 256:
 Model((void*)ResourceBytes088F669C,0,2,120,0,0);
 work->blend=Blend((void*)ResourceBytes0894DDDC,parent);
 work->aux=Aux((void*)ResourceBytes083A1B30,1,4,0,parent);
 work->cadence=3;++event->phase;break;
 case 257:{u8 i=work->spawned;void **handles=work->objects;
 for(;i<=14;++i) {register const Spawn *table __asm__("r0")=SpawnTable;const Spawn *spawn;u32 offset,address;__asm__("" : "+r"(table));offset=(u32)i*4;address=offset+(u32)table;__asm__("" : "+l"(address));spawn=(const Spawn*)address;
 if(work->frame==spawn->frame) {
 void *created=Sprite((void*)ResourceBytes085080A8,spawn->kind,spawn->x,8,1020,6,1,0);void **slot;u32 address;
 address=(u32)handles+offset;__asm__("" : "+l"(address));slot=(void**)address;*slot=created;
 ++work->spawned;
 }}
 if(--work->cadence) {u16 x,y,z;
 i=0;do {void **slot=&handles[i];
 if(*slot) {Position(*slot,&x,&y,&z);++y;Move(*slot,(s16)x,(s16)y,(s16)z);}
 ++i;}while(i<=14);
 }else work->cadence=3;
 ++work->frame;
 if((u8)PollAll(handles,15)&&work->spawned>14)++event->phase;
 break;}
 case 258:
 work->blend=PollBlend(work->blend);if(!work->blend)event->phase=2;
 break;
 }
 return 0;
}
