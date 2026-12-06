typedef unsigned char u8;typedef signed char s8;typedef unsigned short u16;typedef signed short s16;typedef unsigned int u32;
struct Unit {u8 prefix[40];u16 flags;};struct Snapshot {u32 words[3];u16 half,tail;};
struct Context {
u8 unknown_0[37];
u8 tick;
u16 row;
u8 buffer_a[512];
u8 buffer_b[512];
u8 unknown_428[2];
u8 saved_preview;
u8 unknown_42b[11];
u16 x;
u16 y;
u8 category_cursor;
u8 saved_cursor;
u8 unknown_43c[4];
void *display;
u8 unknown_444[8];
u8 menu_mode;
u8 preview_enabled;
u8 unknown_44e[2];
u8 progress;
u8 unknown_451[1];
u8 effect_flags;
u8 effect_delay;
void *display_handle;
u16 graphic_offset;
u16 graphic_scale;
u8 selector[261];
u8 category;
u8 next_category;
u8 unknown_563[1059];
u8 selection_index;
u8 unknown_987[5];
struct Snapshot selection_record;
u8 unknown_99c[588];
s16 scroll_source_x;
s16 scroll_source_y;
u8 unknown_bec[4];
s16 source_x;
s16 source_y;
u8 unknown_bf4[1];
u8 pending;
u8 unknown_bf6[6];
struct Snapshot saved_record;
u16 counter;
u8 unknown_c0e[15];
u8 mode;
u8 unknown_c1e[4326];
u8 preview;
u8 unknown_1d05[4];
u8 unit_state;
u8 unknown_1d0a[2];
struct Unit *unit;
};
extern struct Context *gContext;extern struct Unit *gPending;
/* Independently overlapping views of the one shared context frame. */
#define FIELD(c,t,o) (*(t*)((u8*)(c)+(o)))
#define UNIT(c) ((c)->unit)
#define SELECTION_RECORD(c) ((c)->selection_record)
#define SAVED_RECORD(c) ((c)->saved_record)
#define PREVIEW_ENABLED(c) ((c)->preview_enabled)
#define UNIT_STATE(c) ((c)->unit_state)
#define SNAPSHOT_HALF(c) ((c)->saved_record.half)
#define COUNTER(c) ((c)->counter)
#define PENDING(c) ((c)->pending)
#define CATEGORY(c) ((c)->category)
#define NEXT_CATEGORY(c) ((c)->next_category)
#define MODE(c) ((c)->mode)
#define X(c) ((c)->x)
#define Y(c) ((c)->y)
#define SAVED_PREVIEW(c) ((c)->saved_preview)
#define PREVIEW(c) ((c)->preview)
#define CATEGORY_CURSOR(c) ((c)->category_cursor)
#define SAVED_CURSOR(c) ((c)->saved_cursor)
#define EFFECT_FLAGS(c) ((c)->effect_flags)
#define EFFECT_DELAY(c) ((c)->effect_delay)
#define DISPLAY_HANDLE(c) ((c)->display_handle)
#define GRAPHIC_OFFSET(c) ((c)->graphic_offset)
#define GRAPHIC_SCALE(c) ((c)->graphic_scale)
#define SELECTOR(c) ((c)->selector)
#define LABEL_BUFFER(c) ((u8*)(c)+744)
#define SOURCE_X(c) ((c)->source_x)
#define SOURCE_Y(c) ((c)->source_y)
#define SCROLL_SOURCE_X(c) ((c)->scroll_source_x)
#define SCROLL_SOURCE_Y(c) ((c)->scroll_source_y)
#define TICK(c) ((c)->tick)
#define ROW(c) ((c)->row)
#define ROOT_CALLBACK(c) FIELD(c,u8,0x44F)
struct Window {u8 state,pad1[4],flags,pad6[47],timer,pad54[22];};
struct Surface {u8 prefix[12],width,height,gap14[6];void *data;};
struct TaskSystem {u8 prefix[12];u8 *states;};struct Graphics {u8 prefix[4];u8 *resource;};struct Keys {u16 held,pressed,repeat;};
extern struct Window gWindows[];extern struct Surface gSurfaceA,gSurfaceB,gSurfaceD;extern struct TaskSystem gTasks;extern struct Graphics gGraphics;extern struct Keys gKeys;
extern u8 gResume,gWaitWindow,gAlternate,gScrollX,gScrollY,gChoicesAvailable,gScratch[],gTextScratch[];extern const u8 gTiles[],gPalette[],gSelectorData[];
extern void F_SetPreview(u8),F_ResetUnitPreview(void),F_LoadUnitPreview(int,struct Unit*,int,int),F_InitializeGraphic(void*,int,int,int,int,int,int,const void*,const void*,int,int),F_CpuSet(const void*,void*,u32),F_CopyUnitGraphic(void*,struct Unit*),F_SetLabel(void*,u8),F_ResetActor(struct Unit*),F_Register(struct TaskSystem*,u8,void(*)(void*,u8*)),EquipmentCallback(void*,u8*),AbilityAssignmentCallback(void*,u8*),JobChangeCallback(void*,u8*),F_HideSelector(void*),F_SetWindow(int,u16),F_FillText(int,const u16*,u16,u16),F_InitSelector(void*,const void*,int,int,int,int,int,int,int,int,u8),F_SetSound(u16),F_ShowMessage(void*,u16,void*,void*),F_SetActorMode(u8),F_MoveGraphic(void*,u8,u8,u8),F_RemoveGraphic(void*,int),F_SetRow(int,u8),F_Release(void*);
extern u32 F_UnitGraphicSize(struct Unit*),F_LabelId(struct Unit*,u8);extern void *F_GetDisplay(struct Unit*);extern u8 F_Restricted(struct Unit*),F_HasChoices(struct Unit*);extern u16 F_SelectorIndex(void*),F_PollSelector(void*,u16),F_PollMessage(void);extern u16 *F_GetText(int,int,int,int);






















































/* Observed slot status view: the original computes resource+700, then stores H20. */
struct GraphicStatus {u8 unknown[20];u16 status;};
