/* MENU299-87FB8, complete retail [08087FB8,080888B4), Thumb entry 08087FB9.
 * Retains sol_parallel_a/worker3 draft and worker4/worker5 continuations.
 * Worker6 reconstructed real frame snapshots, wave field/address phases,
 * case-local destructive slide values, and distinct LCD root/mode lifetimes.
 * Mixed: 2B real frame-reset MOV plus 4B actual signed Y halfword read.
 * Other ASM operands are initialized instruction-free lifetime constraints.
 * ABI: void(void), saved24B + local36B; 28B outgoing arguments, real8B scratch.
 * LCD shadow type is reused from shubshub/fftadecomp control_flags.h;
 * original T4 attribution aac1e1343862fc1cfc96148120ca2c6e1336334b retained;
 * actual immutable header used here is the repository pin-f6df61ff path below.
 * Typed external symbols are resolved by the normal module-local JSON map.
 */
#include "abi/upstream/shubshub/pin-f6df61ff/control_flags.h"
typedef unsigned char U8;typedef signed char S8;typedef unsigned short U16;typedef signed short S16;typedef unsigned int U32;
extern U8 *data_03002818;
extern const S8 data_08393CA2[48];
extern const S8 data_08393CD2[48];
extern const U8 data_08393E9E[];
extern const U8 data_08393EA6[];
extern const U8 data_08393EAE[];
extern const U8 data_08393EBC[];
extern const U8 data_08393EE2[];
extern const U8 data_08393EEA[];
extern const U8 data_08393EFE[];
/* Original list object at 03000E30, independent halfword count and pointer. */
extern struct { U16 count; U16 unknown_02; U8 *records; } gMenuRecordList;
#define B(p,n) (*(U8*)((char*)(p)+(n)))
#define SB(p,n) (*(S8*)((char*)(p)+(n)))
#define H(p,n) (*(U16*)((char*)(p)+(n)))
#define SH(p,n) (*(S16*)((char*)(p)+(n)))
#define W(p,n) (*(U32*)((char*)(p)+(n)))
#define P(p,n) ((void*)W(p,n))
#define ROOT (*root_cell)
extern void DrawA(void*,int,int,U32,U32,U32,U32,U32,U32,U32,U32);
extern void DrawB(void*,int,int,U32,U32,U32,U32,U32,U32,U32,U32);
extern void Position(void*,U8,U8,U8);extern int Modulo(int,int);
#define DECOR_A(a,x,y,pal) DrawA((void*)(a),x,y,0,0,0,0,0,0,pal,0)
#define DECOR_B(a,x,y,pal) DrawB((void*)(a),x,y,0,0,0,0,0,0,pal,0)
/* Same real IWRAM shadow object: source load before full-field read/write. */
#define SHADOW_12(v) (g_control_flags_03000940.bg0vofs=(v))
#define SHADOW_10(v) (g_control_flags_03000940.bg0hofs=(v))
#define SHADOW_16(v) (g_control_flags_03000940.bg1vofs=(v))
#define SHADOW_14(v) (g_control_flags_03000940.bg1hofs=(v))
#define SHADOW(n,v) SHADOW_##n(v)

void CoreRegion_00087FB8(void){
 U8 *record=gMenuRecordList.records,*root,*data;U16 ordinal=0,scratch[4];register U8 **root_cell __asm__("r8");U32 tick,index,mode,delta;register U32 flags __asm__("r4");int x,y;register int base __asm__("r5");register const S8*wave __asm__("r6");
 for(;ordinal<gMenuRecordList.count;ordinal=(U16)(ordinal+1),record+=28){
 if(!B(record,13))continue;
 switch(B(record,12)){
 case 0:case 1:{register U32 reset_tick __asm__("r4");register U32 relative __asm__("r0")=H(P(record,0),H(record,8)*4);register U8 *base_ptr __asm__("r1");
 __asm__("" : "+r"(relative));relative<<=2;__asm__("" : "+r"(relative));base_ptr=P(record,24);__asm__("" : "+r"(base_ptr));relative=W(base_ptr,relative);__asm__("" : "+r"(relative));data=base_ptr+relative;
 if(B(record,12)==1)DrawA(data,B(record,16),B(record,17),B(record,20),0,0,0,0,H(record,22),B(record,19),0);
 else DrawB(data,B(record,16),B(record,17),B(record,20),0,0,0,0,H(record,22),B(record,19),B(record,18));
 { register U32 frame_tick __asm__("r0")=B(record,15)+1;
 reset_tick=0;__asm__("" : "+r"(reset_tick));B(record,15)=frame_tick;frame_tick<<=24;__asm__("" : "+r"(frame_tick));
 {register U32 current_frame __asm__("r3")=H(record,8);
 register U8 *frame_table __asm__("r2")=P(record,0);register U16 *duration_row __asm__("r1");__asm__("" : "+r"(frame_table));
 duration_row=(U16*)(current_frame*4+(U32)frame_table);
 __asm__("" : "+r"(duration_row) : "r"(current_frame));frame_tick>>=24;
 {register U32 cyclic_frame __asm__("r2")=current_frame;
 __asm__("" : "+r"(cyclic_frame) : "r"(duration_row), "r"(frame_tick));
 if(frame_tick>=duration_row[1]){B(record,15)=reset_tick;if(H(record,10)==1)H(record,8)=Modulo(cyclic_frame+1,B(record,14));else {register U32 next_frame __asm__("r1")=current_frame+1;__asm__("" : "+r"(next_frame));if((int)next_frame<B(record,14))H(record,8)=next_frame;}}}}}break;}
 case 2:scratch[0]=1;scratch[1]=0;scratch[2]=0;scratch[3]=H(record,8);DrawB(scratch,B(record,16),B(record,17),B(record,20),0,0,0,0,0,B(record,19),B(record,18));break;
 case 3:DrawB(P(record,4),B(record,16),B(record,17),0,0,0,0,0,0,B(record,19),B(record,18));break;
 case 4:DrawA(P(record,4),B(record,16),B(record,17),0,0,0,0,0,0,B(record,19),B(record,18));break;
 case 6:{U32 relative=H(P(record,0),H(record,8)*4);U8 *base_ptr;relative<<=2;base_ptr=P(record,24);relative=W(base_ptr,relative);data=base_ptr+relative;DrawB(data,B(record,16),B(record,17),0,0,0,0,0,H(record,22),B(record,19),0);break;}
 case 5:{register U32 frame_reset __asm__("r1");DrawB((char*)P(record,4)+B(record,15)*8,B(record,16),B(record,17),0,0,0,0,0,0,B(record,19),B(record,18));tick=H(record,10)+1;__asm__("mov %0,#0" : "=r"(frame_reset) : : "cc");H(record,10)=tick;tick=(U16)tick;if(tick>=H(record,8)){H(record,10)=0;tick=++B(record,15);if((U8)tick>=B(record,14))B(record,15)=frame_reset;}break;}
 }
 }
 {register U8 **first_cell __asm__("r5")=&data_03002818;U8 *first_root;root_cell=first_cell;__asm__("" : : "r"(root_cell), "r"(first_cell));
 first_root=*first_cell;if(B(first_root,0x452))DrawA(P(first_root,0x454),SH(first_root,0x458),SH(first_root,0x45a),0,0,1,1,0,536,B(first_root,0x452),0);}
 {register U8 **wave_cell __asm__("r5")=root_cell;register U8 *wave_root __asm__("r2");U32 wave_mode;register U8 *field_address __asm__("r0");register U32 enable_offset __asm__("r1"),marker_offset __asm__("r3"),flags_offset __asm__("r5");__asm__("" : : "r"(wave_cell));wave_root=*wave_cell;__asm__("" : "+r"(wave_root));
 enable_offset=0x45c;__asm__("" : "+r"(enable_offset));field_address=wave_root+enable_offset;__asm__("" : "+r"(field_address));if((U32)*field_address<<31){marker_offset=0x569;__asm__("" : "+r"(marker_offset));field_address=wave_root+marker_offset;__asm__("" : "+r"(field_address));if(*field_address){
 flags_offset=0x45d;__asm__("" : "+r"(flags_offset));field_address=wave_root+flags_offset;__asm__("" : "+r"(field_address));flags=*field_address;wave_mode=(flags<<27)>>30;
 if(wave_mode==0)goto wave_mode_zero;
 if(wave_mode==1){register U32 frame_offset __asm__("r7");register U8 *frame_field __asm__("r1");
 {register U32 bias_offset __asm__("r0")=0x56c;register U8 *bias_field __asm__("r1");register S16 *baseline_field __asm__("r0");register int baseline_value __asm__("r0");register int bias_value __asm__("r1");
 __asm__("" : "+r"(bias_offset));bias_field=wave_root+bias_offset;__asm__("" : "+r"(bias_field));marker_offset-=5;baseline_field=(S16*)(wave_root+marker_offset);__asm__("" : "+r"(baseline_field));baseline_value=*baseline_field;__asm__("" : "+r"(baseline_value));bias_value=*bias_field;base=baseline_value+bias_value;}wave=data_08393CA2;frame_offset=0x568;__asm__("" : "+r"(frame_offset));frame_field=wave_root+frame_offset;__asm__("" : "+r"(frame_field));index=*frame_field;x=base+*(const S8*)(index+(U32)wave);
 {register U32 shifted_flags __asm__("r0")=flags<<26;flags=shifted_flags>>31;}if(!flags){tick=index+1;*frame_field=tick;if((U8)tick>47){register U8 **first_wrap_cell __asm__("r1")=root_cell;__asm__("" : : "r"(first_wrap_cell));B(*first_wrap_cell,frame_offset)=flags;}}
 else x=base+wave[24];
 }else{register U32 frame_offset __asm__("r7");register U8 *frame_field __asm__("r1");
 {register U32 bias_offset __asm__("r3")=0x56c;register U8 *bias_field __asm__("r1");register U32 baseline_offset __asm__("r5");register S16 *baseline_field __asm__("r0");register int baseline_value __asm__("r0");register int bias_value __asm__("r1");
 __asm__("" : "+r"(bias_offset));bias_field=wave_root+bias_offset;__asm__("" : "+r"(bias_field));baseline_offset=0x564;__asm__("" : "+r"(baseline_offset));baseline_field=(S16*)(wave_root+baseline_offset);__asm__("" : "+r"(baseline_field));baseline_value=*baseline_field;__asm__("" : "+r"(baseline_value));bias_value=*bias_field;base=baseline_value+bias_value;}wave=data_08393CD2;frame_offset=0x568;__asm__("" : "+r"(frame_offset));frame_field=wave_root+frame_offset;__asm__("" : "+r"(frame_field));index=*frame_field;x=base+*(const S8*)(index+(U32)wave);
 {register U32 shifted_flags __asm__("r0")=flags<<26;flags=shifted_flags>>31;}if(!flags){tick=index+1;*frame_field=tick;if((U8)tick>47){register U8 **second_wrap_cell __asm__("r5")=root_cell;__asm__("" : : "r"(second_wrap_cell));B(*second_wrap_cell,frame_offset)=flags;}}
 else{x=base+wave[8];*frame_field=8;}
 }
 goto wave_position;
 wave_mode_zero:{register U32 bias_offset __asm__("r1")=0x56c;register U8 *bias_field __asm__("r0");register U32 baseline_offset __asm__("r3");register S16 *baseline_field __asm__("r1");register int baseline_value __asm__("r1"),bias_value __asm__("r0");
 __asm__("" : "+r"(bias_offset));bias_field=wave_root+bias_offset;__asm__("" : "+r"(bias_field));baseline_offset=0x564;__asm__("" : "+r"(baseline_offset));baseline_field=(S16*)(wave_root+baseline_offset);__asm__("" : "+r"(baseline_field));baseline_value=*baseline_field;bias_value=*bias_field;x=baseline_value+bias_value;}
 wave_position:root=data_03002818;{register U32 bias_offset __asm__("r0")=0x56d;register U8 *bias_field __asm__("r1");register U32 baseline_offset __asm__("r3");register S16 *baseline_field __asm__("r0");register int baseline_value __asm__("r0"),bias_value __asm__("r1");
 __asm__("" : "+r"(bias_offset));bias_field=root+bias_offset;__asm__("" : "+r"(bias_field));baseline_offset=0x566;__asm__("" : "+r"(baseline_offset));baseline_field=(S16*)(root+baseline_offset);__asm__("" : "+r"(baseline_field));__asm__("mov r5,#0\n\tldrsh %0,[%1,r5]" : "=r"(baseline_value) : "0"(baseline_field), "m"(*baseline_field) : "r5", "cc");bias_value=*bias_field;y=baseline_value+bias_value;}
 if((U32)(x-1)<=238 && y>0 && y<=179)Position(gMenuRecordList.records,B(root,0x569),(U8)x,(U8)y);
 else Position(gMenuRecordList.records,B(data_03002818,0x569),(U8)x,200);
 }
 }
 }
 if(B(data_03002818,0x95e)&2)DECOR_A(data_08393EE2,168,94,0);
 mode=B(data_03002818,0x95e)&12;if(mode==4)DECOR_B(data_08393EEA,148,122,1);else if(mode==8)DECOR_B(data_08393EFE,148,122,1);
 switch(B(data_03002818,0x1d04)){
 case 1:{U32 slide_delta=(B(data_03002818,0x1d07)&15)>>2;DECOR_B(data_08393E9E,80-slide_delta,48,10);DECOR_B(data_08393EA6,(slide_delta+=220),48,10);break;}
 case 2:{U32 slide_delta=(B(data_03002818,0x1d07)&15)>>2;DECOR_B(data_08393EA6,(slide_delta+=220),48,10);break;}
 case 3:{U32 slide_delta=(B(data_03002818,0x1d07)&15)>>2;DECOR_A(data_08393E9E,8-slide_delta,48,10);DECOR_A(data_08393EA6,(slide_delta+=164),48,10);break;}
 case 4:{U32 slide_delta=(B(data_03002818,0x1d07)&15)>>2;DECOR_B(data_08393E9E,4-slide_delta,0,10);DECOR_B(data_08393EA6,(slide_delta+=178),0,10);break;}
 case 5:{U32 slide_delta=(B(data_03002818,0x1d07)&15)>>2;DECOR_B(data_08393E9E,4-slide_delta,0,10);break;}
 case 6:{U32 slide_delta=(B(data_03002818,0x1d07)&15)>>2;DECOR_B(data_08393E9E,120-slide_delta,142,10);DECOR_B(data_08393EA6,(slide_delta+=220),142,10);break;}
 case 7:{U32 slide_delta=(B(data_03002818,0x1d07)&15)>>2;DECOR_B(data_08393E9E,164-slide_delta,60,10);DECOR_B(data_08393EA6,(slide_delta+=220),60,10);break;}
 case 8:{U32 slide_delta=(B(data_03002818,0x1d07)&15)>>2;DECOR_A(data_08393E9E,8-slide_delta,48,10);break;}
 }
 if(B(data_03002818,0x1d05))DECOR_B(data_08393EAE,60,62,1);
 switch(B(data_03002818,0x1d06)){
 case 1:DECOR_B(data_08393EBC,200,8,1);break;
 case 2:DECOR_B(data_08393EBC,100,62,1);break;
 case 3:DECOR_B(data_08393EBC,132,62,1);break;
 case 4:DECOR_B(data_08393EBC,212,0,1);break;
 case 5:DECOR_A(data_08393EBC,96,48,3);break;
 }
 {U8 *lcd_root=data_03002818;U32 lcd_mode=B(lcd_root,0x44d);
 if(lcd_mode==0){SHADOW(12,H(lcd_root,0x994));SHADOW(10,H(lcd_root,0x996));SHADOW(16,H(lcd_root,0x998));SHADOW(14,H(lcd_root,0x99a));}
 else if(lcd_mode==1){SHADOW(12,H(lcd_root,0xc04));SHADOW(10,H(lcd_root,0xc06));SHADOW(16,H(lcd_root,0xc08));SHADOW(14,H(lcd_root,0xc0a));}
 else if(lcd_mode==2){SHADOW(10,H(lcd_root,0x124e));SHADOW(16,H(lcd_root,0x1250));SHADOW(14,H(lcd_root,0x1252));}
 }
 B(data_03002818,0x1d07)=B(data_03002818,0x1d07)+1;
}
