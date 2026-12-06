#define ADDRESS_08017E81 0x08017e81
#define ADDRESS_08017F05 0x08017f05
#define ADDRESS_0804FAE5 0x0804fae5
#define ADDRESS_0804FB39 0x0804fb39
#define ADDRESS_0804FB85 0x0804fb85

typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef signed short s16;
struct MenuDescriptor {u8 p0[4];u16 count;u8 p6[8];u16 tile;};
struct MenuPanel {u8 observed[44];};
struct MenuList {u8 observed0[22];u8 visible;u8 observed23[3];u16 value;u8 observed28[4];};
struct MenuCursor {u8 observed[44];};
struct MenuRecord {u16 value;u8 selected;u8 unknown3;};
struct MenuRoot {u8 prefix[0x53c];struct MenuRecord records[0];};
struct MenuContext {struct MenuRoot *root;u16 flags;u8 unknown6[2];u8 mode;u8 unknown9;u8 count;u8 unknown11;struct MenuDescriptor descriptor;struct MenuPanel panel;struct MenuList list;struct MenuCursor cursor;void *handle;};
extern void InitializePolicyPanel(void *,void *,unsigned,unsigned);
extern void SetPolicyCallback(void *,void *,void *);
extern unsigned QueryPolicyRows(void *);
extern void PopulatePolicyRow(void *,int);
extern void RefreshPolicyList(void *);
extern void MarkPolicyRow(void *,int,unsigned);
extern void AdjustPolicyRow(void *,unsigned,unsigned);
extern void SetPolicyContinuation(void *,void *,void *);
extern void SetPolicyCursor(void *,unsigned);
extern void TickPolicyPanel(void *);
extern void ShowPolicyCursor(void *,unsigned);
extern void InitializePolicyAlternate(void *);
extern void InitializePolicyModeEight(void *);

void InitializeMenuRowPolicy(struct MenuContext *ctx) {
 struct MenuPanel *panel;
 struct MenuDescriptor *descriptor;
 struct MenuList *list;
 struct MenuCursor *cursor;
 struct MenuRecord *record;
 struct {void *continuation;struct MenuCursor *cursor;} snapshots;
 u8 mode;
 register void *new_continuation __asm__("r1");
 register void *continuation_panel __asm__("r0");
 register void *continuation_function __asm__("r1");
 int i;
 unsigned count;
 switch(ctx->mode) {
 case 1:case 3:case 4:case 5:case 6:
  panel=&ctx->panel;
  descriptor=&ctx->descriptor;
  list=&ctx->list;
  cursor=&ctx->cursor;
  snapshots.continuation=0;
  record=&ctx->root->records[ctx->mode];
  InitializePolicyPanel(panel,ctx->handle,(u16)(320+descriptor->tile),descriptor->count);
  mode=ctx->mode;
  snapshots.cursor=cursor;
  __asm__("" : "+r"(mode), "+m"(snapshots.cursor));
  switch(mode) {
   case 3:SetPolicyCallback(list,(void *)ADDRESS_0804FAE5,ctx);break;
   case 4:SetPolicyCallback(list,(void *)ADDRESS_0804FB39,ctx);break;
   case 5:SetPolicyCallback(list,(void *)ADDRESS_0804FB85,ctx);break;
  }
  list->value=record->value;
  count=QueryPolicyRows(list);
  ctx->count=count;
  for(i=0;i<(int)count;) {
   PopulatePolicyRow(ctx,(s16)i);
   ++i;
   count=ctx->count;
  }
  RefreshPolicyList(list);
  MarkPolicyRow(list,(s8)record->selected,11);
  if(ctx->mode==4) {
   for(i=0;i<ctx->count;++i) AdjustPolicyRow(ctx,(u8)i,1);
  }
  if(list->visible<descriptor->count) {
   new_continuation=(void *)ADDRESS_08017F05;
   __asm__("" : "+r"(new_continuation));
   snapshots.continuation=new_continuation;
  }
  else ctx->flags|=16;
  continuation_function=(void *)ADDRESS_08017E81;
  continuation_panel=panel;
  __asm__("" : "+r"(continuation_function), "+r"(continuation_panel));
  SetPolicyContinuation(continuation_panel,continuation_function,snapshots.continuation);
  SetPolicyCursor(cursor,record->selected);
  TickPolicyPanel(panel);
  if(*(u8 *)&ctx->flags&1) ShowPolicyCursor(snapshots.cursor,1);
  break;
 case 2:case 7:InitializePolicyAlternate(ctx);break;
 case 8:InitializePolicyModeEight(ctx);break;
 }
}
