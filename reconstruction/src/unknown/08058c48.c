#define ADDRESS_02002E78 0x02002E78
#define ADDRESS_0836D4B8 0x0836D4B8

typedef unsigned char u8;typedef unsigned short u16;typedef struct __attribute__((packed)){unsigned name;u8 byte4,byte5,byte6,byte7;unsigned a:10;unsigned b:10;unsigned c:11;unsigned d:11;unsigned e:11;unsigned f:11;} Record;typedef char CheckRecord[(sizeof(Record)==16)?1:-1];
#define H(p,n) (*(u16 *)((p)+(n)))
extern void initialize(void*,unsigned,void*);extern unsigned property_a(unsigned);extern unsigned property_b(unsigned);
void SceneTaskDependency_00058C48(u8 *out,u8 entry){Record *source;register unsigned zero __asm__("r8");(*(void (**)(void*,unsigned))ADDRESS_0836D4B8)(out,264);source=(Record *)(ADDRESS_02002E78+16*entry);zero=0;__asm__("" : "+r"(zero));{register unsigned state __asm__("r0")=0x8000;__asm__("" : "+r"(state));H(out,40)=state;}*(unsigned *)out=source->name;out[9]=source->byte5;H(out,210)=100;out[4]=1;out[5]=property_a(entry);out[6]=property_b(entry);out[7]=property_a(entry);out[8]=zero;H(out,24)=source->a;H(out,26)=source->a;H(out,28)=source->b;H(out,30)=source->b;H(out,32)=source->c;H(out,34)=source->d;H(out,36)=source->e;H(out,38)=source->f;}
