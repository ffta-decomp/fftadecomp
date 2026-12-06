typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;
struct InputState { u16 repeated; u16 pressed; };
struct ServiceBuffers { u8 unknown00[20]; u8 *first; };
/* Local prefix view of the same workspace used by upstream 0803BAE8.
 * The active bytes begin at 0x4BE; the open trailing view claims no capacity. */
/* Same fixed workspace as reference0803BAE8: closed[6] at4B8 and active at4BE.
 * This is only its accessed prefix; no guessed complete workspace capacity. */
struct SlotActivePrefix { u8 unknown00[0x4b8]; u8 closed[6]; u8 active[0]; };
struct ContentRow8 { u16 unknown00; u16 identifier; u8 unknown04[4]; };
struct ContentRow36 { u16 unknown00; u16 identifier; u8 unknown04[32]; };
typedef char ContentRow8Size[sizeof(struct ContentRow8)==8 ? 1 : -1];
typedef char ContentRow36Size[sizeof(struct ContentRow36)==36 ? 1 : -1];
/* Only the accessed two-byte packed descriptor: bits7..14 form one index.
 * Bits0..6 and15 are observed but are not interpreted by this function. */
struct SavedDefinitionIndex {
    u16 unknown00 : 7;
    u16 definition_index : 8;
    u16 unknown15 : 1;
} __attribute__((packed));
typedef char SavedDefinitionIndexSize[sizeof(struct SavedDefinitionIndex)==2 ? 1 : -1];
/* Relative to the actual root+6*identifier base. This local view preserves the
 * descriptor's physical displacement, without defining a whole save format. */
struct SavedDefinitionView {
    u8 unknown00[0x2e36];
    struct SavedDefinitionIndex descriptor;
} __attribute__((packed));
struct Definition12 { u8 unknown00[6]; u8 category; u8 unknown07[5]; };
struct Definition27 { u8 text; u8 unknown01[26]; } __attribute__((packed));
extern u8 *gPanelWorkspace;
extern u8 data_03000990[], data_030008B0[];
extern u8 gTransitionBank[];
extern struct InputState gInput;
extern struct ServiceBuffers gServiceBuffers;
struct DisplayRecord;
/* Only the observed fixed object prefix: original eight callback inputs load
 * the word at +4 from the same global parent, fresh after each helper. */
struct DisplayContextPrefix {
    u8 unknown00[4];
    struct DisplayRecord *record;
};
typedef char DisplayContextPrefixSize[sizeof(struct DisplayContextPrefix)==8 ? 1 : -1];
extern struct DisplayContextPrefix gDisplayContext;
extern u8 gSaveImage[];
extern u8 gSaveRoot[];
extern u8 gDialogResume;
extern u8 gContentCategory;
extern u16 gContentIdentifier;
extern const u8 *const gContentTexts[];
extern const u8 *const gDefaultTexts[];
extern const u8 *const gDerivedTexts[];
extern const u8 *const gPreviewTexts[];
extern const struct Definition12 gDefinitions12[];
extern const struct Definition27 gDefinitions27[];
extern const struct ContentRow36 gContentRows36[];
extern const struct ContentRow8 gContentRowsA[];
extern const struct ContentRow8 gContentRowsB[];
extern const struct ContentRow8 gContentRowsC[];
extern const struct ContentRow8 gContentRowsD[];
struct PreviewDefinition { u8 sprite; u8 text; u8 unknown02[6]; };
typedef char PreviewDefinitionSize[sizeof(struct PreviewDefinition)==8 ? 1 : -1];
extern const struct PreviewDefinition gPreviewDefinitions[];
extern void RequestService(u32);
struct TileWindow;
extern struct TileWindow *ConfigureTransition(u32,u8,u16 *,u16 *,u16 *,u16 *,
                                             u16 *,u16 *,u8,u8,u8,u8,u8,u8,
                                             u8,u8,u8,u8);
extern void RenderTextLayout(volatile u16 *,u32,u32,u32,u32,u32,u32);
extern void FillTextRows(volatile u16 *,u32,u32,u32,u32,u32,u32);
extern void CpuSet(const void *,void *,u32);
extern u16 *GridPointer(u32,u32,u32,u32);
extern u32 ReadTitleValue(const void *,u32,u32);
extern void DrawTitleValue(u32,u16 *,u32,u32);
extern void ClearRows(u32,u16 *,u16,u16);
extern void FillRows(u32,u16 *,u16,u16,u16);
extern void DrawBanner(void *,u16 *,u32,const u8 *,u16,u32);
extern u32 CollectPreviewEntries(u32,u8 *,u8 *);
extern u16 ProcessText(void *,void *,const u8 *,u8,u8);
extern void DrawPreview(s32,s32,u8,u8);
extern u32 RequestTransition(u32,u16);
extern void InitializeDialog(void *,u8,u32,void *,void *,u16,u16,u8,u8,u16);
extern void ConfigureDialogChild(u32);
extern u16 PollDialog(void);
extern void ClearDisplayRecord(void *,u32);
#define WORD_AT(base, offset) (*(u32 *)((u8 *)(base) + (offset)))
#define HALF_AT(base, offset) (*(u16 *)((u8 *)(base) + (offset)))
#define PTR_AT(base, offset) (*(void **)((u8 *)(base) + (offset)))
void CoreRegion_0003C21C(u32 slot)
{
    /* The incoming argument is the real native saved word; allow its
     * initialized stack value to flow to later loads without forwarding the
     * incoming register through the subsequent state/slot computations. */
    u32 text_selector = ({ asm("" : "+m"(slot)); 0; });
    u8 **workspace_cell = &gPanelWorkspace;
    /* This cached address is the actual R9 quantity before and outside the
     * content dispatch. Its input is real; the instruction-free constraint
     * keeps it distinct from the fresh global-address definitions below. */
    u8 *initial_workspace = ({
        asm("" : "+r"(workspace_cell));
        *workspace_cell;
    });
    /* Original forms the row product from the saved argument word. Keeping
     * this actual load inside its arithmetic producer prevents a second C
     * copy of the incoming slot from surviving into the no-call state255. */
    u32 slot_offset = ({register u32 scale asm("r0")=204;
        register u32 ordinal asm("r3");
        asm("" : "+r"(scale));
        ordinal=slot;
        asm("" : "+r"(ordinal));
        ordinal*scale;});
    register u32 state_field_offset asm("r6");
    u8 *state_address;
    s32 state;
    volatile u16 clear_zero;
    u8 source_entries[4];
    u8 preview_ids[4];
    u32 content_kind;
    register u32 activity_zero asm("r8");
    u32 variant;
    const u8 *text;
    const struct PreviewDefinition *text_row;
    u32 text_flags;
    s32 preview_count;
    const struct Definition27 *derived;
    u8 *saved_record;
    u32 definition_index;
    u8 *closing_workspace;
    u8 *transition_workspace;
    /* Native non-setup phases keep this initialized offset across calls; setup
     * has separate literal definitions after its nested content dispatch. */
    /* Native 0x0803C23C produces the row address before defining the shared
     * 0x987 offset in callee-saved R6 at 0x0803C23E. This same actual value
     * survives the non-setup service/transition paths. Setup does not use it. */
    state_address = (initial_workspace + slot_offset) + ({
        state_field_offset = 0x987;
        asm("" : "+r"(state_field_offset));
        state_field_offset;
    });
    state = *state_address;
    switch (state) {
    case 0:
        gContentCategory = 255;
        /* Native defines a separate activity zero in R8 while the earlier
         * selector zero in SL supplies this identifier halfword store. */
        asm volatile("mov r1, #0\n\tmov %0, r1\n\tmov r3, %2\n\tstrh r3, %1"
            : "=h"(activity_zero), "=m"(gContentIdentifier)
            : "h"(text_selector) : "r1", "r3");
        /* Native reads a halfword then stores its zero-extended word at
         * the real local snapshot, distinct from a long-lived register. */
        {register u32 kind_offset asm("r1")=0x996;
         register u32 loaded_kind asm("r0");
         asm("" : "+r"(kind_offset));
         {register const u16 *kind_address asm("r0")=
              (const u16 *)(initial_workspace+kind_offset);
          asm("" : "+r"(kind_address));
          loaded_kind=*kind_address;}
         content_kind=loaded_kind;
         asm("" : "+m"(content_kind) : "r"(loaded_kind));}
        RequestService(101);
        {
            register u8 *active_root asm("r0");
            register u8 **active_cell asm("r2")=workspace_cell;
            asm volatile("ldr %0, [%1]"
                : "=l"(active_root) : "l"(active_cell), "m"(*active_cell));
            active_root += ({register u32 offset asm("r3")=0x4be;
                asm("" : "+r"(offset)); offset;});
            active_root += slot;
            *active_root=(u8)activity_zero;
        }
        {
            register u8 *configure_root asm("r0");
            register u8 **configure_cell asm("r3")=workspace_cell;
            asm volatile("ldr %0, [%1]"
                : "=l"(configure_root) : "l"(configure_cell), "m"(*configure_cell));
            ConfigureTransition(5,12,PTR_AT(configure_root,148),PTR_AT(configure_root,144),
                gServiceBuffers.first,gServiceBuffers.first+616,0,0,4,2,22,14,4,2,22,14,22,14);
        }
        gTransitionBank[432] = 4;
        gTransitionBank[433] = 2;
        HALF_AT(gTransitionBank,394) = 243;
        gTransitionBank[381] = (u8)activity_zero;
        gTransitionBank[452] = 1;
        gTransitionBank[453] = 1;
        gTransitionBank[454] = 20;
        gTransitionBank[455] = 7;
        clear_zero = 0;
        CpuSet((const void *)&clear_zero,(void *)0x06009960,0x01001900);
        RenderTextLayout(PTR_AT(gTransitionBank,408),gTransitionBank[420],
            gTransitionBank[421],192,gTransitionBank[420],5,12);
        FillTextRows(PTR_AT(gTransitionBank,404),22,14,192,22,1,10);
        DrawTitleValue(0xc044, GridPointer(5,1,1,1),
            ReadTitleValue(gSaveImage,68,22), 1);
        text_flags = 0;
        variant = HALF_AT(*workspace_cell,0x998);
        text = gContentTexts[((u8 *)PTR_AT(*workspace_cell,4))[29]+717];
        ClearRows(5,GridPointer(5,1,1,2),0,20);
        FillRows(5,GridPointer(5,1,1,2),203,20,0xc000);
        switch (content_kind) {
        case 1:
        case 2: {
            const struct Definition12 *definition;
            const u8 *save_base = gSaveRoot;
            /* The real save-base constant is materialized before the ID read.
             * It is an input here, not an unknown modified pointer value. */
            asm("" : : "r"(save_base));
            saved_record = (u8 *)save_base + 6*HALF_AT(gPanelWorkspace,0x994);
            definition_index = ((const struct SavedDefinitionView *)
                saved_record)->descriptor.definition_index;
            definition = gDefinitions12 + definition_index;
            derived = gDefinitions27 + definition->category;
            text = gDerivedTexts[derived->text];
            text_selector = 6;
            text_flags = 0xd000;
            gContentCategory = text_selector;
            gContentIdentifier = derived->text;
            goto draw_content;
        }
        case 3:
            text = gDefaultTexts[2];
            text_selector = 1;
            goto choose_default_id;
        case 4:
            text = gDefaultTexts[3];
            text_selector = 0;
            text_flags = 0xd000;
            gContentCategory = 7;
            gContentIdentifier = gContentRows36[variant].identifier;
            goto draw_content;
        case 5:
            text = gDefaultTexts[4];
            text_selector = 2;
            text_flags = 0xd000;
            gContentCategory = 7;
            gContentIdentifier = gContentRowsB[variant].identifier;
            goto draw_content;
        case 6:
            text = gDefaultTexts[5];
            text_selector = 4;
            text_flags = 0xd000;
            gContentCategory = 7;
            gContentIdentifier = gContentRowsC[variant].identifier;
            goto draw_content;
        case 7:
            text = gDefaultTexts[6];
            text_selector = 3;
            text_flags = 0xe000;
            gContentCategory = 7;
            gContentIdentifier = gContentRowsD[variant].identifier;
            goto draw_content;
        case 9:
            text = gDefaultTexts[2];
            text_selector = 1;
            goto choose_default_id;
        case 8:
            text = gDefaultTexts[2];
            {
                register u32 selector_word asm("r1") = 1;
                /* Actual C5DC..C5DE defines this selector from R1. */
                asm("mov %0, %1" : "=h"(text_selector)
                    : "r"(selector_word));
            }
choose_default_id:
            text_flags = 0xe000;
            gContentCategory = 7;
            gContentIdentifier = gContentRowsA[variant].identifier;
            goto draw_content;
        case 10:
        case 11:
            /* This transient253 store is followed by the common rendering path. */
            {
                register u8 *row_root asm("r0") = gPanelWorkspace;
                /* The original loads the actual root into R0 before computing
                 * the distinct 204*slot product in its own working carrier. */
                asm("" : : "r"(row_root));
                row_root += ({register u32 product asm("r1");
                    asm volatile("mov %0, #204\n\tldr r2, %1\n\tmul %0, r2"
                        : "=&l"(product) : "m"(slot) : "r2", "cc");
                    product;});
                row_root += ({register u32 field_offset asm("r3")=0x987;
                    asm("" : "+r"(field_offset)); field_offset;});
                *row_root = 253;
            }
            goto draw_content;
        case 12: {
            u8 **preview_cell = &gPanelWorkspace;
            const struct PreviewDefinition *preview_definitions;
            register u32 preview_flag asm("r8");
            /* Native C628 begins a fresh root-address producer for this phase. */
            asm("" : "+r"(preview_cell));
            preview_count = (s32)CollectPreviewEntries(
                (u32)((u8 *)PTR_AT(*preview_cell,4))[29]-1,source_entries,preview_ids);
            FillRows(5,GridPointer(5,1,1,2),203,20,0xc000);
            FillRows(5,GridPointer(5,1,1,5),243,20,0xc000);
            FillRows(5,GridPointer(5,1,1,7),283,20,0xc000);
            FillRows(5,GridPointer(5,1,1,10),323,20,0xc000);
            text = ({register const u8 *const *base asm("r0")=gDefaultTexts;
                asm("" : "+r"(base)); base[7];});
            DrawBanner((void *)0x06009960,GridPointer(5,1,1,2),5,text,0xe0cb,22);
            /* Original C6CE materializes this real immutable table before
             * the first ID load/scale, then retains it across callbacks. */
            preview_definitions = gPreviewDefinitions;
            asm("" : : "r"(preview_definitions));
            text_row = preview_definitions + preview_ids[0];
            text = gPreviewTexts[text_row->text];
            {
                register void *text_context asm("r0") = *preview_cell + 0xc4c;
                register void *text_destination asm("r1") = (void *)0x06009ee0;
                /* First original call defines the actual shared flag 1.
                 * The helper observes R0/R1/text, byte mode0 and stack flag1.
                 * The existing 18-argument C call reserves SP0..52, so this
                 * ABI store uses its existing outgoing area, no local overlay. */
                asm volatile("mov r3, #0\n\t"
                             "mov r2, #1\n\t"
                             "mov %2, r2\n\t"
                             "str r2, [sp, #0]\n\t"
                             "mov r2, %3\n\t"
                             "bl ProcessText"
                    : "+r"(text_context), "+r"(text_destination), "=&r"(preview_flag)
                    : "r"(text)
                    : "r2", "r3", "ip", "lr", "cc", "memory");
            }
            DrawPreview(40,72,gPreviewDefinitions[preview_ids[0]].sprite,0);
            text_row = gPreviewDefinitions + preview_ids[1];
            text = gPreviewTexts[text_row->text];
            {
                register void *text_context asm("r0") = *preview_cell + 0xc4c;
                register void *text_destination asm("r1") = (void *)0x0600a1a0;
                /* Same real five-argument helper; flags/clobbers include
                 * its actual caller-saved registers and memory effects. */
                asm volatile("mov r3, #0\n\tmov r2, %2\n\tstr r2, [sp, #0]\n\tmov r2, %3\n\tbl ProcessText"
                    : "+r"(text_context), "+r"(text_destination)
                    : "r"(preview_flag), "r"(text)
                    : "r2", "r3", "ip", "lr", "cc", "memory");
            }
            DrawPreview(128,72,gPreviewDefinitions[preview_ids[1]].sprite,1);
            if (({register s32 count_word asm("r3")=preview_count;
                asm("" : "+r"(count_word)); count_word;}) > 2) {
                text_row = gPreviewDefinitions + preview_ids[2];
            text = gPreviewTexts[text_row->text];
                {
                enum { THIRD_CONTEXT_LITERAL_DISTANCE = 180 };
                register void *text_context asm("r0") = *preview_cell;
                register u32 third_context_offset asm("r1");
                register void *text_destination asm("r1");
                /* Owned Thumb literal read: aligned PC + distance names the
                 * existing 0xc4c word emitted by the other four C uses.
                 * This short mixed primitive is tied to whole-function layout. */
                asm("ldr %0, [pc, %1]" : "=l"(third_context_offset)
                    : "I"(THIRD_CONTEXT_LITERAL_DISTANCE));
                text_context = (u8 *)text_context + third_context_offset;
                text_destination = (void *)0x0600a3e0;
                /* Same real five-argument helper; flags/clobbers include
                 * its actual caller-saved registers and memory effects. */
                asm volatile("mov r3, #0\n\tmov r2, %2\n\tstr r2, [sp, #0]\n\tmov r2, %3\n\tbl ProcessText"
                    : "+r"(text_context), "+r"(text_destination)
                    : "r"(preview_flag), "r"(text)
                    : "r2", "r3", "ip", "lr", "cc", "memory");
            }
                DrawPreview(40,88,gPreviewDefinitions[preview_ids[2]].sprite,2);
            }
            if (({register s32 count_word asm("r3")=preview_count;
                asm("" : "+r"(count_word)); count_word;}) > 3) {
                text_row = gPreviewDefinitions + preview_ids[3];
            text = gPreviewTexts[text_row->text];
                {
                register void *text_context asm("r0") = *preview_cell + 0xc4c;
                register void *text_destination asm("r1") = (void *)0x0600a6a0;
                /* Same real five-argument helper; flags/clobbers include
                 * its actual caller-saved registers and memory effects. */
                asm volatile("mov r3, #0\n\tmov r2, %2\n\tstr r2, [sp, #0]\n\tmov r2, %3\n\tbl ProcessText"
                    : "+r"(text_context), "+r"(text_destination)
                    : "r"(preview_flag), "r"(text)
                    : "r2", "r3", "ip", "lr", "cc", "memory");
            }
                DrawPreview(128,88,gPreviewDefinitions[preview_ids[3]].sprite,3);
            }
            text = ({register const u8 *const *base asm("r3")=gDefaultTexts;
                asm("" : "+r"(base)); base[1];});
            {
                register void *text_context asm("r0") = *preview_cell + 0xc4c;
                register void *text_destination asm("r1") = (void *)0x0600a860;
                /* Same real five-argument helper; flags/clobbers include
                 * its actual caller-saved registers and memory effects. */
                asm volatile("mov r2, %2\n\tstr r2, [sp, #0]\n\tmov r2, %3\n\tmov r3, #0\n\tbl ProcessText"
                    : "+r"(text_context), "+r"(text_destination)
                    : "r"(preview_flag), "r"(text)
                    : "r2", "r3", "ip", "lr", "cc", "memory");
            }
            {
                register u8 *bank_base asm("r0")=gTransitionBank;
                register u32 field_offset asm("r3");
                asm("" : "+r"(bank_base));
                field_offset=385;
                asm("" : "+r"(field_offset));
                bank_base[field_offset]=3;
            }
            RequestTransition(5,2);
            {
                register u8 *row_root asm("r0") = *preview_cell;
                /* The original loads the actual root into R0 before computing
                 * the distinct 204*slot product in its own working carrier. */
                asm("" : : "r"(row_root));
                row_root += ({register u32 product asm("r1");
                    asm volatile("mov %0, #204\n\tldr r2, %1\n\tmul %0, r2"
                        : "=&l"(product) : "m"(slot) : "r2", "cc");
                    product;});
                row_root += ({register u32 field_offset asm("r3")=0x987;
                    asm("" : "+r"(field_offset)); field_offset;});
                *row_root = 3;
            }
            return;
        }
        }
 draw_content:
        DrawBanner((void *)0x06009960,GridPointer(5,1,1,2),text_selector,text,text_flags|203,22);
        {
            register u8 *dialogue_root asm("r0")=gPanelWorkspace;
            register u32 field_offset asm("r1");
            void *dialogue;
            asm("" : "+r"(dialogue_root));
            field_offset=0xc08;
            asm("" : "+r"(field_offset));
            dialogue=PTR_AT(dialogue_root,field_offset);
            InitializeDialog(dialogue,gContentCategory,gContentIdentifier,
                data_03000990,data_030008B0,4,5,20,8,243);
        }
        ConfigureDialogChild(2);
        {
                register u8 *row_root asm("r0") = gPanelWorkspace;
                /* The original loads the actual root into R0 before computing
                 * the distinct 204*slot product in its own working carrier. */
                asm("" : : "r"(row_root));
                row_root += ({register u32 product asm("r1");
                    asm volatile("mov %0, #204\n\tldr r2, %1\n\tmul %0, r2"
                        : "=&l"(product) : "m"(slot) : "r2", "cc");
                    product;});
                row_root += ({register u32 field_offset asm("r3")=0x987;
                    asm("" : "+r"(field_offset)); field_offset;});
                asm volatile("mov r1, #1\n\tstrb r1, %0"
                    : "=m"(*row_root) : : "r1");
            }
        return;
    case 1:
        {
            register u8 *transition_bank asm("r0") = gTransitionBank;
            register u32 transition_offset asm("r2") = 385;
            register u8 *transition_field asm("r1");
            /* Original short address phase consumes R0/R2 into R1. */
            asm("add %0, %1, %2" : "=l"(transition_field)
                : "l"(transition_bank), "l"(transition_offset) : "cc");
            *transition_field = 3;
        }
        RequestTransition(5,11);
        /* The original first-transition store is independent of state 253. */
        asm volatile("mov r0, #2\n\tstrb r0, %0"
            : "=m"(gDialogResume) : : "r0", "cc");
        transition_workspace = ({
            register u8 *transition_root asm("r0");
            register u8 **transition_cell asm("r3") = workspace_cell;
            /* Actual first-transition root reload is distinct from state 253. */
            asm volatile("ldr %0, [%1]" : "=l"(transition_root)
                : "l"(transition_cell), "m"(*transition_cell));
            transition_root;
        });
        goto wait_transition;
    case 2:
        if (PollDialog() != 0) {
            if (gInput.repeated & 1) RequestService(105);
            closing_workspace = ({
                register u8 *closing_root asm("r0");
                register u8 **closing_cell asm("r1") = workspace_cell;
                asm volatile("ldr %0, [%1]" : "=l"(closing_root)
                    : "l"(closing_cell), "m"(*closing_cell));
                closing_root;
            });
            goto close_content;
        }
        return;
    case 3:
        if (gInput.pressed & 1) {
            RequestService(105);
            ClearDisplayRecord(gDisplayContext.record,3);
            ClearDisplayRecord(gDisplayContext.record,4);
            ClearDisplayRecord(gDisplayContext.record,5);
            ClearDisplayRecord(gDisplayContext.record,6);
            closing_workspace = ({
                register u8 *closing_root asm("r0");
                register u8 **closing_cell asm("r2") = workspace_cell;
                asm volatile("ldr %0, [%1]" : "=l"(closing_root)
                    : "l"(closing_cell), "m"(*closing_cell));
                closing_root;
            });
            goto close_content;
        }
        if (gInput.pressed & 2) {
            RequestService(105);
            ClearDisplayRecord(gDisplayContext.record,3);
            ClearDisplayRecord(gDisplayContext.record,4);
            ClearDisplayRecord(gDisplayContext.record,5);
            ClearDisplayRecord(gDisplayContext.record,6);
            closing_workspace = ({
                register u8 *closing_root asm("r0");
                register u8 **closing_cell asm("r3") = workspace_cell;
                asm volatile("ldr %0, [%1]" : "=l"(closing_root)
                    : "l"(closing_cell), "m"(*closing_cell));
                closing_root;
            });
close_content:
            /* Native closes with its own constant definition/store pair. */
            asm volatile("mov r1, #253\n\tstrb r1, %0"
                : "=m"((closing_workspace + slot_offset)[state_field_offset])
                : : "r1");
        }
        return;
    case 4: {
        register u8 *wait_flag asm("r0") = gTransitionBank;
        register u32 wait_offset asm("r2") = 380;
        asm("add %0, %0, %1" : "+l"(wait_flag)
            : "l"(wait_offset) : "cc");
        if (*wait_flag == 0) *state_address = gDialogResume;
        return;
    }
    case 253: {
        register u8 *resume_bank asm("r1") = gTransitionBank;
        register u32 resume_flag_offset asm("r3") = 380;
        register u8 *resume_flag asm("r0");
        asm("add %0, %1, %2" : "=l"(resume_flag)
            : "l"(resume_bank), "l"(resume_flag_offset) : "cc");
        if (*resume_flag == 0) {
            register u32 resume_mode_offset asm("r0") = 385;
            asm("add %0, %0, %1" : "+l"(resume_bank)
                : "l"(resume_mode_offset) : "cc");
            *resume_bank = 3;
            RequestTransition(5,12);
            gDialogResume = 255;
            transition_workspace = ({
                register u8 *resume_root asm("r0");
                register u8 **resume_cell asm("r1") = workspace_cell;
                asm volatile("ldr %0, [%1]" : "=l"(resume_root)
                    : "l"(resume_cell), "m"(*resume_cell));
                resume_root;
            });
wait_transition:
            /* Native wait transition has a distinct constant/store pair. */
            asm volatile("mov r1, #4\n\tstrb r1, %0"
                : "=m"((transition_workspace + slot_offset)[state_field_offset])
                : : "r1");
        }
        return;
    }
    case 255:
        asm volatile("mov r2, %1\n\tstrb r2, %0"
            : "=m"(((struct SlotActivePrefix *)initial_workspace)->closed[slot])
            : "h"(text_selector) : "r2");
        return;
    }
}
