typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef unsigned int u32;
extern u8 *gSceneContext;
extern u8 gPanelDescriptors[];
extern u32 ResolvePanelTile(void *,int,u32);
extern int ResolveMenuSelection(void *,int);
extern int SignedRemainder(int,int);
extern void BiosCpuFastSet(const void *,void *,u32);
extern void DrawText(void *,void *,const void *,u32,u32);
void CoreRegion_00040B70(u32 slot,u32 selection)
{
 u8 *buffer;
 register u8 *buffer_field asm("r1");
 register u8 *flags_field asm("r0");
 u8 *root=gSceneContext;
 u32 stride=204*slot;
 register u8 *definition_base asm("r2")=root+0xa1c;
 u8 *definition=*(u8 **)(definition_base+stride);
 u32 descriptor_stride=76**(u16 *)(root+stride+0x984);
 u8 *descriptor=gPanelDescriptors+descriptor_stride;
 s8 *width_field=(s8 *)(descriptor+74);
 u16 width=*width_field;
 u32 panel_offset=0x954+stride;
 register int selected_row asm("r5");
 u32 zero;
 u32 selected_id;
 register u32 flags asm("r2");
 register u32 show_mask asm("r1");
 u32 tile=(u16)ResolvePanelTile(root+panel_offset+120,(selected_row=(int)(selection<<24),selected_row>>=24),width);
 buffer_field=gSceneContext+0x964;
 buffer=*(u8 **)(buffer_field+stride)+32*tile;
 zero=0;
 BiosCpuFastSet(&zero,buffer,0x01000000|((u32)width<<4));
 selected_id=(u16)ResolveMenuSelection(gSceneContext+panel_offset+120,selected_row);
 flags_field=gSceneContext+0x99c;
 flags_field=*(u8 **)(flags_field+stride);
 show_mask=128;
 flags=flags_field[8];
 if(flags&show_mask) {
  if(flags&=8) {
   register u8 **marker_field asm("r1");
   int marker_offset;
   register u8 *base asm("r5");
   s8 *pitch_field;
   register int pitch asm("r4");
   register u8 *marker asm("r1");
   register int marker_delta asm("r0");
   marker_field=(u8 **)(gPanelDescriptors+28+descriptor_stride);
   marker_offset=2**width_field+2;
   base=*marker_field;
   base+=marker_offset;
   pitch_field=(s8 *)(descriptor+54);
   pitch=*pitch_field;
   base+=2*((*((s8 *)(descriptor+73))+1)*pitch);
   pitch*=2;
   asm("" : "+r" (base), "+r" (pitch));
   marker_delta=SignedRemainder(selected_id,*((s8 *)(descriptor+75))>>1);
   marker_delta*=pitch;
   marker_delta*=2;
   marker=base+marker_delta;
   *(u16 *)marker=0xd00b;
   *(u16 *)(marker+2**pitch_field)=0xd00c;
  } else {
   register u8 **marker_field asm("r1");
   s8 *pitch_field;
   register int pitch asm("r5");
   register u8 *base asm("r4");
   register int row_delta asm("r0");
   register u8 *marker asm("r1");
   register int marker_delta asm("r0");
   marker_field=(u8 **)(gPanelDescriptors+28+descriptor_stride);
   pitch_field=(s8 *)(descriptor+54);
   pitch=*pitch_field;
   row_delta=*((s8 *)(descriptor+73))+1;
   row_delta*=pitch;
   row_delta*=2;
   base=*marker_field;
   base+=row_delta;
   pitch*=2;
   asm("" : "+r" (base), "+r" (pitch));
   marker_delta=SignedRemainder(selected_id,*((s8 *)(descriptor+75))>>1);
   marker_delta*=pitch;
   marker_delta*=2;
   marker=base+marker_delta;
   *(u16 *)marker=0xd00b;
   *(u16 *)(marker+2**pitch_field)=0xd00c;
  }
 }
 {
  void *caption=*(void **)(*(u8 **)(definition+24)+20*selected_id+8);
  DrawText(gSceneContext+0xc4c,buffer,caption,0,1);
 }
}
