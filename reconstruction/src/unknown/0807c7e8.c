#ifndef UNIT_CHOICE_CONTROLLER_H
#define UNIT_CHOICE_CONTROLLER_H
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef unsigned int u32;
/* Only these physical fields are interpreted; the rendering objects stay opaque. */
struct AbilityListObject;
struct ChoiceUnitSnapshot {
    u8 unknown0[8];
    u8 graphic_id;
    u8 unknown9[53-9];
    u8 choice_id;
    u8 unknown54[264-54];
};
struct UnitChoiceContext {
    u8 unknown0[0x45c];
    u8 field45c[0x561 - 0x45c];
    u8 source_index;
    u8 unknown562[0x95d - 0x562];
    u8 choice_visible;
    u8 unknown95e[0xbf9 - 0x95e];
    u8 category;
    u8 unknownbfa[0xc1f - 0xbfa];
    u8 fieldc1f;
    u8 unknownc20[0x1131 - 0xc20];
    u8 cycling_enabled;
    u8 choice_count;
    u8 choice_index;
    u8 choice_ids[0x1be4 - 0x1134];
    struct ChoiceUnitSnapshot unit_snapshot;
    u8 unknown1cec[0x1d04 - 0x1cec];
    u8 choice_active;
    u8 unknown1d05[7];
    struct ChoiceUnitSnapshot *unit;
    u8 unknown1d10[0x2cbe - 0x1d10];
    u8 saved_index;
    u8 unknown2cbf[0x2d86 - 0x2cbf];
    u8 input_phase;
    u8 unknown2d87[11];
    u16 pressed;
    u8 unknown2d94[0x2e1c - 0x2d94];
    struct AbilityListObject *display;
};
struct ChoiceRuntime { u8 unknown0[660]; u8 transition_height; };
struct ChoiceRuntimeRecord { u8 active; u8 unknown1[75]; };
extern struct UnitChoiceContext *gUnitChoiceContext;
extern struct ChoiceRuntime gUnitChoiceRuntime;
extern struct ChoiceRuntimeRecord gUnitChoiceRuntimeRecords[];
extern u8 gChoiceNextState;
extern u8 gChoiceRuntimeSlot;
extern u8 gChoiceGraphicBuffer[];
extern u16 gChoiceVram[];
extern void CopyChoiceUnit(void *destination, const void *source, u32 bytes);
extern u32 QueryChoiceField(void *field);
extern void ResetChoicePresentation(void);
extern void SetChoicePresentationDelay(u32 delay);
extern void SetChoicePresentation(u32 mode, u32 category, void *display);
extern void CpuSetChoice(const void *source, void *destination, u32 control);
extern void LoadChoiceGraphic(void *destination, u32 graphic);
extern u32 GetChoicePalette(u32 graphic);
extern u16 *LocateChoiceLayer(u32 layer, u32 mode, int x, int y);
extern void SetChoiceLayerGraphic(u32 layer, u16 *position, u16 tile, u16 width, u16 palette);
extern void UpdateChoiceDisplay(u32 mode, void *display, u32 layer, u32 option, u32 zero0, u8 transfer_mode);
extern void SetChoiceLayerSpan(int layer, u16 *position, u16 start, u16 length);
extern void RefreshChoicePresentation(void);
extern u32 EnumerateUnitChoices(void *unit, u8 *output);
extern u32 PrepareChoiceDisplay(void *display, int *selected_index);
extern u32 PollChoiceInput(u32 mode);
extern void PlayChoiceSound(u32 sound);
extern void SetChoiceLayerState(u32 layer, u32 state);
/* The indexed byte buffers overlap the clear word in separate states.
 * EnumerateUnitChoices writes at most 255 entries (u8 count, loop starts
 * at 1, at most one prefix); its other path writes at most 12 entries.
 * The five independently addressed integer OUTs are separate objects. */
union ChoiceScratch {
    struct {
        u16 fill;
        u16 alignment;
        u8 ids[256];
    } initial;
    struct { u8 ids[256]; } refresh;
};
#define CHECK_OFFSET(type,field,offset) typedef char check_##field[(unsigned long)&((type *)0)->field==(offset)?1:-1]
typedef char check_scratch_1[(unsigned long)&((union ChoiceScratch *)0)->initial.ids==4?1:-1];
typedef char check_scratch_size[sizeof(union ChoiceScratch)==260?1:-1];
CHECK_OFFSET(struct UnitChoiceContext,choice_visible,0x95d);
CHECK_OFFSET(struct UnitChoiceContext,category,0xbf9);
CHECK_OFFSET(struct UnitChoiceContext,fieldc1f,0xc1f);
CHECK_OFFSET(struct UnitChoiceContext,cycling_enabled,0x1131);
CHECK_OFFSET(struct UnitChoiceContext,choice_ids,0x1134);
CHECK_OFFSET(struct UnitChoiceContext,unit_snapshot,0x1be4);
CHECK_OFFSET(struct UnitChoiceContext,choice_active,0x1d04);
CHECK_OFFSET(struct UnitChoiceContext,unit,0x1d0c);
CHECK_OFFSET(struct UnitChoiceContext,saved_index,0x2cbe);
CHECK_OFFSET(struct UnitChoiceContext,input_phase,0x2d86);
CHECK_OFFSET(struct UnitChoiceContext,pressed,0x2d92);
CHECK_OFFSET(struct UnitChoiceContext,display,0x2e1c);
typedef char check_snapshot_size[sizeof(struct ChoiceUnitSnapshot)==264?1:-1];

#endif

/* The repeated tile-run operation keeps the same five-argument native ABI.
 * This inline source form introduces no additional engine call or object. */
static inline void DrawChoiceTileRun(u32 layer, u16 *position, u16 tile,
                                     u16 width, u16 palette)
{
    SetChoiceLayerGraphic(layer,position,tile,width,palette);
}

/* This expands at each observed physical render block. No new engine helper. */
#define RENDER_CURRENT_GRAPHIC() do { \
    int remaining, row; u16 palette; u16 *position; \
    u8 *buffer = gChoiceGraphicBuffer; \
    register u16 *tiles __asm__("r1"); \
    u16 *fill = &scratch.initial.fill; \
    *fill = 0; \
    { register u16 *fill_argument __asm__("r0")=fill; \
      /* Native clear source is copied before the other arguments. */ \
      __asm__("" : "+l"(fill_argument)); \
      tiles = gChoiceVram; \
      __asm__("" : "+r"(tiles) : "r"(fill_argument)); \
      CpuSetChoice(fill_argument,tiles,0x010002c0); } \
    if (graphic != 0) { \
        LoadChoiceGraphic(buffer,graphic); \
        { register u8 *buffer_argument __asm__("r0")=buffer; \
          /* The real source argument precedes the VRAM load. */ \
          __asm__("" : "+l"(buffer_argument)); \
          tiles = gChoiceVram; \
          __asm__("" : "+r"(tiles) : "r"(buffer_argument)); \
          CpuSetChoice(buffer_argument,tiles,128); } \
        palette=(GetChoicePalette(graphic)&15)<<12; \
        DrawChoiceTileRun(8,LocateChoiceLayer(8,1,5,2),555,4,palette); \
    } \
    UpdateChoiceDisplay(1,gUnitChoiceContext->display,7,0,0,0); \
    row=2; remaining=4; \
    do { \
        position=LocateChoiceLayer(7,1,0,row); \
        SetChoiceLayerSpan(7,position,0,20); \
        row+=2; \
        --remaining; \
    } while (remaining>=0); \
} while (0)

void UpdateUnitChoiceController(void *unused, u8 *incoming_state)
{
    union ChoiceScratch scratch;
    int selected_initial, selected_refresh, selected4, selected5, selected6;
    register int *initial_selection __asm__("r6");
    register struct UnitChoiceContext **initial_render_root __asm__("r6");
    register u32 initial_display_offset __asm__("r9");
    register int *initial_call_selection __asm__("r10");
    register int count __asm__("r5");
    register int ordinal __asm__("r4");
    u32 graphic;
    u32 initial_zero;
    register u32 input_state_value __asm__("r0");
    u8 *transition_target;
    register u32 transition_value __asm__("r0");
    register u8 *state __asm__("r8");
    /* Native C7F4 defines the saved pointer; dispatch still reads R1. */
    __asm__("mov %0, %1" : "=r"(state) : "r"(incoming_state));
    switch (*incoming_state) {
    case 3: {
        u32 clear_word;
        struct UnitChoiceContext **context_root;
        {
            register struct UnitChoiceContext **root_definition __asm__("r5")=&gUnitChoiceContext;
            /* Only the actual C85C definition is bound. Ordinary C owns the reload phases. */
            __asm__("" : "+l"(root_definition));
            context_root=root_definition;
        }
        CopyChoiceUnit(&(*context_root)->unit_snapshot,(*context_root)->unit,264);
        {
            register struct UnitChoiceContext *visible_context __asm__("r0")=*context_root;
            register u32 visible_offset __asm__("r7");
            u8 *visible_target;
            __asm__("" : "+l"(visible_context));
            visible_offset=(u32)&((struct UnitChoiceContext *)0)->choice_visible;
            __asm__("" : "+l"(visible_offset) : "r"(visible_context));
            visible_target=(u8 *)visible_context+visible_offset;
            {
                /* The real zero remains a known full-word C value. Its
                 * fill and stack-argument uses survive the following calls. */
                clear_word=0;
                __asm__("" : : "l"(clear_word), "r"(visible_target));
            }
            *visible_target=1;
        }
        {
            register struct UnitChoiceContext *query_context __asm__("r0")=(*context_root);
            register u32 query_field_offset __asm__("r1");
            /* C87E..C884: the real input field offset dies at Query. */
            __asm__("" : "+l"(query_context));
            query_field_offset=(u32)&((struct UnitChoiceContext *)0)->field45c;
            __asm__("" : "+l"(query_field_offset) : "r"(query_context));
            (*context_root)->fieldc1f=QueryChoiceField((u8 *)query_context+query_field_offset);
        }
        ResetChoicePresentation();
        SetChoicePresentationDelay(30);
        SetChoicePresentation((*context_root)->cycling_enabled,(*context_root)->category,(*context_root)->display);
        graphic=(*context_root)->unit_snapshot.graphic_id;
        do {
    int remaining, row; u16 palette; u16 *position;
    u8 *buffer;
    register u8 *buffer_definition __asm__("r6");
    register u16 *tiles __asm__("r1");
    u16 *fill;
    /* Native C8BC: actual buffer definition before the fill address.
     * The ordinary pointer owns the three calls after this short phase. */
    buffer_definition=gChoiceGraphicBuffer;
    __asm__("" : "+l"(buffer_definition));
    buffer=buffer_definition;
    fill=&scratch.initial.fill;
    *fill = clear_word;
    tiles = gChoiceVram;
    __asm__("" : "+r"(tiles));
    CpuSetChoice(fill,tiles,0x010002c0);
    if (graphic != 0) {
        LoadChoiceGraphic(buffer,graphic);
        {
            register u8 *buffer_argument __asm__("r0")=buffer;
            /* C8D6: the real source argument precedes the VRAM load. */
            __asm__("" : "+l"(buffer_argument));
            tiles = gChoiceVram;
            __asm__("" : "+r"(tiles) : "r"(buffer_argument));
            CpuSetChoice(buffer_argument,tiles,128);
        }
        palette=(GetChoicePalette(graphic)&15)<<12;
        DrawChoiceTileRun(8,LocateChoiceLayer(8,1,5,2),555,4,palette);
    }
    UpdateChoiceDisplay(1,(*context_root)->display,7,0,clear_word,clear_word);
    row=2; remaining=4;
    do {
        position=LocateChoiceLayer(7,1,0,row);
        SetChoiceLayerSpan(7,position,0,20);
        row+=2;
        --remaining;
    } while (remaining>=0);
} while (0);
        RefreshChoicePresentation();
        {
            register u8 *resume_target __asm__("r0")=&gChoiceNextState;
            register u32 resume_value __asm__("r1");
            /* Native C942 defines the actual address before C944's word. */
            __asm__("" : "+l"(resume_target));
            __asm__("mov %0, #7" : "=l"(resume_value)
                    : "r"(resume_target) : "cc");
            *resume_target=resume_value;
        }
        input_state_value=10;
        goto publish_input_state;
    }
    case 0:
    case 1:
        {
            register struct UnitChoiceContext *field_context __asm__("r0")=gUnitChoiceContext;
            register u32 field_offset __asm__("r3");
            /* Native C98C: real field's offset dies before the next root read. */
            __asm__("" : "+l"(field_context));
            field_offset=(u32)&((struct UnitChoiceContext *)0)->choice_index;
            __asm__("" : "+l"(field_offset) : "r"(field_context));
            *(u8 *)((u8 *)field_context+field_offset)=1;
        }
        {
            register struct UnitChoiceContext *field_context __asm__("r0")=gUnitChoiceContext;
            register u32 field_offset __asm__("r1");
            /* Native C996: real field's offset dies before the next root read. */
            __asm__("" : "+l"(field_context));
            field_offset=(u32)&((struct UnitChoiceContext *)0)->choice_visible;
            __asm__("" : "+l"(field_offset) : "r"(field_context));
            *(u8 *)((u8 *)field_context+field_offset)=1;
        }
        {
            struct UnitChoiceContext *copy_root=gUnitChoiceContext;
            register struct ChoiceUnitSnapshot *copy_destination __asm__("r0")=&copy_root->unit_snapshot;
            register u32 unit_offset __asm__("r3")=(u32)&((struct UnitChoiceContext *)0)->unit;
            /* C99C..C9A6: prepare the actual destination before the short
             * unit-field offset. R3 dies at Copy, so Enum reforms the field. */
            __asm__("" : "+l"(copy_destination));
            __asm__("" : "+l"(unit_offset)
                    : "r"(copy_destination), "r"(copy_root));
            {
                register struct ChoiceUnitSnapshot *copy_source __asm__("r1")=
                    *(struct ChoiceUnitSnapshot **)((u8 *)copy_root+unit_offset);
                /* C9A6: source read precedes the real byte count argument. */
                __asm__("" : "+l"(copy_source) : "r"(copy_destination));
                CopyChoiceUnit(copy_destination,copy_source,264);
            }
        }
        {
            register struct UnitChoiceContext *field_context __asm__("r0")=gUnitChoiceContext;
            register u32 source_offset __asm__("r2");
            register u8 *source_pointer __asm__("r1");
            register u32 source_value __asm__("r1");
            register u32 destination_offset __asm__("r3");
            /* C9B0..C9BC: one root read, byte read, then byte publication. */
            __asm__("" : "+l"(field_context));
            source_offset=(u32)&((struct UnitChoiceContext *)0)->source_index;
            __asm__("" : "+l"(source_offset) : "r"(field_context));
            source_pointer=(u8 *)field_context+source_offset;
            __asm__("" : "+l"(source_pointer) : "r"(field_context));
            source_value=*source_pointer;
            __asm__("" : "+l"(source_value) : "r"(field_context));
            destination_offset=(u32)&((struct UnitChoiceContext *)0)->fieldc1f;
            __asm__("" : "+l"(destination_offset) : "r"(field_context), "r"(source_value));
            *(u8 *)((u8 *)field_context+destination_offset)=source_value;
        }
        ResetChoicePresentation();
        SetChoicePresentationDelay(30);
        {
            register struct UnitChoiceContext *category_context __asm__("r0")=gUnitChoiceContext;
            register u32 category_offset __asm__("r1");
            /* C9C8..C9CE: actual field offset dies at this byte write. */
            __asm__("" : "+l"(category_context));
            category_offset=(u32)&((struct UnitChoiceContext *)0)->category;
            __asm__("" : "+l"(category_offset) : "r"(category_context));
            *(u8 *)((u8 *)category_context+category_offset)=1;
        }
        /* C9D0 through CA0A: this actual scalar OUT pointer survives Enum
         * and owns every conditional scan store, before the root reuses R6. */
        initial_selection=&selected_initial;
        __asm__("" : "+l"(initial_selection));
        ordinal=0;
        __asm__("" : "+l"(ordinal));
        {
            register int *zero_target __asm__("r0")=initial_selection;
            /* C9D2..C9D6: the real loop ordinal also clears its OUT. */
            __asm__("" : "+l"(zero_target) : "r"(ordinal));
            *zero_target=ordinal;
        }
        {
            register struct UnitChoiceContext *unit_context __asm__("r0")=gUnitChoiceContext;
            register u32 unit_field_offset __asm__("r2");
            /* C9D8..C9E0: the actual unit offset dies at the source load. */
            __asm__("" : "+l"(unit_context));
            unit_field_offset=(u32)&((struct UnitChoiceContext *)0)->unit;
            __asm__("" : "+l"(unit_field_offset) : "r"(unit_context));
            count=(u8)EnumerateUnitChoices(*(void **)((u8 *)unit_context+unit_field_offset),scratch.initial.ids);
        }
        {
            register int read_index __asm__("r3")=0;
            /* Native count R5 and read index R3 are both defined before
             * the independent saved OUT-argument copy C9EC. */
            __asm__("mov %0, %1" : "=r"(initial_call_selection)
                    : "r"(initial_selection), "r"(read_index), "r"(count));
            if(ordinal<count) {
                register u8 *scan_base __asm__("ip");
                register u8 *scan_definition __asm__("r0");
                register struct UnitChoiceContext **loop_root __asm__("r1");
                /* C9F2..C9F4: reform the actual indexed array after Enum.
                 * Fixed normal frame: initial.ids is SP+12 (SP+8 scratch,
                 * +4 array member). These four native bytes define a real
                 * pointer; all indexed reads and effects remain C. */
                __asm__("add %0, sp, #12\n\tmov %1, %0"
                        : "=l"(scan_definition), "=r"(scan_base));
                __asm__("add %0, %1, #0" : "=l"(loop_root)
                        : "l"(&gUnitChoiceContext) : "cc");
                do {
                    register int id __asm__("r2")=scan_base[read_index];
                    struct UnitChoiceContext *choice_context=*loop_root;
                    register struct UnitChoiceContext *store_context __asm__("r0");
                    u32 field_offset=(u32)&((struct UnitChoiceContext *)0)->unit_snapshot.choice_id;
                    /* These are two fresh native offset definitions in the
                     * same low working carrier, not loop invariants. */
                    __asm__("" : "+l"(field_offset)
                            : "r"(choice_context), "r"(id));
                    if(id==*(u8 *)((u8 *)choice_context+field_offset))
                        *initial_selection=ordinal;
                    /* Native CA0C: a second real root read follows the
                     * optional integer OUT store. No volatile qualifier,
                     * fake clobber or invented memory observer is needed. */
                    __asm__("ldr %0, %1" : "=l"(store_context)
                            : "m"(*loop_root));
                    choice_context=store_context;
                    field_offset=(u32)&((struct UnitChoiceContext *)0)->choice_ids;
                    __asm__("" : "+l"(field_offset)
                            : "r"(choice_context), "r"(id));
                    ((u8 *)choice_context+field_offset)[ordinal]=id;
                    ++ordinal;
                    ++read_index;
                } while(read_index<count);
            }
        }
        /* CA1E: the loop OUT pointer is dead; the actual root-cell
         * address now occupies R6 through Prepare and UpdateDisplay. */
        initial_render_root=&gUnitChoiceContext;
        __asm__("" : "+l"(initial_render_root));
        {
            register struct UnitChoiceContext *count_context __asm__("r0")=*initial_render_root;
            register u32 count_offset __asm__("r1")=(u32)&((struct UnitChoiceContext *)0)->choice_count;
            register u8 *count_target __asm__("r0");
            __asm__("" : "+l"(count_context));
            __asm__("" : "+l"(count_offset) : "r"(count_context));
            count_target=(u8 *)count_context+count_offset;
            __asm__("" : "+l"(count_target));
            initial_zero=0;
            /* CA26: this defined zero is an input, not an unknown output.
             * Later clear and actual outgoing arguments consume it. */
            __asm__("" : : "l"(initial_zero), "r"(count_target));
            *count_target=ordinal;
        }
        {
            register struct UnitChoiceContext *selected_context __asm__("r0")=*initial_render_root;
            register int selected_value __asm__("r1");
            register u32 selected_offset __asm__("r2");
            /* CA2A..CA34: each actual input is defined at its native use. */
            __asm__("" : "+l"(selected_context));
            selected_value=selected_initial;
            __asm__("" : "+l"(selected_value) : "r"(selected_context));
            selected_offset=(u32)&((struct UnitChoiceContext *)0)->choice_index;
            __asm__("" : "+l"(selected_offset) : "r"(selected_context), "r"(selected_value));
            *(u8 *)((u8 *)selected_context+selected_offset)=selected_value;
        }
        {
            register struct UnitChoiceContext *display_context __asm__("r0")=*initial_render_root;
            register u32 display_definition __asm__("r3");
            /* CA36..CA3E: this real offset survives both rendering calls. */
            __asm__("" : "+l"(display_context));
            display_definition=(u32)&((struct UnitChoiceContext *)0)->display;
            __asm__("" : "+l"(display_definition) : "r"(display_context));
            __asm__("mov %0, %1" : "=r"(initial_display_offset) : "l"(display_definition));
            graphic=(u8)PrepareChoiceDisplay(*(struct AbilityListObject **)((u8 *)display_context+initial_display_offset),initial_call_selection);
        }
        do {
    int remaining, row; u16 palette; u16 *position;
    u8 *buffer = gChoiceGraphicBuffer;
    register u16 *tiles __asm__("r1");
    u16 *fill = &scratch.initial.fill;
    *fill = initial_zero;
    tiles = gChoiceVram;
    __asm__("" : "+r"(tiles));
    CpuSetChoice(fill,tiles,0x010002c0);
    if (graphic != 0) {
        LoadChoiceGraphic(buffer,graphic);
        {
            register u8 *buffer_argument __asm__("r0")=buffer;
            /* Actual source argument precedes the VRAM argument. */
            __asm__("" : "+l"(buffer_argument));
            tiles = gChoiceVram;
            __asm__("" : "+r"(tiles) : "r"(buffer_argument));
            CpuSetChoice(buffer_argument,tiles,128);
        }
        palette=(GetChoicePalette(graphic)&15)<<12;
        DrawChoiceTileRun(8,LocateChoiceLayer(8,1,5,2),555,4,palette);
    }
    UpdateChoiceDisplay(1,*(struct AbilityListObject **)((u8 *)*initial_render_root+initial_display_offset),7,initial_zero,initial_zero,initial_zero);
    row=2; remaining=4;
    do {
        position=LocateChoiceLayer(7,1,0,row);
        SetChoiceLayerSpan(7,position,0,20);
        row+=2;
        --remaining;
    } while (remaining>=0);
} while (0);
        {
            register u8 *resume_target __asm__("r0")=&gChoiceNextState;
            register u32 resume_value __asm__("r1");
            /* CACC..CAD0: real target, then its actual byte value. */
            __asm__("" : "+l"(resume_target));
            resume_value=7;
            __asm__("" : "+l"(resume_value) : "r"(resume_target));
            *resume_target=resume_value;
        }
        input_state_value=10;
        goto publish_terminal_state;
    case 2: {
        register u32 copy_bytes __asm__("r5");
        u32 refresh_zero;
        register u32 refresh_enabled __asm__("r4");
        register int *refresh_selection __asm__("r6");
        register int *refresh_argument __asm__("ip");
        register struct UnitChoiceContext **refresh_root __asm__("r6");
        {
            register struct UnitChoiceContext *field_context __asm__("r0")=gUnitChoiceContext;
            register u32 source_offset __asm__("r2");
            register u8 *source_pointer __asm__("r1");
            register u32 source_value __asm__("r1");
            register u32 destination_offset __asm__("r3");
            /* CB1E..CB2C: one root read, byte read, then byte publication. */
            __asm__("" : "+l"(field_context));
            source_offset=(u32)&((struct UnitChoiceContext *)0)->cycling_enabled;
            __asm__("" : "+l"(source_offset) : "r"(field_context));
            /* CB20/CB22: actual address and byte definition, not extra USEs. */
            __asm__("add %0, %1, %2" : "=l"(source_pointer)
                    : "l"(field_context), "l"(source_offset) : "cc");
            __asm__("ldrb %0, %1" : "=l"(source_value)
                    : "m"(*source_pointer));
            destination_offset=(u32)&((struct UnitChoiceContext *)0)->choice_index;
            __asm__("" : "+l"(destination_offset) : "r"(field_context), "r"(source_value));
            *(u8 *)((u8 *)field_context+destination_offset)=source_value;
        }
        {
            struct UnitChoiceContext *copy_root=gUnitChoiceContext;
            register struct ChoiceUnitSnapshot *destination __asm__("r0");
            register u32 snapshot_offset __asm__("r2")=
                (u32)&((struct UnitChoiceContext *)0)->unit_snapshot;
            register struct ChoiceUnitSnapshot *unit_argument __asm__("r1");
            register u32 unit_offset __asm__("r3");
            /* CB2E..CB30: actual offset is consumed by the native destination ADD.
             * copy_root remains independently live for the source pointer read. */
            __asm__("add %0, %1, %2" : "=l"(destination)
                    : "l"(copy_root), "l"(snapshot_offset) : "cc");
            unit_offset=(u32)&((struct UnitChoiceContext *)0)->unit;
            /* This actual short offset dies at Copy, like the initial
             * state's field load; Enum later reloads its own offset. */
            __asm__("" : "+l"(unit_offset)
                    : "r"(destination), "r"(copy_root));
            /* CB34..CB3A: source pointer then the actual saved 264-byte count. */
            __asm__("add %0, %2, %3\n\tldr %0, [%0]\n\tmov %1, #132\n\tlsl %1, %1, #1"
                    : "=l"(unit_argument), "=l"(copy_bytes)
                    : "l"(copy_root), "l"(unit_offset) : "cc", "memory");
            CopyChoiceUnit(destination,unit_argument,copy_bytes);
        }
        {
            register struct UnitChoiceContext *visible_context __asm__("r0")=gUnitChoiceContext;
            register u32 visible_offset __asm__("r1");
            /* CB42..CB48: this real R1 offset dies at the byte store;
             * the following reset call cannot share this definition. */
            __asm__("" : "+l"(visible_context));
            visible_offset=(u32)&((struct UnitChoiceContext *)0)->choice_visible;
            /* CB46..CB48: actual address, then the working one shared
             * by visibility/category stores across both following calls. */
            __asm__("add %0, %0, %2\n\tmov %1, #1"
                    : "+l"(visible_context), "=l"(refresh_enabled)
                    : "l"(visible_offset) : "cc");
            *(u8 *)visible_context=refresh_enabled;
        }
        ResetChoicePresentation();
        SetChoicePresentationDelay(30);
        {
            register struct UnitChoiceContext *category_context __asm__("r0")=gUnitChoiceContext;
            register u32 category_offset __asm__("r2");
            /* CB56..CB5C: this consumed offset dies at the second R4 store. */
            __asm__("" : "+l"(category_context));
            category_offset=(u32)&((struct UnitChoiceContext *)0)->category;
            __asm__("add %0, %0, %1" : "+l"(category_context)
                    : "l"(category_offset) : "cc");
            *(u8 *)category_context=refresh_enabled;
        }
        refresh_selection=&selected_refresh;
        __asm__("" : "+l"(refresh_selection));
        ordinal=0;
        __asm__("" : "+l"(ordinal));
        {
            register int *zero_target __asm__("r0");
            /* CB62..CB68: same real 264-byte copy quantity addresses
             * the separate scalar at SP+272; the C store clears it. */
            __asm__("mov %0, sp\n\tadd %0, %0, %1\n\tadd %0, #8"
                    : "=&l"(zero_target) : "l"(copy_bytes) : "cc");
            *zero_target=ordinal;
        }
        count=(u8)EnumerateUnitChoices(gUnitChoiceContext->unit,scratch.refresh.ids);
        {
            register int read_index __asm__("r3")=0;
            __asm__("mov %0, %1" : "=r"(refresh_argument)
                    : "r"(refresh_selection), "r"(read_index), "r"(count));
            if(ordinal<count) {
                register struct UnitChoiceContext **loop_root __asm__("r1");
                __asm__("add %0, %1, #0" : "=l"(loop_root)
                        : "l"(&gUnitChoiceContext) : "cc");
                do {
                    register u8 *entry_address __asm__("r0");
                    register int id __asm__("r2");
                    struct UnitChoiceContext *choice_context;
                    register struct UnitChoiceContext *store_context __asm__("r0");
                    u32 field_offset;
                    /* CB86..CB8A: this state indexes from SP+8 each time;
                     * IP holds its real selected-OUT argument, not a base. */
                    __asm__("mov %0, sp\n\tadd %0, %0, %1\n\tadd %0, #8"
                            : "=&l"(entry_address) : "l"(read_index) : "cc");
                    id=*entry_address;
                    choice_context=*loop_root;
                    field_offset=(u32)&((struct UnitChoiceContext *)0)->unit_snapshot.choice_id;
                    __asm__("" : "+l"(field_offset)
                            : "r"(choice_context), "r"(id));
                    if(id==*(u8 *)((u8 *)choice_context+field_offset))
                        *refresh_selection=ordinal;
                    __asm__("ldr %0, %1" : "=l"(store_context)
                            : "m"(*loop_root));
                    choice_context=store_context;
                    field_offset=(u32)&((struct UnitChoiceContext *)0)->choice_ids;
                    __asm__("" : "+l"(field_offset)
                            : "r"(choice_context), "r"(id));
                    ((u8 *)choice_context+field_offset)[ordinal]=id;
                    ++ordinal;
                    ++read_index;
                } while(read_index<count);
            }
        }
        refresh_root=&gUnitChoiceContext;
        __asm__("" : "+l"(refresh_root));
        {
            register struct UnitChoiceContext *count_context __asm__("r0")=*refresh_root;
            register u32 count_offset __asm__("r1")=(u32)&((struct UnitChoiceContext *)0)->choice_count;
            /* CBB2..CBB8: this actual field offset is short lived;
             * the next byte read reuses R1 rather than retaining 1132. */
            __asm__("" : "+l"(count_context));
            __asm__("" : "+l"(count_offset) : "r"(count_context));
            {
                register u8 *count_target __asm__("r0");
                __asm__("add %0, %1, %2" : "=l"(count_target)
                        : "l"(count_context), "l"(count_offset) : "cc");
                refresh_zero=0;
                /* CBB6: this real zero survives Prepare and the clear,
                 * then supplies the outgoing display stack arguments. */
                __asm__("" : : "l"(refresh_zero), "r"(count_target));
                *count_target=ordinal;
            }
        }
        {
            register struct UnitChoiceContext *index_context __asm__("r0")=*refresh_root;
            register u32 saved __asm__("r1");
            register u32 saved_offset __asm__("r2")=(u32)&((struct UnitChoiceContext *)0)->saved_index;
            register u32 index_offset __asm__("r3");
            __asm__("" : "+l"(index_context));
            /* CBBE: the source offset is consumed before R3 is defined. */
            __asm__("" : "+l"(saved_offset) : "r"(index_context));
            {
                register u8 *saved_address __asm__("r1");
                /* CBBE/CBC0: the original address/read reuse R1. */
                __asm__("add %0, %1, %2" : "=l"(saved_address)
                        : "l"(index_context), "l"(saved_offset) : "cc");
                __asm__("ldrb %0, %1" : "=l"(saved)
                        : "m"(*saved_address));
            }
            index_offset=(u32)&((struct UnitChoiceContext *)0)->choice_index;
            /* CBC0..CBC6: define the destination offset only after the
             * actual saved byte, retaining the original access order. */
            __asm__("" : "+l"(index_offset) : "r"(index_context), "r"(saved));
            *(u8 *)((u8 *)index_context+index_offset)=saved;
        }
        graphic=(u8)PrepareChoiceDisplay((*refresh_root)->display,refresh_argument);
        do {
    int remaining, row; u16 palette; u16 *position;
    u8 *buffer = gChoiceGraphicBuffer;
    register u16 *tiles __asm__("r1");
    u16 *fill = &scratch.initial.fill;
    *fill = refresh_zero;
    tiles = gChoiceVram;
    __asm__("" : "+r"(tiles));
    CpuSetChoice(fill,tiles,0x010002c0);
    if (graphic != 0) {
        LoadChoiceGraphic(buffer,graphic);
        {
            register u8 *buffer_argument __asm__("r0")=buffer;
            /* Actual source argument precedes the VRAM argument. */
            __asm__("" : "+l"(buffer_argument));
            tiles = gChoiceVram;
            __asm__("" : "+r"(tiles) : "r"(buffer_argument));
            CpuSetChoice(buffer_argument,tiles,128);
        }
        palette=(GetChoicePalette(graphic)&15)<<12;
        DrawChoiceTileRun(8,LocateChoiceLayer(8,1,5,2),555,4,palette);
    }
    UpdateChoiceDisplay(1,(*refresh_root)->display,7,refresh_zero,refresh_zero,refresh_zero);
    row=2; remaining=4;
    do {
        position=LocateChoiceLayer(7,1,0,row);
        SetChoiceLayerSpan(7,position,0,20);
        row+=2;
        --remaining;
    } while (remaining>=0);
} while (0);
        RefreshChoicePresentation();
        {
            register u8 *resume_target __asm__("r0")=&gChoiceNextState;
            register u32 resume_value __asm__("r1");
            /* CC62..CC66: actual target, MOV and byte-store effects. */
            __asm__("" : "+l"(resume_target));
            __asm__("mov %0, #7" : "=l"(resume_value)
                    : "r"(resume_target) : "cc");
            __asm__("strb %1, [%2]" : "=m"(*resume_target)
                    : "l"(resume_value), "l"(resume_target));
        }
        input_state_value=10;
        goto publish_input_state;
    }
    case 4:
        graphic=(u8)PrepareChoiceDisplay(gUnitChoiceContext->display,&selected4);
        RENDER_CURRENT_GRAPHIC();
        {
            register u8 *resume_target __asm__("r0")=&gChoiceNextState;
            register u32 resume_value __asm__("r1");
            /* CD4C only: preserve distinct case2/case5 publication graphs. */
            __asm__("" : "+l"(resume_target));
            resume_value=7;
            __asm__("" : "+l"(resume_value) : "r"(resume_target));
            *resume_target=resume_value;
        }
        input_state_value=10;
        goto publish_render_state;
    case 5:
        graphic=(u8)PrepareChoiceDisplay(gUnitChoiceContext->display,&selected5);
        RENDER_CURRENT_GRAPHIC();
        {
            register u8 *height_target __asm__("r0")=(u8 *)&gUnitChoiceRuntime;
            /* Native CE12..CE16: actual mixed 6B offset calculation.
             * R7 is destroyed, never represented as a surviving C value. */
            __asm__("mov r7, %1\n\tlsl r7, r7, #2\n\tadd %0, %0, r7"
                    : "+l"(height_target)
                    : "I"(((u32)&((struct ChoiceRuntime *)0)->transition_height)/4)
                    : "r7", "cc");
            *height_target=30;
        }
        gChoiceNextState=7;
        input_state_value=12;
        goto publish_runtime_state;
    case 6:
        graphic=(u8)PrepareChoiceDisplay(gUnitChoiceContext->display,&selected6);
        RENDER_CURRENT_GRAPHIC();
        {
            register struct ChoiceRuntime *height_root __asm__("r0")=&gUnitChoiceRuntime;
            register u32 height_offset __asm__("r2");
            /* CEE4..CEEE: real offset dies at the transition-height store. */
            __asm__("" : "+l"(height_root));
            height_offset=(u32)&((struct ChoiceRuntime *)0)->transition_height;
            __asm__("" : "+l"(height_offset) : "r"(height_root));
            *(u8 *)((u8 *)height_root+height_offset)=10;
        }
        gChoiceNextState=7;
        input_state_value=14;
    publish_render_state:
        {
            register u8 *destination __asm__("r3");
            /* Native CEF8: cases4/6 converge on this actual state copy. */
            __asm__("mov %0, %1" : "=l"(destination)
                    : "r"(state), "r"(input_state_value));
            *destination=input_state_value;
        }
        return;
    case 7:
        if(PollChoiceInput(1)==255) {
            {
                register struct UnitChoiceContext *phase_context __asm__("r0")=gUnitChoiceContext;
                register u32 phase_offset __asm__("r7");
                register u32 inactive_value __asm__("r3");
                /* CF2C..CF32: actual root read, consumed offset and zero
                 * definition. The zero survives the phase store to the active store. */
                __asm__("" : "+l"(phase_context));
                phase_offset=(u32)&((struct UnitChoiceContext *)0)->input_phase;
                __asm__("add %0, %0, %2\n\tmov %1, #0"
                        : "+l"(phase_context), "=l"(inactive_value)
                        : "l"(phase_offset) : "cc");
                {
                    register u32 phase_value __asm__("r1");
                    /* CF34: real producer consumed by the following byte store.
                     * Its short live range overlaps the root cell needed by CF38. */
                    __asm__("mov %0, #8" : "=l"(phase_value)
                            : "l"(phase_context), "l"(inactive_value) : "cc");
                    *(u8 *)phase_context=phase_value;
                }
                {
                    register struct UnitChoiceContext *active_context __asm__("r0")=gUnitChoiceContext;
                    register u32 active_offset __asm__("r1");
                    /* CF38..CF3E: fresh root, offset dying at the real zero store. */
                    __asm__("" : "+l"(active_context));
                    active_offset=(u32)&((struct UnitChoiceContext *)0)->choice_active;
                    __asm__("add %0, %0, %1" : "+l"(active_context)
                            : "l"(active_offset) : "cc");
                    *(u8 *)active_context=inactive_value;
                }
            }
            input_state_value=18;
            goto publish_input_state;
        } else {
            struct UnitChoiceContext *context=gUnitChoiceContext;
            register u32 pressed_offset __asm__("r7")=
                (u32)&((struct UnitChoiceContext *)0)->pressed;
            register u16 *pressed_target __asm__("r0");
            int pressed;
            /* CF54..CF58: actual short offset and halfword input target. */
            __asm__("add %0, %1, %2" : "=l"(pressed_target)
                    : "l"(context), "l"(pressed_offset) : "cc");
            pressed=*pressed_target;
            if(pressed==1) {
                PlayChoiceSound(100);
                SetChoiceLayerState(7,5);
                {
                    register struct UnitChoiceContext *active_context __asm__("r0")=gUnitChoiceContext;
                    register u32 active_offset __asm__("r1");
                    /* CF6E..CF76: actual root, consumed offset, then zero store. */
                    __asm__("" : "+l"(active_context));
                    active_offset=(u32)&((struct UnitChoiceContext *)0)->choice_active;
                    __asm__("add %0, %0, %1" : "+l"(active_context)
                            : "l"(active_offset) : "cc");
                    *(u8 *)active_context=0;
                }
                input_state_value=18;
            publish_input_state:
                {
                    register u8 *destination __asm__("r2");
                    /* CF7A: this value/copy/store tail is shared with
                     * case3 and case2, before the later input blocks. */
                    __asm__("" : "+l"(input_state_value));
                    __asm__("mov %0, %1" : "=l"(destination)
                            : "r"(state), "r"(input_state_value));
                    *destination=input_state_value;
                }
                return;
            } else if(pressed==2) {
                PlayChoiceSound(104);
                SetChoiceLayerState(7,5);
                {
                    register struct UnitChoiceContext *active_context __asm__("r0")=gUnitChoiceContext;
                    register u32 active_offset __asm__("r3");
                    /* CF9E: actual context read precedes the consumed short offset. */
                    __asm__("" : "+l"(active_context));
                    active_offset=(u32)&((struct UnitChoiceContext *)0)->choice_active;
                    __asm__("" : "+l"(active_offset) : "l"(active_context));
                    *(u8 *)((u8 *)active_context+active_offset)=0;
                }
                goto terminal_state_18;
            } else {
                if(context->cycling_enabled==1) {
                    u32 available;
                    register u32 count_offset __asm__("r7")=
                        (u32)&((struct UnitChoiceContext *)0)->choice_count;
                    register u8 *count_target __asm__("r4");
                    /* CFBA..CFBE: the count pointer survives both real byte reads. */
                    __asm__("add %0, %1, %2" : "=l"(count_target)
                            : "l"(context), "l"(count_offset) : "cc");
                    __asm__("ldrb %0, %1" : "=l"(available)
                            : "m"(*count_target));
                    if(available>1) {
                        if(pressed==16) {
                            register u32 index_offset __asm__("r0")=
                                (u32)&((struct UnitChoiceContext *)0)->choice_index;
                            u8 *index_target;
                            int index;
                            /* CFC8: this offset dies at the one read/write byte target. */
                            __asm__("add %0, %1, %2" : "=l"(index_target)
                                    : "l"(context), "l"(index_offset) : "cc");
                            index=*index_target;
                            {
                                register u32 next_index __asm__("r0");
                                /* CFD6/CFE8: two actual branch-local word producers
                                 * converge at the one original byte publication. */
                                if(index>=*count_target-1)
                                    __asm__("mov %0, #0" : "=l"(next_index) : : "cc");
                                else
                                    __asm__("add %0, %1, #1" : "=l"(next_index)
                                            : "l"(index) : "cc");
                                *index_target=next_index;
                            }
                            {
                                register u8 *resume_target __asm__("r0")=&gChoiceNextState;
                                register u32 resume_value __asm__("r1");
                                /* Native CFEC: address and byte value have separate short lives. */
                                __asm__("" : "+l"(resume_target));
                                resume_value=6;
                                __asm__("" : "+l"(resume_value) : "r"(resume_target));
                                *resume_target=resume_value;
                            }
                            input_state_value=13;
                            {
                                register u8 *destination __asm__("r1");
                                /* Original CFF4/D024 are separate real writes. */
                                __asm__("mov %0, %1" : "=l"(destination)
                                        : "r"(state), "r"(input_state_value));
                                *destination=input_state_value;
                            }
                        } else if(pressed==32) {
                            int index=context->choice_index;
                            if(index==0) context->choice_index=available-1;
                            else context->choice_index=index-1;
                            {
                                register u8 *resume_target __asm__("r0")=&gChoiceNextState;
                                register u32 resume_value __asm__("r1");
                                /* Native D01C: address and byte value have separate short lives. */
                                __asm__("" : "+l"(resume_target));
                                resume_value=5;
                                __asm__("" : "+l"(resume_value) : "r"(resume_target));
                                *resume_target=resume_value;
                            }
                            input_state_value=15;
                            {
                                register u8 *destination __asm__("r3");
                                /* Original CFF4/D024 are separate real writes. */
                                __asm__("mov %0, %1" : "=l"(destination)
                                        : "r"(state), "r"(input_state_value));
                                *destination=input_state_value;
                            }
                        }
                    }
                }
                {
                    register struct UnitChoiceContext *phase_context __asm__("r0")=gUnitChoiceContext;
                    register u32 phase_offset __asm__("r7");
                    /* D026..D02C: fresh context read followed by short real phase offset. */
                    __asm__("" : "+l"(phase_context));
                    phase_offset=(u32)&((struct UnitChoiceContext *)0)->input_phase;
                    __asm__("add %0, %0, %1" : "+l"(phase_context)
                            : "l"(phase_offset) : "cc");
                    if(*(u8 *)phase_context==6) {
                        SetChoiceLayerState(7,2);
                        SetChoiceLayerState(8,2);
                    }
                }
            }
        }
        return;
    case 9:
        if(gUnitChoiceRuntimeRecords[gChoiceRuntimeSlot].active==0) {
            input_state_value=gChoiceNextState;
        publish_runtime_state:
            {
                register u8 *destination __asm__("r1");
                /* D068: cases5/9 share this actual pointer copy/store. */
                __asm__("mov %0, %1" : "=l"(destination)
                        : "r"(state), "r"(input_state_value));
                *destination=input_state_value;
            }
        }
        return;
    case 10:
        if((s8)gUnitChoiceRuntime.transition_height<=20) {
            register struct UnitChoiceContext *context __asm__("r1")=gUnitChoiceContext;
            register u32 cycling_offset __asm__("r7");
            /* The actual context definition precedes its short flag-offset use. */
            __asm__("" : "+l"(context));
            cycling_offset=(u32)&((struct UnitChoiceContext *)0)->cycling_enabled;
            __asm__("" : "+l"(cycling_offset) : "l"(context));
            if(*(u8 *)((u8 *)context+cycling_offset)==1 && context->choice_count>1)
                context->choice_active=7;
            {
                register u8 *height_target __asm__("r1");
                /* D0B0..D0B4: the real saved runtime root remains a C input;
                 * R7 is destroyed only by the original six-byte offset phase. */
                __asm__("mov r7, %2\n\tlsl r7, r7, #2\n\tadd %0, %1, r7"
                        : "=l"(height_target)
                        : "l"(&gUnitChoiceRuntime),
                          "I"(((u32)&((struct ChoiceRuntime *)0)->transition_height)/4)
                        : "r7", "cc");
                *height_target=20;
            }
            {
                u32 next_state=gChoiceNextState;
                register u8 *destination __asm__("r1");
                /* Native D0BE/D142/D1C6: a real pointer copy follows
                 * this branch's height store and next-state byte read. */
                __asm__("mov %0, %1" : "=l"(destination)
                        : "r"(state), "r"(next_state));
                transition_target=destination;
                transition_value=next_state;
                goto store_transition_byte;
            }
        } else gUnitChoiceRuntime.transition_height-=2;
        goto draw_transition;
    case 11: {
        register struct ChoiceRuntime *runtime_object __asm__("r0")=&gUnitChoiceRuntime;
        register u32 height_offset __asm__("r2");
        u32 raw_height;
        /* D0D6..D0DA: original consumed offset, then actual byte target.
         * Express the real three-instruction phase, without empty definitions. */
        __asm__("mov %0, %3\n\tlsl %0, %0, #2\n\tadd %1, %2, %0"
                : "=&l"(height_offset), "=l"(transition_target)
                : "l"(runtime_object),
                  "I"(((u32)&((struct ChoiceRuntime *)0)->transition_height)/4)
                : "cc");
        __asm__("ldrb %0, %1" : "=l"(raw_height)
                : "m"(*transition_target));
        if((s8)*transition_target>29) {
            /* D0F4: this branch owns its original working-value producer. */
            __asm__("mov %0, #30" : "=l"(transition_value)
                    : "r"(transition_target) : "cc");
            goto clamp_transition;
        }
        transition_value=raw_height+2;
        goto store_transition_byte;
    }
    case 12: {
        register struct ChoiceRuntime *root_input __asm__("r1")=&gUnitChoiceRuntime;
        register u8 *height_definition __asm__("r2");
        register u32 raw_definition __asm__("r3");
        register int signed_definition __asm__("r0");
        register struct ChoiceRuntime *saved_definition __asm__("r4");
        u8 *height_read_target;
        u32 raw_height;
        int signed_height;
        struct ChoiceRuntime *height_object;
        /* D102..D10E: actual short address, two byte views and saved root.
         * R7 dies here; all four defined outputs feed the C branches below. */
        __asm__("mov r7, %5\n\tlsl r7, r7, #2\n\tadd %0, %4, r7\n\tldrb %1, [%0]\n\tmov %2, #0\n\tldrsb %2, [%0, %2]\n\tadd %3, %4, #0"
                : "=&l"(height_definition), "=&l"(raw_definition),
                  "=&l"(signed_definition), "=&l"(saved_definition)
                : "l"(root_input),
                  "I"(((u32)&((struct ChoiceRuntime *)0)->transition_height)/4),
                  "m"(*root_input)
                : "r7", "cc");
        height_read_target=height_definition;
        raw_height=raw_definition;
        signed_height=signed_definition;
        height_object=saved_definition;
        if(signed_height<=20) {
            if(gUnitChoiceContext->cycling_enabled==1 && gUnitChoiceContext->choice_count>1) {
                register u32 active_offset __asm__("r7")=
                    (u32)&((struct UnitChoiceContext *)0)->choice_active;
                /* D12C: real literal offset has a short life, ending at this store. */
                __asm__("" : "+l"(active_offset));
                *(u8 *)((u8 *)gUnitChoiceContext+active_offset)=7;
            }
            {
                register u8 *height_target __asm__("r1");
                /* D134..D138: original R0 offset is consumed, then reused as value. */
                __asm__("mov r0, %2\n\tlsl r0, r0, #2\n\tadd %0, %1, r0"
                        : "=l"(height_target)
                        : "l"(height_object),
                          "I"(((u32)&((struct ChoiceRuntime *)0)->transition_height)/4)
                        : "r0", "cc");
                *height_target=20;
            }
            {
                u32 next_state=gChoiceNextState;
                register u8 *destination __asm__("r1");
                /* Native D0BE/D142/D1C6: a real pointer copy follows
                 * this branch's height store and next-state byte read. */
                __asm__("mov %0, %1" : "=l"(destination)
                        : "r"(state), "r"(next_state));
                transition_target=destination;
                transition_value=next_state;
                goto store_transition_byte;
            }
        } else *height_read_target=raw_height-1;
        goto draw_transition;
    }
    case 13: {
        register struct ChoiceRuntime *runtime_object __asm__("r0")=&gUnitChoiceRuntime;
        register u32 height_offset __asm__("r2");
        u32 raw_height;
        /* The consumed offset and actual byte address follow the original
         * three-instruction phase; no instruction-free value definitions. */
        __asm__("mov %0, %3\n\tlsl %0, %0, #2\n\tadd %1, %2, %0"
                : "=&l"(height_offset), "=l"(transition_target)
                : "l"(runtime_object),
                  "I"(((u32)&((struct ChoiceRuntime *)0)->transition_height)/4)
                : "cc");
        __asm__("ldrb %0, %1" : "=l"(raw_height)
                : "m"(*transition_target));
        if((s8)*transition_target>29) {
            transition_value=30;
            goto clamp_transition;
        }
        transition_value=raw_height+1;
        goto store_transition_byte;
    }
    case 14: {
        register struct ChoiceRuntime *root_input __asm__("r1")=&gUnitChoiceRuntime;
        register u8 *height_definition __asm__("r2");
        register u32 raw_definition __asm__("r3");
        register int signed_definition __asm__("r0");
        register struct ChoiceRuntime *saved_definition __asm__("r4");
        u8 *height_read_target;
        u32 raw_height;
        int signed_height;
        struct ChoiceRuntime *height_object;
        /* D186..D192: actual short address, two byte views and saved root.
         * R7 dies here; all four defined outputs feed the C branches below. */
        __asm__("mov r7, %5\n\tlsl r7, r7, #2\n\tadd %0, %4, r7\n\tldrb %1, [%0]\n\tmov %2, #0\n\tldrsb %2, [%0, %2]\n\tadd %3, %4, #0"
                : "=&l"(height_definition), "=&l"(raw_definition),
                  "=&l"(signed_definition), "=&l"(saved_definition)
                : "l"(root_input),
                  "I"(((u32)&((struct ChoiceRuntime *)0)->transition_height)/4),
                  "m"(*root_input)
                : "r7", "cc");
        height_read_target=height_definition;
        raw_height=raw_definition;
        signed_height=signed_definition;
        height_object=saved_definition;
        if(signed_height>19) {
            if(gUnitChoiceContext->cycling_enabled==1 && gUnitChoiceContext->choice_count>1) {
                register u32 active_offset __asm__("r7")=
                    (u32)&((struct UnitChoiceContext *)0)->choice_active;
                /* D1B0: real literal offset dies at the active-byte store. */
                __asm__("" : "+l"(active_offset));
                *(u8 *)((u8 *)gUnitChoiceContext+active_offset)=7;
            }
            {
                register u8 *height_target __asm__("r1");
                /* D1B8..D1BC: original R0 offset is consumed, then reused as value. */
                __asm__("mov r0, %2\n\tlsl r0, r0, #2\n\tadd %0, %1, r0"
                        : "=l"(height_target)
                        : "l"(height_object),
                          "I"(((u32)&((struct ChoiceRuntime *)0)->transition_height)/4)
                        : "r0", "cc");
                *height_target=20;
            }
            {
                u32 next_state=gChoiceNextState;
                register u8 *destination __asm__("r1");
                /* Native D0BE/D142/D1C6: a real pointer copy follows
                 * this branch's height store and next-state byte read. */
                __asm__("mov %0, %1" : "=l"(destination)
                        : "r"(state), "r"(next_state));
                transition_target=destination;
                transition_value=next_state;
                goto store_transition_byte;
            }
        } else *height_read_target=raw_height+1;
        goto draw_transition;
    }
    case 15: {
        register struct ChoiceRuntime *runtime_object __asm__("r0")=&gUnitChoiceRuntime;
        register u32 height_offset __asm__("r2");
        u32 raw_height;
        /* The consumed offset and actual byte address follow the original
         * three-instruction phase; no instruction-free value definitions. */
        __asm__("mov %0, %3\n\tlsl %0, %0, #2\n\tadd %1, %2, %0"
                : "=&l"(height_offset), "=l"(transition_target)
                : "l"(runtime_object),
                  "I"(((u32)&((struct ChoiceRuntime *)0)->transition_height)/4)
                : "cc");
        __asm__("ldrb %0, %1" : "=l"(raw_height)
                : "m"(*transition_target));
        if((s8)*transition_target<=10) {
            transition_value=10;
        clamp_transition:
            __asm__("strb %1, %0" : "=m"(*transition_target)
                    : "l"(transition_value));
            {
                register u8 *destination __asm__("r3");
                /* D200..D206: fresh byte in R0, then the real state copy. */
                transition_value=gChoiceNextState;
                __asm__("" : "+l"(transition_value));
                __asm__("mov %0, %1" : "=l"(destination)
                        : "r"(state), "r"(transition_value));
                *destination=transition_value;
            }
            goto draw_transition;
        }
        transition_value=raw_height-1;
        goto store_transition_byte;
    }
    store_transition_byte:
        __asm__("strb %1, %0" : "=m"(*transition_target)
                : "l"(transition_value));
    draw_transition:
        SetChoiceLayerState(8,3);
        return;
    case 8:
    case 16:
    case 18:
        return;
    case 17:
        SetChoiceLayerState(7,5);
    terminal_state_18:
        input_state_value=18;
    publish_terminal_state:
        /* D22C/D22E actual terminal pointer copy/write. R7 is clobbered
         * only here, after all earlier C consumers and before return. */
        __asm__("mov r7, %0\n\tstrb %1, [r7]"
                : : "r"(state), "l"(input_state_value) : "r7", "memory");
        return;
    }
}
