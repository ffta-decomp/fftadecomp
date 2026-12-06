#define ADDRESS_02003CB0 0x02003CB0
#define ADDRESS_083C5744 0x083C5744

typedef unsigned char u8;typedef unsigned short u16;extern u16 *glyph(unsigned,unsigned,unsigned,unsigned);extern void label(unsigned,void*,unsigned,unsigned,unsigned);extern void decode(void*,void*,unsigned,unsigned);extern void copy(void*,void*,unsigned);
void CoreScene34_0007BCD8(unsigned category){register u8 *scratch __asm__("r5")=(u8*)ADDRESS_02003CB0;unsigned index;__asm__("" : "+r"(scratch));label(8,glyph(8,1,0,2),0x241,5,0xE000);if(category==2){*glyph(8,1,2,2)=0xE245;*glyph(8,1,3,2)=0xE247;index=1;}else if(category==3){*glyph(8,1,2,2)=0xD245;*glyph(8,1,3,2)=0xD247;index=2;}else if(category==5){*glyph(8,1,2,2)=0xE245;*glyph(8,1,3,2)=0xE247;index=3;}else{*glyph(8,1,2,2)=0xD245;*glyph(8,1,3,2)=0xD247;index=0;}decode((void*)ADDRESS_083C5744,scratch,index,1);{register u8 *source __asm__("r0")=scratch;__asm__("" : "+r"(source));copy(source,(void*)0x0600C820,160);}}
