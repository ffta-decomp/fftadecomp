#define ADDRESS_083937BE 0x083937BE
#define ADDRESS_083937C6 0x083937C6
#define ADDRESS_0851BA52 0x0851BA52

typedef unsigned char u8;typedef unsigned short u16;typedef short s16;
#define P(p,n) (*(u8**)((p)+(n)))
extern void init1(void*);extern void init2(void*);extern void clear(void*);extern void init3(void*);extern unsigned cell(unsigned,unsigned,unsigned);extern void digits(void*,unsigned);extern void widget(void*,void*,unsigned,int);
void CoreRegion_000503E4(u8 *p){u8 *surface=p+72;u16 *dst;init1(p);init2(p);clear(surface);init3(p);{register int start __asm__("r4")=(int)P(surface,8)+42;int tile;register int value __asm__("r1");__asm__("" : "+r"(start));value=(s16)0xC087;__asm__("" : "+r"(value));tile=(int)P(surface,8)+46;do{*(u16*)tile=value;value--;tile-=2;}while(tile>=start);}{unsigned offset=2*(u16)cell(20,1,32);register u8 *base __asm__("r1")=P(surface,8);__asm__("" : "+r"(base));dst=(u16*)(base+offset);}digits(dst,P(p,0)[0x560]+1);dst+=2;*dst=0xC088;dst++;digits(dst,P(p,0)[0x561]);{register u8 *control __asm__("r0")=p+156;register void *name __asm__("r1")=(void*)ADDRESS_0851BA52;u8 *root;unsigned x;int y;__asm__("" : "+r"(control), "+r"(name));root=P(p,0);x=root[0x562]*32+16;y=(int)(((unsigned)root[0x563]<<21)+0x00440000)>>16;widget(control,name,x,y);}widget(p+172,(void*)ADDRESS_083937BE,212,24);widget(p+188,(void*)ADDRESS_083937C6,28,24);p[11]=1;}
