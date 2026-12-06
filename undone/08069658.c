typedef unsigned char u8;typedef signed char s8;typedef unsigned short u16;typedef signed short s16;typedef unsigned int u32;typedef signed int s32;
typedef struct {u16 held,pressed,repeated;} InputState;
typedef struct {u8 unknown0[12];u8 width,height;u8 unknown14[2];u32 vram;void *source;} Graphics;
typedef struct {u8 unknown0[0x1f64];u32 money;} GameState;
extern u8 *Scene __asm__("0x0200f428");extern InputState Input __asm__("0x03000000");extern Graphics Gfx __asm__("0x030008b0"),Render __asm__("0x03000990");extern GameState Game __asm__("0x02000000");extern u8 MessageState[] __asm__("0x020020d0");extern volatile u16 DisplayControl __asm__("0x04000000");extern u8 ItemCatalog[] __asm__("0x0851d180");extern char *Names[] __asm__("0x08526680");
typedef struct {u8 unknown0[0x44f1];u8 pages[6];u8 cursors[6];} ScenePages;
enum {PARENT=0xcd4,DIALOG=0xcd8,RECORD=0x1494,PANE=0x14f4,VIEW=0x1a88,QUANTITY=0x395c,MODAL=0x39f4,CALLBACK=0x4418,CALLBACK_ARG=0x441c,CALLBACK_MODE=0x4420,CALLBACK2=0x4424,CALLBACK2_ARG=0x4428,CALLBACK2_MODE=0x442c,NEXT=0x446c,COUNT=0x446d,CATEGORIES=0x4470,ITEM=0x44ec,ROW=0x44ee,TAB=0x44f0,PAGES=0x44f1,CURSORS=0x44f7,COST=0x4500,ITEMS=0x4504,DETAIL_A=0x4af4,DETAIL_B=0x4b9c,SLIDE=0x4bf8,MENU_VISIBLE=0x4bf9,CATEGORY=0x4bfb,TEXT_BASE=0x4bfd,SELECTED_TAB=0x4bff,INPUT_ACTIVE=0x4c03,DRAW_ACTIVE=0x4c04,DIRTY=0x4c05,FULLSCREEN=0x4c06};
#define OBJECT(offset) (Scene+(offset))
#define BYTE(offset) (*(u8*)OBJECT(offset))
#define HALF(offset) (*(u16*)OBJECT(offset))
#define SIGNED_HALF(offset) (*(s16*)OBJECT(offset))
#define WORD(offset) (*(u32*)OBJECT(offset))
void QuantityMode(void*,u32) __asm__("RetailCall_0802ab4c");void DescriptionMode(void*,u32) __asm__("RetailCall_0806fe18");void PositionA(void*,s32,s32) __asm__("RetailCall_0806f050");void PositionB(void*,s32,s32) __asm__("RetailCall_0806f33c");void EnableA(void*,u32) __asm__("RetailCall_0806f0d4");void EnableB(void*,u32) __asm__("RetailCall_0806f3c0");void DialogMode(void*,u32) __asm__("RetailCall_0802b53c");u8 DialogState(void*) __asm__("RetailCall_0802b548");void MenuInit(void*,u32,u32,u32,u32,u32,u32) __asm__("RetailCall_0802a1fc");void MenuBind(void*,void*,u32,u32) __asm__("RetailCall_0802b368");u8 MenuReady(void*) __asm__("RetailCall_08017180");void MenuSetup(void*,u32,u32) __asm__("RetailCall_08070120");void CategoryInit(void*,Graphics*,u32,u32,u32,u32) __asm__("RetailCall_0806ec20");void CategorySet(void*,u32) __asm__("RetailCall_0806ed30");u8 CategoryIndex(void*) __asm__("RetailCall_0806efe4");void SelectCategory(u8,u8,u8) __asm__("RetailCall_0806e298");void CategoryFinalize(void*) __asm__("RetailCall_0806ee98");void ConsumeInput(InputState*) __asm__("RetailCall_080023d0");void CategoryMove(void*,u32) __asm__("RetailCall_0806efa8");void Sound(u32) __asm__("RetailCall_08141540");void CancelMenu(u8*) __asm__("RetailCall_0806b4c4");void RowSet(void*,u8) __asm__("RetailCall_08017fb0");void RowMove(void*,u32) __asm__("RetailCall_08017fbc");void Refresh(void) __asm__("RetailCall_0806e528");void PageMove(s16,u8,u32) __asm__("RetailCall_0806e170");u8 SelectedRow(void*,s8) __asm__("RetailCall_08017b68");void SetItemA(void*,u16) __asm__("RetailCall_0806f0d8");void SetItemB(void*,u16) __asm__("RetailCall_0806f3c4");u8 DescriptionState(void*) __asm__("RetailCall_0806fe14");u32 ItemProperty(u32,u32) __asm__("RetailCall_080ca7a4");void OpenItemView(void*,u16,Graphics*,Graphics*) __asm__("RetailCall_08019a8c");void Rectangle(u32,u32,u32,u32) __asm__("RetailCall_0802a2c0");void MenuTick(void*,u32,u32,u32,void*,u32) __asm__("RetailCall_08029f7c");void ListTick(void*) __asm__("RetailCall_0806b274");void PaneMode(void*,u32) __asm__("RetailCall_08017d18");u32 Price(u8,u16) __asm__("RetailCall_080cbc14");u32 Divide(u32,u32) __asm__("RetailCall_08142ab0");void QuantityInit(void*,void*,u32,u32,u8,u32,u32) __asm__("RetailCall_0802a5cc");u8 QuantityState(void*) __asm__("RetailCall_0802ab54");u8 Quantity(void*) __asm__("RetailCall_0802ab5c");void MenuClose(void*,u32) __asm__("RetailCall_0802a290");void MenuRestore(void*) __asm__("RetailCall_0806e48c");void DescriptionInit(void*,u16,void*,Graphics*,Graphics*,u16,u32,u32) __asm__("RetailCall_0806f7b8");void CategoryClose(void*) __asm__("RetailCall_0806eff0");void Register(void*,u32,void(*)(u32,u8*)) __asm__("RetailCall_08006adc");void Parent(u32,u8*) __asm__("Parent_08068c10");s8 Confirmation(void) __asm__("RetailCall_08013380");void *InventoryBank(u16,u32*) __asm__("RetailCall_080cb210");s32 AddItem(u16,u8) __asm__("RetailCall_080ca900");void MessageBegin(u32,Graphics*,u32,u32,u32) __asm__("RetailCall_08029f18");void Message(void*,u32) __asm__("RetailCall_0802b554");void ConfirmationDraw(Graphics*,Graphics*,u32,u32) __asm__("RetailCall_0802b2a8");void ConfirmationInit(void*,Graphics*,Graphics*,u16,u16,u32,u32) __asm__("RetailCall_0802b164");u16 ViewReady(void) __asm__("RetailCall_08011860");void ConfirmationMode(u32) __asm__("RetailCall_0801339c");void ModalInit(void*,u32,u32,Graphics*,Graphics*,u32,u32,u32,u32,u32) __asm__("RetailCall_0801174c");u8 ItemKind(u16) __asm__("RetailCall_080cbd34");void CpuSet(const void*,void*,u32) __asm__("RetailCall_0814186c");u8 ItemStat(u8,u16) __asm__("RetailCall_080cb5a8");void DrawStat(Graphics*,u32,u32,u8,u8,u8) __asm__("RetailCall_080701bc");u32 TextWidth(char*) __asm__("RetailCall_080161bc");void DrawName(Graphics*,u32,u16,u8,u32) __asm__("RetailCall_080702e8");u8 SlideA(void*,s32) __asm__("RetailCall_0806f1ec");u8 SlideB(void*,s32) __asm__("RetailCall_0806f46c");void MenuDraw(void*) __asm__("RetailCall_08016234");void TickA(void*) __asm__("RetailCall_0806f0dc");void TickB(void*) __asm__("RetailCall_0806f3c8");void TickGlobal(void) __asm__("RetailCall_0806eb08");void TickQuantity(void*) __asm__("RetailCall_0802a6a0");void DescriptionTick(void*,u16) __asm__("RetailCall_0806f8dc");
extern void Primary(void) __asm__("Callback_0806b228"),Secondary(void) __asm__("Callback_0806b460"),MenuCallback(void) __asm__("Callback_0806b338");
/* These repeated phases keep their original snapshots and callback reloads. */
#define SYNC_ITEM() do{u8 category;BYTE(ROW)=SelectedRow(OBJECT(0x14c0),(s8)BYTE(0x14f1));HALF(ITEM)=HALF(ITEMS+BYTE(ROW)*4);SetItemA(OBJECT(DETAIL_A),HALF(ITEM));SetItemB(OBJECT(DETAIL_B),HALF(ITEM));category=CategoryIndex(OBJECT(CATEGORIES));BYTE(PAGES+category)=HALF(0x14da);category=CategoryIndex(OBJECT(CATEGORIES));BYTE(CURSORS+category)=BYTE(0x14f1);}while(0)
#define APPLY_CATEGORY() do{u8 selected=CategoryIndex(OBJECT(CATEGORIES));u8 *owner=Scene;u8 page=owner[PAGES+CategoryIndex(owner+CATEGORIES)];u8 *second_owner=Scene;u8 cursor=second_owner[CURSORS+CategoryIndex(second_owner+CATEGORIES)];SelectCategory(selected,page,cursor);}while(0)
#define INIT_MENU() do{MenuInit(OBJECT(RECORD),1,0,26,11,192,1);MenuBind(OBJECT(RECORD),OBJECT(0xb54),0,12);}while(0)
/* Purchase decisions, inventory mutation and debit stay in one complete frame.
 * Numeric pane offsets are physical identities with unresolved wider roles. */
void SceneNestedState_00069658(u32 unused,u8 *state)
{
 u16 fill_a,fill_b,fill_c,fill_d;
 switch(*state){
 case 0:{u8 index;BYTE(FULLSCREEN)=0;BYTE(DRAW_ACTIVE)=1;QuantityMode(OBJECT(QUANTITY),8);DescriptionMode(OBJECT(VIEW),4);PositionA(OBJECT(DETAIL_A),-15,11);PositionB(OBJECT(DETAIL_B),30,11);EnableA(OBJECT(DETAIL_A),0);EnableB(OBJECT(DETAIL_B),0);BYTE(SLIDE)=0;BYTE(MENU_VISIBLE)=0;for(index=0;index<=5;++index){((ScenePages*)Scene)->pages[index]=0;((ScenePages*)Scene)->cursors[index]=0;}DialogMode(OBJECT(DIALOG),6);*state=1;break;}
 case 1:if(!DialogState(OBJECT(DIALOG)))*state=20;break;
 case 20:INIT_MENU();*state=21;break;
 case 21:if(MenuReady(OBJECT(RECORD))){BYTE(MENU_VISIBLE)=1;MenuSetup(OBJECT(RECORD),832,838);*state=22;}break;
 case 22:{
  u8 *owner;
  CategoryInit(OBJECT(CATEGORIES),&Gfx,2,0,15,9);CategorySet(OBJECT(CATEGORIES),BYTE(CATEGORY));BYTE(CATEGORIES)=BYTE(SELECTED_TAB);APPLY_CATEGORY();CategoryFinalize(OBJECT(CATEGORIES));
  owner=Scene;*(u16*)(owner+CALLBACK_MODE)=2;*(u32*)(owner+CALLBACK)=(u32)Primary;*(u32*)(owner+CALLBACK_ARG)=(u32)state;*(u16*)(owner+CALLBACK2_MODE)=256;*(u32*)(owner+CALLBACK2)=(u32)Secondary;*(u32*)(owner+CALLBACK2_ARG)=(u32)state;EnableA(owner+DETAIL_A,1);EnableB(OBJECT(DETAIL_B),1);*state=200;BYTE(NEXT)=23;break;
 }
 case 23:{
  u16 repeated;u32 modifier_left;u8 *owner;
  BYTE(INPUT_ACTIVE)=1;repeated=Input.repeated;modifier_left=repeated&32;
  if(modifier_left){u8 before=CategoryIndex(OBJECT(CATEGORIES));ConsumeInput(&Input);CategoryMove(OBJECT(CATEGORIES),32);if(before!=CategoryIndex(OBJECT(CATEGORIES))){Sound(101);APPLY_CATEGORY();BYTE(SELECTED_TAB)=BYTE(CATEGORIES);BYTE(DIRTY)=0;}goto update_list;}
  if(repeated&16){u8 before=CategoryIndex(OBJECT(CATEGORIES));ConsumeInput(&Input);CategoryMove(OBJECT(CATEGORIES),16);if(before!=CategoryIndex(OBJECT(CATEGORIES))){Sound(101);APPLY_CATEGORY();BYTE(SELECTED_TAB)=BYTE(CATEGORIES);BYTE(DIRTY)=modifier_left;}goto update_list;}
  if(Input.pressed&2){CancelMenu(state);goto update_list;}
  if(Input.held&512){
   if(repeated&64){
    s32 moved=0;
    if((BYTE(COUNT)<=4&&BYTE(0x14f1)!=0)||(SIGNED_HALF(0x14da)==0&&BYTE(0x14f1)!=0)){
     RowSet(OBJECT(PANE),0);RowMove(OBJECT(PANE),64);Refresh();Sound(109);
    }else if(BYTE(COUNT)>4){
     s16 previous=HALF(0x14da),page=previous-4;
     if(page<0)page=0;
     if(previous!=page){Sound(109);PageMove(page,BYTE(0x14f1),1);BYTE(DIRTY)=0;moved=1;}
     if(!moved)goto update_list;
    }else goto update_list;
    SYNC_ITEM();goto update_list;
   }
   if(repeated&128){
    s32 moved=0;
    if(BYTE(COUNT)<=4&&BYTE(0x14f1)!=BYTE(COUNT)-1){RowSet(OBJECT(PANE),(u8)(BYTE(COUNT)-1));goto down_row;}
    if(SIGNED_HALF(0x14da)==BYTE(COUNT)-4&&BYTE(0x14f1)!=3){RowSet(OBJECT(PANE),3);
     down_row:RowMove(OBJECT(PANE),128);Refresh();Sound(109);
    }else if(BYTE(COUNT)>4){s16 previous=HALF(0x14da),page=previous+4;if(page>BYTE(COUNT)-4)page=BYTE(COUNT)-4;if(previous!=page){Sound(109);PageMove(page,BYTE(0x14f1),1);BYTE(DIRTY)=0;moved=1;}if(!moved)goto update_list;}
    else goto update_list;
    SYNC_ITEM();goto update_list;
   }
  }
  if(Input.pressed&4){
   u8 description;
   BYTE(DRAW_ACTIVE)=0;description=DescriptionState(OBJECT(VIEW));if(description==1){DescriptionMode(OBJECT(VIEW),4);BYTE(PARENT)=description;}else BYTE(PARENT)=0;
   owner=Scene;OpenItemView(owner,(u16)ItemProperty(*(u16*)(owner+ITEM),1),&Gfx,&Render);BYTE(0x1479)=23;Rectangle(2,2,26,6);*state=140;goto update_list;
  }else{
   u16 previous=HALF(0x14da);u8 selected;
   if(BYTE(COUNT)<=4)MenuTick(OBJECT(RECORD),1,0,0,OBJECT(CALLBACK),2);else MenuTick(OBJECT(RECORD),0,(u32)MenuCallback,0,OBJECT(CALLBACK),2);
   selected=SelectedRow(OBJECT(0x14c0),(s8)BYTE(0x14f1));
   if(HALF(ITEMS+selected*4)==HALF(ITEM)&&BYTE(ROW)==selected)goto update_list;
   BYTE(ROW)=selected;HALF(ITEM)=HALF(ITEMS+BYTE(ROW)*4);Refresh();SetItemA(OBJECT(DETAIL_A),HALF(ITEM));SetItemB(OBJECT(DETAIL_B),HALF(ITEM));selected=CategoryIndex(OBJECT(CATEGORIES));BYTE(PAGES+selected)=HALF(0x14da);selected=CategoryIndex(OBJECT(CATEGORIES));BYTE(CURSORS+selected)=BYTE(0x14f1);if(previous!=SIGNED_HALF(0x14da))BYTE(DIRTY)=0;
  }
  update_list:ListTick(OBJECT(0x14c0));break;
 }
 case 40:PaneMode(OBJECT(PANE),0);BYTE(MENU_VISIBLE)=0;BYTE(INPUT_ACTIVE)=0;*state=220;BYTE(NEXT)=41;break;
 case 41:{
  u32 price=Price(BYTE(CATEGORY),HALF(ITEM));u32 affordable=Divide(Game.money,price);u32 maximum;
  if(affordable>99)affordable=99;maximum=99-BYTE(ITEMS+2+BYTE(ROW)*4);if(maximum>affordable)maximum=affordable;
  QuantityInit(OBJECT(QUANTITY),OBJECT(MODAL),816,820,(u8)maximum,19,11);*state=42;break;
 }
 case 42:if(QuantityState(OBJECT(QUANTITY))==1)*state=43;break;
 case 43:
  PaneMode(OBJECT(PANE),0);
  if(Input.pressed&1){Sound(100);QuantityMode(OBJECT(QUANTITY),2);*state=100;}
  else if(Input.pressed&2){Sound(105);QuantityMode(OBJECT(QUANTITY),4);BYTE(MENU_VISIBLE)=1;MenuRestore(OBJECT(RECORD));*state=200;BYTE(NEXT)=23;}
  ListTick(OBJECT(0x14c0));break;
 case 60:{
  u8 *owner;void *description;u16 tile;
  PaneMode(OBJECT(PANE),0);EnableB(OBJECT(DETAIL_B),0);owner=Scene;description=owner+VIEW;tile=(u16)((s32)(0x0600b000-Gfx.vram)/32);
  DescriptionInit(description,tile,owner+MODAL,&Gfx,&Render,*(u16*)(owner+ITEM),16,1);*state=61;break;
 }
 case 61:if(DescriptionState(OBJECT(VIEW))==1)*state=BYTE(NEXT);break;
 case 62:DescriptionMode(OBJECT(VIEW),2);*state=63;break;
 case 63:if(DescriptionState(OBJECT(VIEW))==4){MenuRestore(OBJECT(RECORD));EnableB(OBJECT(DETAIL_B),1);*state=BYTE(NEXT);}break;
 case 80:if(DescriptionState(OBJECT(VIEW))==1){*state=62;BYTE(NEXT)=80;}else *state=81;break;
 case 81:*state=220;BYTE(NEXT)=82;break;
 case 82:MenuClose(OBJECT(RECORD),1);CategoryClose(OBJECT(CATEGORIES));BYTE(MENU_VISIBLE)=0;*state=83;break;
 case 83:if(MenuReady(OBJECT(RECORD)))*state=255;break;
 case 255:Register(OBJECT(0x147c),0,Parent);BYTE(0x1490)=1;break;
 case 100:MenuClose(OBJECT(RECORD),1);BYTE(MENU_VISIBLE)=0;*state=101;break;
 case 101:
  if(MenuReady(OBJECT(RECORD))){
   u32 price=Price(BYTE(CATEGORY),HALF(ITEM));u8 selected_quantity=Quantity(OBJECT(QUANTITY));u8 *owner;void *modal;u16 tile;
   WORD(COST)=selected_quantity*price;DialogMode(OBJECT(DIALOG),1);Message(OBJECT(DIALOG),(u8)(BYTE(TEXT_BASE)+3));
   owner=Scene;modal=owner+MODAL;tile=(u16)((s32)(0x0600c800-Gfx.vram)/32);ConfirmationInit(modal,&Gfx,&Render,tile,*(u16*)(owner+ITEM),5,11);*(u32*)(MessageState+8)=WORD(COST);*state=102;
  }break;
 case 102:
  if(DialogState(OBJECT(DIALOG))!=5)break;
  if(!(u8)Confirmation()){
   u16 item;u8 quantity;
   InventoryBank(HALF(ITEM),0);item=HALF(ITEM);quantity=Quantity(OBJECT(QUANTITY));AddItem(item,quantity);
   Game.money-=WORD(COST);MessageBegin(0,&Gfx,0,20,17);DialogMode(OBJECT(DIALOG),4);Message(OBJECT(DIALOG),(u8)(BYTE(TEXT_BASE)+6));QuantityMode(OBJECT(QUANTITY),4);*state=103;
  }else if(Confirmation()==1){DialogMode(OBJECT(DIALOG),4);Message(OBJECT(DIALOG),(u8)(BYTE(TEXT_BASE)+11));QuantityMode(OBJECT(QUANTITY),4);*state=104;}
  else if(Confirmation()==-1){DialogMode(OBJECT(DIALOG),6);*state=105;}
  ConfirmationDraw(&Gfx,&Render,5,11);break;
 case 103:if(DialogState(OBJECT(DIALOG))==5&&(Input.pressed&1)){DialogMode(OBJECT(DIALOG),6);*state=104;}break;
 case 104:if(!DialogState(OBJECT(DIALOG))){INIT_MENU();*state=21;}break;
 case 105:if(!DialogState(OBJECT(DIALOG))){INIT_MENU();*state=106;}break;
 case 106:
  if(MenuReady(OBJECT(RECORD))){
   u8 selected=BYTE(TAB),page,cursor;u8 *owner;
   MenuSetup(OBJECT(RECORD),832,838);
   owner=Scene;page=owner[PAGES+CategoryIndex(owner+CATEGORIES)];owner=Scene;cursor=owner[CURSORS+CategoryIndex(owner+CATEGORIES)];SelectCategory(selected,page,cursor);CategoryFinalize(OBJECT(CATEGORIES));PaneMode(OBJECT(PANE),0);*state=42;QuantityMode(OBJECT(QUANTITY),1);
  }break;
 case 120:MenuClose(OBJECT(RECORD),1);BYTE(MENU_VISIBLE)=0;*state=121;break;
 case 121:if(MenuReady(OBJECT(RECORD))){*state=220;BYTE(NEXT)=122;}break;
 case 122:DialogMode(OBJECT(DIALOG),1);Message(OBJECT(DIALOG),(u8)(BYTE(TEXT_BASE)+BYTE(0x4ae4)));*state=123;break;
 case 123:if(!DialogState(OBJECT(DIALOG))){INIT_MENU();*state=21;}break;
 case 140:
  if(ViewReady()){
   BYTE(DRAW_ACTIVE)=1;if(BYTE(PARENT))DescriptionMode(OBJECT(VIEW),1);DisplayControl&=0xdfff;Rectangle(0,0,0,0);
   if(ItemKind(HALF(ITEM))!=5)*state=180;else *state=BYTE(0x1479);
  }break;
 case 180:{
  u8 description;BYTE(DRAW_ACTIVE)=0;description=DescriptionState(OBJECT(VIEW));if(description==1){DescriptionMode(OBJECT(VIEW),4);BYTE(PARENT)=description;}else BYTE(PARENT)=0;
  ModalInit(Scene,1,40,&Gfx,&Render,2,2,24,4,864);ConfirmationMode(2);Rectangle(2,2,26,6);BYTE(0x1479)=23;ConfirmationMode(4);*state=181;break;
 }
 case 181:if(ViewReady()){
  BYTE(DRAW_ACTIVE)=1;if(BYTE(PARENT))DescriptionMode(OBJECT(VIEW),1);DisplayControl&=0xdfff;Rectangle(0,0,0,0);
  if(MessageState[182])*state=160;else *state=BYTE(0x1479);
 }break;
 case 160:BYTE(FULLSCREEN)=1;BYTE(MENU_VISIBLE)=0;BYTE(DRAW_ACTIVE)=0;EnableA(OBJECT(DETAIL_A),0);EnableB(OBJECT(DETAIL_B),0);*state=161;break;
 case 161:{
  u16 stat,index,column;u32 length;
  Sound(105);
  CpuSet(Gfx.source,OBJECT(0x4c08),Gfx.width*Gfx.height);CpuSet(Render.source,OBJECT(0x5408),Render.width*Render.height);CpuSet((void*)0x0600b000,OBJECT(0x5c08),8192);
  fill_a=0;CpuSet(&fill_a,Gfx.source,(Gfx.width*Gfx.height)|0x01000000);fill_b=0;CpuSet(&fill_b,Render.source,(Render.width*Render.height)|0x01000000);
  stat=2;for(index=0;index<=5;++index){u8 y=(u8)(index*3+2);for(column=0;column<=6;++column){u8 value=ItemStat((u8)stat,HALF(ITEM));DrawStat(&Gfx,0x0600ae00+(stat<<8),stat,value,(u8)(column*4+1),y);++stat;}}
  length=(u16)(TextWidth(Names[*(u16*)(ItemCatalog+HALF(ITEM)*32)])+2);DrawName(&Gfx,0x0600ac00,HALF(ITEM),(u8)(((13-(s32)length)>>1)+9),0);*state=162;break;
 }
 case 162:
  if(Input.pressed&3){
   Sound(105);BYTE(FULLSCREEN)=0;BYTE(MENU_VISIBLE)=1;BYTE(DRAW_ACTIVE)=1;EnableA(OBJECT(DETAIL_A),1);
   if(DescriptionState(OBJECT(VIEW))==1)EnableB(OBJECT(DETAIL_B),0);else EnableB(OBJECT(DETAIL_B),1);
   fill_c=0;CpuSet(&fill_c,Gfx.source,(Gfx.width*Gfx.height)|0x01000000);fill_d=0;CpuSet(&fill_d,Render.source,(Render.width*Render.height)|0x01000000);
   CpuSet(OBJECT(0x4c08),Gfx.source,Gfx.width*Gfx.height);CpuSet(OBJECT(0x5408),Render.source,Render.width*Render.height);CpuSet(OBJECT(0x5c08),(void*)0x0600b000,8192);*state=BYTE(0x1479);
  }break;
 case 200:
  if(!BYTE(SLIDE)){u8 a=SlideA(OBJECT(DETAIL_A),1),b=SlideB(OBJECT(DETAIL_B),15);if(a&&b){*state=BYTE(NEXT);BYTE(SLIDE)=1;}}
  else *state=BYTE(NEXT);break;
 case 220:
  if(BYTE(SLIDE)==1){u8 a=SlideA(OBJECT(DETAIL_A),-15),b=SlideB(OBJECT(DETAIL_B),30);if(a&&b){*state=BYTE(NEXT);BYTE(SLIDE)=0;}}
  else *state=BYTE(NEXT);break;
 case 2: case 3: case 4: case 5: case 6: case 7: case 8: case 9: case 10: case 11: case 12: case 13: case 14: case 15: case 16: case 17: case 18: case 19: case 24: case 25: case 26: case 27: case 28: case 29: case 30: case 31: case 32: case 33: case 34: case 35: case 36: case 37: case 38: case 39: case 44: case 45: case 46: case 47: case 48: case 49: case 50: case 51: case 52: case 53: case 54: case 55: case 56: case 57: case 58: case 59: case 64: case 65: case 66: case 67: case 68: case 69: case 70: case 71: case 72: case 73: case 74: case 75: case 76: case 77: case 78: case 79: case 84: case 85: case 86: case 87: case 88: case 89: case 90: case 91: case 92: case 93: case 94: case 95: case 96: case 97: case 98: case 99: case 107: case 108: case 109: case 110: case 111: case 112: case 113: case 114: case 115: case 116: case 117: case 118: case 119: case 124: case 125: case 126: case 127: case 128: case 129: case 130: case 131: case 132: case 133: case 134: case 135: case 136: case 137: case 138: case 139: case 141: case 142: case 143: case 144: case 145: case 146: case 147: case 148: case 149: case 150: case 151: case 152: case 153: case 154: case 155: case 156: case 157: case 158: case 159: case 163: case 164: case 165: case 166: case 167: case 168: case 169: case 170: case 171: case 172: case 173: case 174: case 175: case 176: case 177: case 178: case 179: case 182: case 183: case 184: case 185: case 186: case 187: case 188: case 189: case 190: case 191: case 192: case 193: case 194: case 195: case 196: case 197: case 198: case 199: case 201: case 202: case 203: case 204: case 205: case 206: case 207: case 208: case 209: case 210: case 211: case 212: case 213: case 214: case 215: case 216: case 217: case 218: case 219: case 221: case 222: case 223: case 224: case 225: case 226: case 227: case 228: case 229: case 230: case 231: case 232: case 233: case 234: case 235: case 236: case 237: case 238: case 239: case 240: case 241: case 242: case 243: case 244: case 245: case 246: case 247: case 248: case 249: case 250: case 251: case 252: case 253: case 254: break;
 }
 /* Every arm, including no-op states, executes the complete per-frame tail. */
 if(BYTE(DRAW_ACTIVE))MenuDraw(OBJECT(RECORD));TickA(OBJECT(DETAIL_A));TickB(OBJECT(DETAIL_B));TickGlobal();TickQuantity(OBJECT(QUANTITY));if(!BYTE(FULLSCREEN))DescriptionTick(OBJECT(VIEW),HALF(ITEM));
}
asm(".global RetailCall_080023d0\n.thumb_set RetailCall_080023d0,0x080023d1\n.global RetailCall_08006adc\n.thumb_set RetailCall_08006adc,0x08006add\n.global RetailCall_0801174c\n.thumb_set RetailCall_0801174c,0x0801174d\n.global RetailCall_08011860\n.thumb_set RetailCall_08011860,0x08011861\n.global RetailCall_08013380\n.thumb_set RetailCall_08013380,0x08013381\n.global RetailCall_0801339c\n.thumb_set RetailCall_0801339c,0x0801339d\n.global RetailCall_080161bc\n.thumb_set RetailCall_080161bc,0x080161bd\n.global RetailCall_08016234\n.thumb_set RetailCall_08016234,0x08016235\n.global RetailCall_08017180\n.thumb_set RetailCall_08017180,0x08017181\n.global RetailCall_08017b68\n.thumb_set RetailCall_08017b68,0x08017b69\n.global RetailCall_08017d18\n.thumb_set RetailCall_08017d18,0x08017d19\n.global RetailCall_08017fb0\n.thumb_set RetailCall_08017fb0,0x08017fb1\n.global RetailCall_08017fbc\n.thumb_set RetailCall_08017fbc,0x08017fbd\n.global RetailCall_08019a8c\n.thumb_set RetailCall_08019a8c,0x08019a8d\n.global RetailCall_08029f18\n.thumb_set RetailCall_08029f18,0x08029f19\n.global RetailCall_08029f7c\n.thumb_set RetailCall_08029f7c,0x08029f7d\n.global RetailCall_0802a1fc\n.thumb_set RetailCall_0802a1fc,0x0802a1fd\n.global RetailCall_0802a290\n.thumb_set RetailCall_0802a290,0x0802a291\n.global RetailCall_0802a2c0\n.thumb_set RetailCall_0802a2c0,0x0802a2c1\n.global RetailCall_0802a5cc\n.thumb_set RetailCall_0802a5cc,0x0802a5cd\n.global RetailCall_0802a6a0\n.thumb_set RetailCall_0802a6a0,0x0802a6a1\n.global RetailCall_0802ab4c\n.thumb_set RetailCall_0802ab4c,0x0802ab4d\n.global RetailCall_0802ab54\n.thumb_set RetailCall_0802ab54,0x0802ab55\n.global RetailCall_0802ab5c\n.thumb_set RetailCall_0802ab5c,0x0802ab5d\n.global RetailCall_0802b164\n.thumb_set RetailCall_0802b164,0x0802b165\n.global RetailCall_0802b2a8\n.thumb_set RetailCall_0802b2a8,0x0802b2a9\n.global RetailCall_0802b368\n.thumb_set RetailCall_0802b368,0x0802b369\n.global RetailCall_0802b53c\n.thumb_set RetailCall_0802b53c,0x0802b53d\n.global RetailCall_0802b548\n.thumb_set RetailCall_0802b548,0x0802b549\n.global RetailCall_0802b554\n.thumb_set RetailCall_0802b554,0x0802b555\n.global RetailCall_0806b274\n.thumb_set RetailCall_0806b274,0x0806b275\n.global RetailCall_0806b4c4\n.thumb_set RetailCall_0806b4c4,0x0806b4c5\n.global RetailCall_0806e170\n.thumb_set RetailCall_0806e170,0x0806e171\n.global RetailCall_0806e298\n.thumb_set RetailCall_0806e298,0x0806e299\n.global RetailCall_0806e48c\n.thumb_set RetailCall_0806e48c,0x0806e48d\n.global RetailCall_0806e528\n.thumb_set RetailCall_0806e528,0x0806e529\n.global RetailCall_0806eb08\n.thumb_set RetailCall_0806eb08,0x0806eb09\n.global RetailCall_0806ec20\n.thumb_set RetailCall_0806ec20,0x0806ec21\n.global RetailCall_0806ed30\n.thumb_set RetailCall_0806ed30,0x0806ed31\n.global RetailCall_0806ee98\n.thumb_set RetailCall_0806ee98,0x0806ee99\n.global RetailCall_0806efa8\n.thumb_set RetailCall_0806efa8,0x0806efa9\n.global RetailCall_0806efe4\n.thumb_set RetailCall_0806efe4,0x0806efe5\n.global RetailCall_0806eff0\n.thumb_set RetailCall_0806eff0,0x0806eff1\n.global RetailCall_0806f050\n.thumb_set RetailCall_0806f050,0x0806f051\n.global RetailCall_0806f0d4\n.thumb_set RetailCall_0806f0d4,0x0806f0d5\n.global RetailCall_0806f0d8\n.thumb_set RetailCall_0806f0d8,0x0806f0d9\n.global RetailCall_0806f0dc\n.thumb_set RetailCall_0806f0dc,0x0806f0dd\n.global RetailCall_0806f1ec\n.thumb_set RetailCall_0806f1ec,0x0806f1ed\n.global RetailCall_0806f33c\n.thumb_set RetailCall_0806f33c,0x0806f33d\n.global RetailCall_0806f3c0\n.thumb_set RetailCall_0806f3c0,0x0806f3c1\n.global RetailCall_0806f3c4\n.thumb_set RetailCall_0806f3c4,0x0806f3c5\n.global RetailCall_0806f3c8\n.thumb_set RetailCall_0806f3c8,0x0806f3c9\n.global RetailCall_0806f46c\n.thumb_set RetailCall_0806f46c,0x0806f46d\n.global RetailCall_0806f7b8\n.thumb_set RetailCall_0806f7b8,0x0806f7b9\n.global RetailCall_0806f8dc\n.thumb_set RetailCall_0806f8dc,0x0806f8dd\n.global RetailCall_0806fe14\n.thumb_set RetailCall_0806fe14,0x0806fe15\n.global RetailCall_0806fe18\n.thumb_set RetailCall_0806fe18,0x0806fe19\n.global RetailCall_08070120\n.thumb_set RetailCall_08070120,0x08070121\n.global RetailCall_080701bc\n.thumb_set RetailCall_080701bc,0x080701bd\n.global RetailCall_080702e8\n.thumb_set RetailCall_080702e8,0x080702e9\n.global RetailCall_080ca7a4\n.thumb_set RetailCall_080ca7a4,0x080ca7a5\n.global RetailCall_080ca900\n.thumb_set RetailCall_080ca900,0x080ca901\n.global RetailCall_080cb210\n.thumb_set RetailCall_080cb210,0x080cb211\n.global RetailCall_080cb5a8\n.thumb_set RetailCall_080cb5a8,0x080cb5a9\n.global RetailCall_080cbc14\n.thumb_set RetailCall_080cbc14,0x080cbc15\n.global RetailCall_080cbd34\n.thumb_set RetailCall_080cbd34,0x080cbd35\n.global RetailCall_08141540\n.thumb_set RetailCall_08141540,0x08141541\n.global RetailCall_0814186c\n.thumb_set RetailCall_0814186c,0x0814186d\n.global RetailCall_08142ab0\n.thumb_set RetailCall_08142ab0,0x08142ab1\n.global Parent_08068c10\n.thumb_set Parent_08068c10,0x08068c11\n.global Callback_0806b228\n.thumb_set Callback_0806b228,0x0806b229\n.global Callback_0806b460\n.thumb_set Callback_0806b460,0x0806b461\n.global Callback_0806b338\n.thumb_set Callback_0806b338,0x0806b339\n");
