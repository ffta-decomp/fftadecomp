typedef unsigned char u8;typedef unsigned short u16;typedef unsigned int u32;typedef signed int s32;
extern u8 *Scene;
typedef struct {u16 unknown0,pressed;} InputState;
typedef struct {u8 unknown0[16];u32 vram;} Graphics;
typedef struct {u8 unknown0[0x2e60];u8 message_b,message_a;} GameState;
extern InputState Input;extern Graphics Gfx;extern GameState Game;extern u8 RenderState[];extern u32 Assets[];extern u16 Selection[],Messages[];
enum {CHILD=0xcd8,CHILD_MODE=0xcec,PARENT_STATE=0xcd4,RETURN_STATE=0xcd5,LIST=0xd1c,MENU=0xcf0,PANE=0xd3c,SECOND_PANE=0xd50,THIRD_PANE=0xf38,FOURTH_PANE=0xf4c,DIALOG=0x12c0,CALLBACK=0x1cf0,CALLBACK_ARGUMENT=0x1cf4,DESCRIPTOR_MODE=0x1cf8,SECOND_CALLBACK=0x1cfc,SECOND_ARGUMENT=0x1d00,SECOND_MODE=0x1d04,LOCAL_STATE=0x1d14,DELAY=0x1d18,NEXT_STATE=0x1d44};
#define OBJECT(offset) (Scene+(offset))
#define BYTE(offset) (*(u8*)OBJECT(offset))
#define HALF(offset) (*(u16*)OBJECT(offset))
#define WORD(offset) (*(u32*)OBJECT(offset))
#define POINTER(offset) (*(void**)OBJECT(offset))
void Snapshot(void*) __asm__("RetailCall_080cb27c");void Prepare(void) __asm__("RetailCall_08053648");void DialogEnable(void*,u32) __asm__("RetailCall_0802b590");void PaneMode(void*,u32) __asm__("RetailCall_08017d18");void DialogOption(void*,u32) __asm__("RetailCall_0802b59c");void Rectangle(u32,u32,u32,u32) __asm__("RetailCall_0802a4b4");u8 DialogState(void*) __asm__("RetailCall_0802b548");void DialogInit(void*,u32,u32,u32,u32,u32) __asm__("RetailCall_0802b048");void DialogMode(void*,u32) __asm__("RetailCall_0802b53c");void Message(void*,u32) __asm__("RetailCall_0802b554");void DialogStyle(void*,u32) __asm__("RetailCall_0802b56c");u8 Flag(u32) __asm__("RetailCall_080c9540");void SetFlag(u32,u32) __asm__("RetailCall_080c9574");void Register(void*,u32,void(*)(u32,u8*)) __asm__("RetailCall_08006adc");void Unregister(void*) __asm__("RetailCall_08006b5c");void MenuInit(void*,u32,u32,u32,u32,u32,u32) __asm__("RetailCall_0802a1fc");void MenuBind(void*,void*,u32,u32) __asm__("RetailCall_0802b368");u8 MenuReady(void*) __asm__("RetailCall_08017180");void RowsInit(void*,void*,u32,u32) __asm__("RetailCall_08016210");void LoadRow(u32,void*,u32,u32) __asm__("RetailCall_080535e8");u16 RowCount(void*) __asm__("RetailCall_08017b50");void RowsFinalize(void*) __asm__("RetailCall_08017ad8");void RowsCallback(void*,void*,u32) __asm__("RetailCall_08015d58");void RowsMode(void*,u32,u32) __asm__("RetailCall_08017af4");void SelectMessage(void*,u32,void*,void*,u32) __asm__("RetailCall_08019ae4");void CloseView(void*) __asm__("RetailCall_08013390");void FinalizeView(void) __asm__("RetailCall_08013434");void MenuTick(void*,u32,u32,u32,void*,u32) __asm__("RetailCall_08029f7c");void MenuDraw(void*) __asm__("RetailCall_08016234");void MenuClose(void*,u32) __asm__("RetailCall_0802a290");u16 ViewReady(void) __asm__("RetailCall_08011860");void RectangleEnd(void) __asm__("RetailCall_0802a534");void ResetView(u32,u32,u32,u32) __asm__("RetailCall_0802a2c0");void ResetOther(u32,u32,u32,u32) __asm__("RetailCall_0802a370");
extern void Child(u32,u8*) __asm__("Child_08051db4");extern void RowRenderer(void) __asm__("Callback_08017e80");extern void PrimaryCallback(void) __asm__("Callback_08051084");extern void SecondaryCallback(void) __asm__("Callback_08051d50");
/* Collection progression and its nested item menu retain one shared frame.
 * Unknown pane/descriptor roles are named by observed interfaces only. */
void SceneNestedTask_000510B0(u32 unused,u8 *state)
{
 u8 snapshot[100];
 register void *terminal_dialog __asm__("r0");
 switch(*state){
 case 0:{
  u8 dialog_state;void *dialog;
  Snapshot(snapshot);Prepare();DialogEnable(OBJECT(DIALOG),1);PaneMode(OBJECT(PANE),0);PaneMode(OBJECT(SECOND_PANE),0);PaneMode(OBJECT(THIRD_PANE),0);PaneMode(OBJECT(FOURTH_PANE),0);DialogOption(OBJECT(DIALOG),0);Rectangle(0,0,240,160);
  dialog_state=DialogState(OBJECT(DIALOG));dialog=OBJECT(DIALOG);
  DialogInit(dialog,dialog_state,4,108,10,(u16)((s32)(0x06009c00-Gfx.vram)/32));DialogMode(OBJECT(DIALOG),1);
  if(!Flag(1453)){Message(OBJECT(DIALOG),141);*state=1;}
  else{Message(OBJECT(DIALOG),108);*state=21;}
  break;
 }
 case 1:if(!DialogState(OBJECT(DIALOG))){SetFlag(1453,1);*state=2;}break;
 case 2:Register(OBJECT(CHILD),0,Child);BYTE(CHILD_MODE)=2;break;
 case 20:
  if(DialogState(OBJECT(DIALOG))==5)DialogMode(OBJECT(DIALOG),4);else DialogMode(OBJECT(DIALOG),1);
  Message(OBJECT(DIALOG),109);*state=21;break;
 case 21:
  if(DialogState(OBJECT(DIALOG))==5){MenuInit(OBJECT(MENU),0,9,9,9,384,0);MenuBind(OBJECT(MENU),OBJECT(0xb54),3,0);*state=22;}break;
 case 22:
  if(MenuReady(OBJECT(MENU))){
   u8 *owner;void *menu=OBJECT(MENU),*rows=OBJECT(0xd64);u16 tile=(u16)((s32)(0x0600b400-Gfx.vram)/32);u8 index;
   RowsInit(menu,rows,tile,3);index=0;
   while(index<RowCount(OBJECT(LIST))){LoadRow(Assets[index+30],OBJECT(LIST),index,0);++index;}
   RowsFinalize(OBJECT(LIST));RowsCallback(OBJECT(MENU),RowRenderer,0);PaneMode(OBJECT(PANE),3);RowsMode(OBJECT(LIST),0,11);
   owner=Scene;*(u16*)(owner+DESCRIPTOR_MODE)=2;*(u32*)(owner+CALLBACK)=(u32)PrimaryCallback;*(void**)(owner+CALLBACK_ARGUMENT)=owner+LOCAL_STATE;*(u32*)(owner+LOCAL_STATE)=(u32)state;*(u32*)(owner+DELAY)=100;*(u16*)(owner+SECOND_MODE)=1;*(u32*)(owner+SECOND_CALLBACK)=(u32)SecondaryCallback;*(u32*)(owner+SECOND_ARGUMENT)=(u32)state;PaneMode(owner+PANE,3);*state=23;
  }break;
 case 23:
  if(Input.pressed&4){
   u8 *owner=Scene;
   u16 message=Messages[Selection[({
    u8 *pane=owner+PANE;
    /* This already-initialized address is observed read-only at its
     * original ADD boundary and then used by the actual byte read. */
    __asm__("" : : "r"(pane));
    pane;
   })[17]]];
   SelectMessage(owner,message,&Gfx,RenderState,2);CloseView(Scene);FinalizeView();BYTE(RETURN_STATE)=23;*state=220;
  }else{MenuTick(OBJECT(MENU),128,0,0,OBJECT(CALLBACK),2);MenuDraw(OBJECT(MENU));}break;
 case 100:*state=200;BYTE(NEXT_STATE)=101;break;
 case 101:DialogMode(OBJECT(DIALOG),4);Message(OBJECT(DIALOG),115);*state=102;break;
 case 102:
  terminal_dialog=OBJECT(DIALOG);
  __asm__("" : "+r"(terminal_dialog));
  goto terminal_dialog_check;
 case 103:
  terminal_dialog=OBJECT(DIALOG);
  __asm__("" : "+r"(terminal_dialog));
 terminal_dialog_check:
  if(!DialogState(terminal_dialog))*state=255;
  break;
 case 140:DialogOption(OBJECT(DIALOG),0);DialogStyle(OBJECT(DIALOG),10);Message(OBJECT(DIALOG),135);DialogMode(OBJECT(DIALOG),4);*state=141;break;
 case 141:if(!DialogState(OBJECT(DIALOG))){DialogOption(OBJECT(DIALOG),1);Message(OBJECT(DIALOG),136);DialogStyle(OBJECT(DIALOG),2);DialogMode(OBJECT(DIALOG),1);*state=142;}break;
 case 142:if(!DialogState(OBJECT(DIALOG))){DialogOption(OBJECT(DIALOG),0);DialogStyle(OBJECT(DIALOG),10);Message(OBJECT(DIALOG),137);DialogMode(OBJECT(DIALOG),1);*state=143;}break;
 case 143:if(!DialogState(OBJECT(DIALOG)))*state=20;break;
 case 160:DialogOption(OBJECT(DIALOG),0);DialogStyle(OBJECT(DIALOG),10);Message(OBJECT(DIALOG),138);DialogMode(OBJECT(DIALOG),4);*state=161;break;
 case 161:if(!DialogState(OBJECT(DIALOG))){DialogOption(OBJECT(DIALOG),1);Message(OBJECT(DIALOG),139);DialogStyle(OBJECT(DIALOG),2);DialogMode(OBJECT(DIALOG),1);*state=162;}break;
 case 162:if(!DialogState(OBJECT(DIALOG))){DialogOption(OBJECT(DIALOG),0);Message(OBJECT(DIALOG),140);DialogStyle(OBJECT(DIALOG),10);DialogMode(OBJECT(DIALOG),1);*state=163;}break;
 case 163:if(!DialogState(OBJECT(DIALOG)))*state=20;break;
 case 180:
  if(Flag(1294)==1&&!Flag(881)&&!Flag(1413)){SetFlag(1413,1);*state=140;}
  else if(Flag(792)==1&&!Flag(826)&&!Flag(1414)){SetFlag(1414,1);*state=160;}
  else{DialogMode(OBJECT(DIALOG),4);Message(OBJECT(DIALOG),142);*state=181;}break;
 case 181:if(DialogState(OBJECT(DIALOG))==5){DialogMode(OBJECT(DIALOG),4);Message(OBJECT(DIALOG),(u8)(Game.message_a+116));*state=182;}break;
 case 182:if(DialogState(OBJECT(DIALOG))==5){DialogMode(OBJECT(DIALOG),4);Message(OBJECT(DIALOG),(u8)(Game.message_b+125));*state=183;}break;
 case 183:if(DialogState(OBJECT(DIALOG))==5&&(Input.pressed&1))*state=20;break;
 case 200:MenuClose(OBJECT(MENU),0);*state=201;break;
 case 201:if(MenuReady(OBJECT(MENU)))*state=BYTE(NEXT_STATE);break;
 case 220:if(ViewReady()){CloseView(OBJECT(DIALOG));*state=BYTE(RETURN_STATE);}break;
 case 254:Register(OBJECT(CHILD),0,Child);break;
 case 255:Snapshot(snapshot);RectangleEnd();ResetView(0,0,0,0);ResetOther(0,0,0,0);Unregister(OBJECT(CHILD));BYTE(PARENT_STATE)=254;break;
 case 3: case 4: case 5: case 6: case 7: case 8: case 9: case 10: case 11: case 12: case 13: case 14: case 15: case 16: case 17: case 18: case 19: case 24: case 25: case 26: case 27: case 28: case 29: case 30: case 31: case 32: case 33: case 34: case 35: case 36: case 37: case 38: case 39: case 40: case 41: case 42: case 43: case 44: case 45: case 46: case 47: case 48: case 49: case 50: case 51: case 52: case 53: case 54: case 55: case 56: case 57: case 58: case 59: case 60: case 61: case 62: case 63: case 64: case 65: case 66: case 67: case 68: case 69: case 70: case 71: case 72: case 73: case 74: case 75: case 76: case 77: case 78: case 79: case 80: case 81: case 82: case 83: case 84: case 85: case 86: case 87: case 88: case 89: case 90: case 91: case 92: case 93: case 94: case 95: case 96: case 97: case 98: case 99: case 104: case 105: case 106: case 107: case 108: case 109: case 110: case 111: case 112: case 113: case 114: case 115: case 116: case 117: case 118: case 119: case 120: case 121: case 122: case 123: case 124: case 125: case 126: case 127: case 128: case 129: case 130: case 131: case 132: case 133: case 134: case 135: case 136: case 137: case 138: case 139: case 144: case 145: case 146: case 147: case 148: case 149: case 150: case 151: case 152: case 153: case 154: case 155: case 156: case 157: case 158: case 159: case 164: case 165: case 166: case 167: case 168: case 169: case 170: case 171: case 172: case 173: case 174: case 175: case 176: case 177: case 178: case 179: case 184: case 185: case 186: case 187: case 188: case 189: case 190: case 191: case 192: case 193: case 194: case 195: case 196: case 197: case 198: case 199: case 202: case 203: case 204: case 205: case 206: case 207: case 208: case 209: case 210: case 211: case 212: case 213: case 214: case 215: case 216: case 217: case 218: case 219: case 221: case 222: case 223: case 224: case 225: case 226: case 227: case 228: case 229: case 230: case 231: case 232: case 233: case 234: case 235: case 236: case 237: case 238: case 239: case 240: case 241: case 242: case 243: case 244: case 245: case 246: case 247: case 248: case 249: case 250: case 251: case 252: case 253: break;
 }
}
