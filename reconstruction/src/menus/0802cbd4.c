typedef unsigned char u8;
typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;
struct Unit {u8 unknown0[9];u8 level,experience;u8 unknown11[13];u16 current_hp,max_hp,current_mp,max_mp;u8 unknown32[182];u16 value214;};
struct Panel {u8 unknown0[6];s16 y;u8 unknown8[4];struct Unit *unit;u16 flags;u8 unknown18[6];u8 parts,index;u16 part_bytes;void *graphics,*vram,*overlay;u8 unknown40[768];u16 map[119];u8 unknown1046[274];u8 first_glyphs[128],second_glyphs[128];};
struct Assets {u8 unknown0[20];u8 *map;};
extern void *gCopyMethod,*gClearMethod;
extern u8 gPanelPalette[],gPanelAccent[];
extern const u16 data_083BD948[68], data_083BD78C[119];
extern u8 *gPanelStorage;
extern struct Assets gPanelAssets;
typedef char FirstGlyphOffset[(u32)&((struct Panel *)0)->first_glyphs==1320?1:-1];
extern u32 HasAlternatePanel(struct Unit *);
extern void ResetAlternatePanel(struct Panel *);
extern const u8 *GetPalette(u32);
extern const u8 *GetSubpalette(u32);
extern void CopyData(void *,const void *,u32,void *);
extern void ClearData(void *,u32,void *);
extern u32 ReadPanelUnitProperty(struct Unit *,u8);
extern void GetPanelMetrics(struct Panel *,struct Unit *,u16 *,u16 *);
extern void BuildMetricGlyphs(void *,u16,u32);
extern void *GetTransferContext(void);
extern void CopyToVram(void *,const void *,void *,u32);
extern void DrawPanelValue(u16 *,u16,u32,u32);
extern void DrawPanelSmallValue(u16 *,u16,u32,u32);
extern void AddUnitDecoration(u16 *,struct Unit *);
extern void AddPanelDecoration(u16 *);
extern void CopyPanelMap(void *,const void *,void *,u32,u32,u32,u32);
extern u32 GetUnitGraphicsBytes(struct Unit *);
extern u32 Remainder(u32,u32);
extern u32 Quotient(u32,u32);
extern void *GetUnitOverlay(struct Unit *);
extern void DecodeUnitGraphics(void *,struct Unit *);
extern u32 HasStatusBit15(struct Unit *);
extern u32 GetUnitPaletteId(struct Unit *,u32);
extern void DecodeUnitPalette(void *,u8);
void TaskConstructor45_0002CBD4(struct Panel *panel,u8 flags)
{
 u16 *map=panel->map;
 struct {u16 first,second;} metrics;
 u8 *first_glyphs; /* Same actual field in both mutually exclusive arms. */
 if((u8)HasAlternatePanel(panel->unit)) {
  register u32 palette __asm__("r4");
  u32 tile_mask;
  u16 *entry;
  int count;
  struct Unit *unit;
  register u16 *second_output __asm__("r8");
  u8 *second_glyphs;
  void **copy_slot;
  ResetAlternatePanel(panel);
  /* The original retains the slot address before palette callbacks,
   * but reads the slot contents after each callback. */
  copy_slot=&gCopyMethod;
  __asm__("" : "+r"(copy_slot));
  CopyData(gPanelPalette,GetPalette(10),32,*copy_slot);
  CopyData(gPanelPalette+88,GetSubpalette(23)+24,2,*copy_slot);
  ClearData(map,238,gClearMethod);
  map=panel->map+51;
  CopyData(map,data_083BD948,136,*copy_slot);
  palette=13;
  /* Native R4 retains the bank through the property call and tile loop. */
  __asm__("" : "+r"(palette));
  switch(ReadPanelUnitProperty(panel->unit,1)) {case 20:palette=14;break;case 22:palette=15;break;}
  unit=panel->unit;
  second_output=({
   register u16 *actual_address __asm__("r0");
   /* Owned native CC7A/CC7C address producer. This computes a pointer,
    * never an OUT value. Full proof requires 16B frame and metrics SP12/14. */
   __asm__("mov %0, #14\n\tadd %0, sp" : "=l"(actual_address)
       : : "cc");
   actual_address;
  });
  /* Preserve the actual second OUT address across both glyph calls. */
  __asm__("" : "+r"(second_output));
  second_glyphs=({
   register u32 address __asm__("r1")=1448;
   /* The original first forms a byte offset, then adds the panel base
    * destructively in that same short R1 interval. */
   __asm__("" : "+r"(address));
   address += (u32)panel;
   __asm__("" : "+r"(address));
   (u8 *)address;
  });
  tile_mask=0xfff;
  /* Native mask and bank are prepared before the tile iterator. */
  __asm__("" : "+r"(tile_mask));
  palette <<= 12;
  __asm__("" : "+r"(palette));
  entry=map+34;
  count=5;
  do {
   register u32 loaded __asm__("r1")=*entry;
   register u32 updated __asm__("r0")=tile_mask;
   /* The original keeps the loaded halfword separate from the working mask. */
   __asm__("" : "+r"(updated) : "r"(loaded));
   updated &= loaded;
   __asm__("" : "+r"(updated));
   updated += palette;
   __asm__("" : "+r"(updated));
   *entry=updated;
   entry++;
   count--;
  }while(count>=0);
  /* Native CCA4..CCA8 computes the real first glyph field, offset1320. */
  __asm__("mov r2, #165\n\tlsl r2, r2, #3\n\tadd %0, %1, r2"
      : "=l"(first_glyphs) : "l"(panel) : "r2", "cc");
  GetPanelMetrics(panel,unit,&metrics.first,second_output);
  BuildMetricGlyphs(first_glyphs,metrics.first,416);
  BuildMetricGlyphs(second_glyphs,({
   register u16 *address __asm__("r4")=second_output;
   /* Native's short address borrow after the first glyph call. This is
    * tested independently of the rejected first-glyph R2/R5 producer. */
   __asm__("" : "+r"(address));
   *address;
  }),608);
 } else {
  struct Unit *unit;
  u16 *second_output;
  void **copy_slot;
  CopyToVram(GetTransferContext(),({
   register u8 *base __asm__("r1")=gPanelStorage;
   register u32 offset __asm__("r2");
   /* Actual CCDC..CCE2 base load, then unchanged byte offset and ADD. */
   __asm__("" : "+r"(base));
   offset=0xbdc;
   __asm__("add %0, %0, %1" : "+l"(base) : "l"(offset) : "cc");
   base;
  }),(void *)0x06009740,32);
  copy_slot=&gCopyMethod;
  __asm__("" : "+r"(copy_slot));
  CopyData(gPanelPalette+88,GetPalette(12)+24,2,*copy_slot);
  CopyData(map,data_083BD78C,238,*copy_slot);
  DrawPanelValue(map,panel->unit->current_hp,42,1);
  DrawPanelValue(map,panel->unit->max_hp,46,0);
  DrawPanelValue(map,panel->unit->current_mp,59,1);
  DrawPanelValue(map,panel->unit->max_mp,63,0);
  DrawPanelSmallValue(map,panel->unit->value214,77,1);
  DrawPanelSmallValue(map,panel->unit->level,87,0);
  DrawPanelSmallValue(map,panel->unit->experience,91,0);
  /* Native CD74..CD78 computes the same real field using dead R4 scratch. */
  __asm__("mov r4, #165\n\tlsl r4, r4, #3\n\tadd %0, %1, r4"
      : "=l"(first_glyphs) : "l"(panel) : "r4", "cc");
  unit=panel->unit;
  second_output=&metrics.second;
  /* Preserve the actual second OUT address across both glyph calls. */
  __asm__("" : "+r"(second_output) : "r"(unit));
  GetPanelMetrics(panel,unit,&metrics.first,second_output);
  BuildMetricGlyphs(first_glyphs,metrics.first,416);
  BuildMetricGlyphs(panel->second_glyphs,*second_output,608);
  AddUnitDecoration(map,panel->unit);
  if(panel->flags&2)AddPanelDecoration(map);
 }
 CopyPanelMap(GetTransferContext(),panel->map,gPanelAssets.map+panel->y*64,17,7,34,64);
 if(flags&1) {
  u16 bytes;
  struct Unit *unit;
  void *palette;
  bytes=GetUnitGraphicsBytes(panel->unit);
  if((u16)Remainder(bytes,6)==0) {panel->part_bytes=Quotient(bytes,6);panel->parts=6;}
  else {panel->part_bytes=bytes>>2;panel->parts=4;}
  panel->index=0;
  panel->graphics=gPanelStorage+0xf9c;
  panel->vram=(void *)0x06014800;
  panel->overlay=GetUnitOverlay(panel->unit);
  DecodeUnitGraphics(gPanelStorage+0xf9c,panel->unit);
  palette=gPanelStorage+0x1f9c;
  unit=panel->unit;
  DecodeUnitPalette(palette,GetUnitPaletteId(unit,(u8)HasStatusBit15(unit)==0));
 }
}

