typedef unsigned char u8;typedef signed char s8;typedef unsigned short u16;typedef signed short s16;typedef unsigned int u32;
struct Task {u16 state;u8 gap2[18];u16 type,initial;};
union SignedValue {u16 raw;s16 signed_value;struct {s8 low;u8 high;} __attribute__((packed)) bytes;} __attribute__((packed));
struct Effect {u8 prefix[17],row,tail[2];};
struct Config {u8 prefix[8],value,flags;};
struct Object {u8 type,unknown1,flags,gap3[2],seed,initial,callback;u16 resume;union SignedValue value;void *script;u8 text[44],selector[26];u16 selected;u8 gap88[4];struct Effect effect;u8 message[20];struct Config config;};
struct Root {u8 prefix[20];u16 result;u8 command,gap23[1345];void *backup_a,*backup_b;u16 display[40];};
struct Remember {u16 selection,row;};
struct Surface {u8 prefix[16];void *buffer_a,*buffer_b;};
extern struct Root *gRoot;extern struct Surface gSurface;extern void *gPending,*gOwner;extern u8 gSceneState,gDisplay[];extern void C_Callback(void*,u8*);
extern void C_Initialize(struct Object*),C_Prepare(struct Object*),C_Consume(struct Object*),C_BeginScript(struct Object*),C_InitText(void*,u8),C_Effect(void*,u8),C_CloseMessage(void*),C_StopScript(void*),C_SetValue(struct Object*,s16),C_SetSelector(void*,s8),C_Transition(u8,u8),C_CpuSet(const void*,void*,u32),C_Free(void*),C_UpdateText(void*);
extern u8 C_Ready(struct Object*),C_Poll(struct Object*),C_Choose(struct Object*),C_PollMessage(struct Object*),C_Random(void),C_Spawn(void(*)(void*,u8*),struct Object*);
extern void *C_ScriptContext(void*),*C_Allocate(u32),*C_Copy(void*,const void*,u32);extern u32 C_ScriptReady(void*);extern u16 C_Index(void*,s8);

#define OFFSET(t,m) ((u32)&((t*)0)->m)
typedef char object_script_offset[(OFFSET(struct Object,script)==12)?1:-1];
typedef char object_text_offset[(OFFSET(struct Object,text)==16)?1:-1];
typedef char object_selector_offset[(OFFSET(struct Object,selector)==60)?1:-1];
typedef char object_selected_offset[(OFFSET(struct Object,selected)==86)?1:-1];
typedef char object_effect_offset[(OFFSET(struct Object,effect)==92)?1:-1];
typedef char object_config_offset[(OFFSET(struct Object,config)==132)?1:-1];

struct Keys {u16 held,pressed;};extern struct Keys gKeys;
extern u32 P_Detail(struct Object*,s16);extern s16 P_Accept(struct Object*,s16,u8*),P_Toggle(struct Object*,s16);
extern void P_ChannelSound(u8,u16),P_Sound(u16),P_Stop(struct Object*);extern u8 P_Preview(struct Object*),P_Navigate(struct Object*);
