typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef unsigned int u32;
extern u8 *gMenuRoot;
extern u8 gDisplay[];
/* Native item definition: 32-byte row, name H0 and detail H6. */
struct RecordDefinition { u16 name; u8 unknown02[4]; u16 detail; u8 unknown08[24]; };
typedef char record_stride[sizeof(struct RecordDefinition)==32?1:-1];
typedef char record_detail_offset[(u32)&((struct RecordDefinition*)0)->detail==6?1:-1];
extern struct RecordDefinition gRecords[];
extern const void *gNames[];
extern void DecodeIcon(void *,u32);
extern u32 ResolveRow(void *,int);
extern int SignedRemainder(int,int);
extern void CopyTiles(const void *,void *,u32);
extern void DrawText(void *,void *,const void *,u32,u32);
extern u32 TextWidth(const void *);
extern void ClearTiles(void *,u32);
extern void DrawNumber(void *,void *,u32,u32,u32);
extern u32 RecordPalette(u32);
extern u32 RecordProperty(u32,u32);
extern u32 RecordDetail(u32,u32);
extern const void *gSpecialLabel;
extern void SetRowPalette(void *,u32,u32,u32);
void RenderRecordDetailRow(u8 *panel,u32 identifier,u32 number_a,u32 number_b,u32 mode,u32 row,u32 style)
{
 u16 icon[64];
 u16 record_id=identifier;
 u8 value_a=number_a;
 u8 value_b=number_b;
 int detail_mode=(u8)mode;
 u16 row_index=row;
 u8 text_style=style;
 u16 selected;
 u8 *buffer;
 struct RecordDefinition *record;
 u16 used;
 u8 *number_buffer;
 register u8 **cell asm("r9");
 register u8 *panel_view asm("r2");
 register u32 scaled asm("r0");
 register u8 *display asm("r1");
 /* Preserve the actual incoming panel value across icon decoding and the
  * later row-palette call; keep the original formal, not a new hard-reg copy. */
 asm("" : "+r" (panel));
 DecodeIcon(icon,record_id);
 selected=ResolveRow(panel,(s8)row_index);
 scaled=SignedRemainder(selected,panel[22]+1);
 panel_view=panel;
 asm("" : "+r" (panel_view));
 scaled=(u32)(scaled*panel_view[21])<<17;
 asm("" : "+r" (scaled));
 display=gDisplay;
 asm("" : "+r" (display));
 scaled >>= 16;
 {
  register u32 tile_origin asm("r3")=*(u16 *)(panel_view+28);
  /* Original H28 is a separate initialized short-lived value, not the base. */
  asm("" : "+r" (tile_origin));
  buffer=*(u8 **)(display+16)+32*(scaled+tile_origin);
 }
 CopyTiles(icon,buffer,64);
 {
  register u8 **first_cell asm("r4")=&gMenuRoot;
  /* Actual short first-root value and long retained root cell. */
  asm("" : "+r" (first_cell));
  cell=first_cell;
  asm("" : "+r" (cell));
  DrawText(*first_cell+0x39f4,buffer+128,gNames[({
  register struct RecordDefinition *table asm("r2")=gRecords;
  /* The native table base is defined before scaling the actual record ID.
   * Keep this inside the real name argument, after the names-table base. */
  asm("" : "+r" (table));
  {
   register u32 ordinal asm("r3")=record_id;
   /* Original R3 is the unscaled ID, ending at the 32-byte row scale. */
   asm("" : "+r" (ordinal));
   {
    register u32 byte_offset asm("r4")=ordinal<<5;
    /* Original R4 is first the actual byte offset, then the row address. */
    asm("" : "+r" (byte_offset));
    byte_offset+=(u32)table;
    record=(struct RecordDefinition *)byte_offset;
   }
  }
  record->name;
 })],text_style,1);
 }
 used=TextWidth(gNames[record->name])+2;
 ClearTiles(buffer+64*used,(u16)(2*(13-used)));
 {
  register u32 number_offset asm("r0")=832;
  /* Real byte displacement, ending when the number buffer is formed. */
  asm("" : "+r" (number_offset));
  number_buffer=buffer+number_offset;
 }
 ClearTiles(number_buffer,4);
 if(RecordProperty(record_id,3)!=30){
  register u8 **active_cell asm("r1")=cell;
  /* Native first branch: R1 observes the retained cell, then is reused
   * for the number destination after the font context has been formed. */
  asm("" : "+r" (active_cell));
  {
   u8 *root=*active_cell;
   register u32 font_offset asm("r2")=0x39f4;
   /* Native context offset is consumed before R2 becomes the number. */
   asm("" : "+r" (font_offset));
   DrawNumber(root+font_offset,number_buffer,value_a,2,text_style);
  }
 } else {
  register u8 **active_cell asm("r3")=cell;
  /* Native special-label branch uses its own short R3 observation. */
  asm("" : "+r" (active_cell));
  {
   u8 *root=*active_cell;
   register u32 font_offset asm("r1")=0x39f4;
   /* Native context offset ends before R1 becomes the label cell/destination. */
   asm("" : "+r" (font_offset));
   DrawText(root+font_offset,number_buffer,gSpecialLabel,text_style,({
    register u32 reset asm("r3")=1;
    /* Actual fifth argument: R3 holds one until the SP+0 store, before
     * the same register receives the style argument from R7. */
    asm("" : "+r" (reset));
    reset;
   }));
  }
 }
 DrawNumber(gMenuRoot+0x39f4,buffer+1024,value_b,2,text_style);
 switch(detail_mode){
 case 0:
  break;
 case 1: {
  u32 detail=RecordDetail(gMenuRoot[0x4bfb],record_id);
  DrawNumber(gMenuRoot+0x39f4,buffer+1152,detail,6,text_style);
  break;
 }
 case 2:
  DrawNumber(gMenuRoot+0x39f4,buffer+1152,gRecords[record_id].detail,6,text_style);
  break;
 default:
  break;
 }
 SetRowPalette(panel,(u8)row_index,(u8)selected,(u8)(RecordPalette(record_id)+13));
}
