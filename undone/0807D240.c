/* Original ASM reconstruction; retained worker2/worker5 source and history,
 * continued by worker7 under OWNER99-7D240. No new credit until whole exact. */
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;
typedef struct { u8 before_category[53]; u8 category; u8 suffix[210]; } UnitSnapshot;
typedef struct {
    u8 prefix[0x45c];
    u8 selection_data[0];
    u8 gap45c[0x561 - 0x45c];
    u8 saved_display;
    u8 gap562[0x95d - 0x562];
    u8 reset_flag;
    u8 gap95e[0xbf9 - 0x95e];
    u8 view_mode;
    u8 gapbfa[0xc1f - 0xbfa];
    u8 display_value;
    u8 gapc20[0x1131 - 0xc20];
    u8 category;
    u8 candidate_count;
    u8 selected;
    u8 candidates[0];
    u8 gap1134[0x1be4 - 0x1134];
    UnitSnapshot snapshot;
    u8 gap1cec[0x1d04 - 0x1cec];
    u8 selection_state;
    u8 gap1d05[7];
    u8 *unit;
    u8 gap1d10[0x2cbe - 0x1d10];
    u8 restored_selected;
    u8 gap2cbf[0x2d86 - 0x2cbf];
    u8 input_mode;
    u8 gap2d87[0x2d92 - 0x2d87];
    u16 action;
    u8 gap2d94[0x2e1c - 0x2d94];
    void *display;
} ChoiceContext;
typedef union __attribute__((packed)) { u8 raw; s8 signed_value; } TransitionByte;
typedef struct { u8 status; u8 prefix[51]; TransitionByte transition; u8 suffix[23]; } ChoiceUiSlot;
#define OFFSET(T,F) ((u32)&(((T*)0)->F))
typedef char UnitSnapshotSize[(sizeof(UnitSnapshot)==264)?1:-1];
typedef char TransitionByteSize[(sizeof(TransitionByte)==1)?1:-1];
typedef char UiSize[(sizeof(ChoiceUiSlot)==76)?1:-1];
typedef char UiTransitionOffset[(OFFSET(ChoiceUiSlot,transition)==52)?1:-1];
typedef char CategoryOffset[(OFFSET(ChoiceContext,category)==0x1131)?1:-1];
typedef char CandidateCountOffset[(OFFSET(ChoiceContext,candidate_count)==0x1132)?1:-1];
typedef char SelectedOffset[(OFFSET(ChoiceContext,selected)==0x1133)?1:-1];
typedef char CandidatesOffset[(OFFSET(ChoiceContext,candidates)==0x1134)?1:-1];
typedef char SnapshotOffset[(OFFSET(ChoiceContext,snapshot)==0x1be4)?1:-1];
typedef char SelectionStateOffset[(OFFSET(ChoiceContext,selection_state)==0x1d04)?1:-1];
typedef char UnitOffset[(OFFSET(ChoiceContext,unit)==0x1d0c)?1:-1];
typedef char RestoreOffset[(OFFSET(ChoiceContext,restored_selected)==0x2cbe)?1:-1];
typedef char ModeOffset[(OFFSET(ChoiceContext,input_mode)==0x2d86)?1:-1];
typedef char ActionOffset[(OFFSET(ChoiceContext,action)==0x2d92)?1:-1];
typedef char DisplayOffset[(OFFSET(ChoiceContext,display)==0x2e1c)?1:-1];
/* The RAM root cell is the original 32-bit GBA address word. Its word
 * representation is observed again after an integer OUT write in each loop. */
extern u32 data_03002818;
#define gChoiceContext ((ChoiceContext *)data_03002818)
extern ChoiceUiSlot gChoiceUiSlots[];
extern u8 gChoiceResume;
extern u8 gChoiceActiveUi;
extern void *CopyChoiceUnit(void *destination,const void *source,u32 bytes);
extern u32 ReadChoiceDisplayValue(void *selection);
extern void ResetChoiceDisplay(void);
extern void ConfigureChoiceDisplay(u32 value);
extern void SetChoiceCategoryDisplay(u32 category,u32 mode,void *display);
extern void DispatchChoiceCandidate(u32 candidate,u32 category);
extern void InitializeChoiceDisplay(void *display,s32 *output);
extern void ConfigureChoiceWindow(u32 slot,void *display,u32 first,u32 second,u32 third,u32 fourth);
extern u16 *ReadChoiceUiValue(u32 slot,u32 plane,s32 x,s32 row);
extern void WriteChoiceUiValue(s32 slot,u16 *destination,u16 tile,u16 count);
extern void UpdateChoiceDisplay(void);
extern u32 PollChoiceInput(u32 slot);
extern u32 StartChoiceUi(u32 slot,u32 mode);
extern u32 EnumerateChoiceCandidates(u8 *unit,u8 *output);
extern void PlayChoiceSound(u32 sound);


static inline void PublishTerminalState(u8 *destination, u32 value)
{
    register u8 *actual_state asm("r9") = destination;
    register u8 *terminal_destination asm("r7");
    register u32 terminal_value asm("r0") = value;
    /* One real terminal publication: own the native MOV and byte store.
     * The memory effect belongs to this actual store; no RAM is volatile and
     * no clobber fabricates register pressure. Volatile retains the store when
     * the address result is dead. Flags are unchanged by these instructions. */
    asm volatile("mov %0, %1\n\tstrb %2, [%0]"
        : "=&l"(terminal_destination)
        : "h"(actual_state), "r"(terminal_value) : "memory");
}

static inline void PublishEarlyState(u8 *destination, u32 value)
{
    register u8 *actual_state asm("r9") = destination;
    register u8 *early_destination asm("r1");
    register u32 state_value asm("r0") = value;
    asm("" : : "r"(state_value));
    /* Distinct native early tail D6E2, separate from the D8D8 R7 tail. */
    asm("mov %0, %1" : "=l"(early_destination)
        : "h"(actual_state), "r"(state_value));
    asm("strb %1, %0" : "=m"(*early_destination) : "r"(state_value));
}

/* Alternate ability-choice continuation. The first callback argument is unused;
 * the byte addressed by the second argument owns this complete state machine. */
void CoreScene34_0007D240(u32 unused, u8 *input_state)
{
    u8 candidate_codes[256];
    s32 first_match;
    s32 second_match;
    s32 display_output;
    register u8 *state __asm__("r9") = input_state;

    /* Original entry copies incoming R1 to preserved R9 for every later state
     * mutation. Read-only capture keeps the incoming R1 available for LDRB. */
    __asm__("" : : "r"(state));
    switch (*input_state) {
    case 3: {
        register u32 clear_value __asm__("r5");
        s32 row;
        s32 remaining;
        u16 *value;
        ChoiceContext *context;
        UnitSnapshot *snapshot_destination;
        u8 *snapshot_source;
        register u32 *root_cell __asm__("r4") = &data_03002818;
        /* The actual root-cell address remains in saved R4 through this
         * case's helpers and subsequent word reloads, disjoint from the loops. */
        __asm__("" : "+r"(root_cell));
        {
            register ChoiceContext *copy_root __asm__("r1") = (ChoiceContext *)*root_cell;
            /* Native D2B2..D2BC keeps this single observed root in the
             * source argument register until the source pointer replaces it.
             * It also supplies the real destination member calculation. */
            __asm__("" : "+r"(copy_root));
            snapshot_destination = &copy_root->snapshot;
            snapshot_source = copy_root->unit;
            CopyChoiceUnit(snapshot_destination,snapshot_source,264);
        }
        {
            u8 *reset_address = &((ChoiceContext *)*root_cell)->reset_flag;
            /* Native D2CC defines this real clear word in saved R5 only
             * after forming the reset destination; it remains live through
             * D324/D326, the two original outgoing clear words. */
            __asm__("" : : "l"(reset_address));
            clear_value = 0;
            __asm__("" : : "r"(clear_value));
            *reset_address = clear_value;
        }
        ((ChoiceContext *)*root_cell)->display_value = ReadChoiceDisplayValue(((ChoiceContext *)*root_cell)->selection_data);
        ResetChoiceDisplay();
        ConfigureChoiceDisplay(30);
        context = (ChoiceContext *)*root_cell;
        SetChoiceCategoryDisplay(context->category,context->view_mode,context->display);
        {
            register ChoiceContext *dispatch_context __asm__("r1") = (ChoiceContext *)*root_cell;
            /* Native D306 observes this root in R1 until the category byte
             * replaces it as the actual second Dispatch argument. */
            __asm__("" : "+r"(dispatch_context));
            DispatchChoiceCandidate(dispatch_context->candidates[dispatch_context->selected],dispatch_context->category);
        }
        ConfigureChoiceWindow(1,((ChoiceContext *)*root_cell)->display,7,0,clear_value,clear_value);
        row = 2;
        for (remaining = 4; remaining >= 0; remaining--) {
            value = ReadChoiceUiValue(7,1,0,row);
            WriteChoiceUiValue(7,value,0,20);
            row += 2;
        }
        UpdateChoiceDisplay();
        {
            register u8 *resume_destination __asm__("r0") = &gChoiceResume;
            register u32 resume_word __asm__("r1");
            /* Native defines this real address before the SI seven word.
             * Both initialized values die at their actual byte-store use. */
            __asm__("" : : "r"(resume_destination));
            resume_word = 7;
            __asm__("" : : "r"(resume_word), "r"(resume_destination));
            *resume_destination = resume_word;
        }
        PublishTerminalState(state, 10);
        break;
    }
    case 0:
    case 1: {
        register s32 candidate_index __asm__("r3");
        register s32 *match_output __asm__("r6");
        register s32 *display_match_output __asm__("r12");
        register u32 *loop_root __asm__("r1");
        register s32 written __asm__("r4");
        s32 row;
        s32 remaining;
        register s32 count __asm__("r5");
        register u8 candidate __asm__("r2");
        u16 *value;
        ChoiceContext *context;
        UnitSnapshot *snapshot_destination;
        u8 *snapshot_source;
        gChoiceContext->selected = 1;
        gChoiceContext->reset_flag = 0;
        {
            register ChoiceContext *copy_root __asm__("r1") = gChoiceContext;
            /* Native D3AA/D4FE single observed root remains R1 through
             * both true copy address calculations, then source replaces it. */
            __asm__("" : "+r"(copy_root));
            snapshot_destination = &copy_root->snapshot;
            {
            /* OriginalD3B0/D514 defines this member offset only for the
             * pre-copy source load; later enumeration reloads it afresh. */
            register u32 unit_member_offset __asm__("r2") = OFFSET(ChoiceContext,unit);
            __asm__("" : "+r"(unit_member_offset));
            snapshot_source = *(u8 **)((u8 *)copy_root + unit_member_offset);
            }
            CopyChoiceUnit(snapshot_destination,snapshot_source,264);
        }
        context = gChoiceContext;
        {
            register u32 saved_display_offset __asm__("r3") = OFFSET(ChoiceContext,saved_display);
            register u32 display_value_offset __asm__("r2");
            u8 saved_display_value;
            /* Native D3C0 forms the saved-byte source in R3 first; the
             * R2 destination offset is defined after the actual byte load. */
            __asm__("" : "+r"(saved_display_offset));
            {
                register u8 *saved_display_address __asm__("r1") = (u8 *)context + saved_display_offset;
                __asm__("" : : "r"(saved_display_address));
                saved_display_value = *saved_display_address;
            }
            display_value_offset = OFFSET(ChoiceContext,display_value);
            __asm__("" : "+r"(display_value_offset) : "r"(saved_display_value));
            *((u8 *)context + display_value_offset) = saved_display_value;
        }
        ResetChoiceDisplay();
        ConfigureChoiceDisplay(30);
        {
            ChoiceContext *mode_root = gChoiceContext;
            register u32 mode_offset asm("r3") = OFFSET(ChoiceContext,view_mode);
            /* Original D3D6 observes the root before the short D3D8 offset. */
            asm("" : "+r"(mode_offset) : "l"(mode_root));
            *((u8 *)mode_root + mode_offset) = 1;
        }
        match_output = &first_match;
        /* The actual R6 OUT pointer survives Enumerate and remains the loop
         * conditional-store base; the later IP copy serves Initialize only. */
        __asm__("" : "+r"(match_output));
        written = 0;
        /* The actual zero working ordinal is already in saved R4 before
         * Enumerate; preserve its known zero for the first loop test. */
        __asm__("" : : "r"(written));
        {
            register s32 *initial_store_address __asm__("r0") = match_output;
            /* Native D3E2/D530 copies the genuine OUT address into R0
             * for this initial word write; R6 remains the loop OUT base. */
            __asm__("" : : "r"(initial_store_address), "r"(written));
            *initial_store_address = written;
        }
        count = (u8)EnumerateChoiceCandidates(gChoiceContext->unit,candidate_codes);
        /* Native low-byte return is zero-extended into R5 and used only
         * through this loop bound; the root-cell copy follows its definition. */
        __asm__("" : : "r"(count));
        candidate_index = 0;
        /* NativeD3F8/D548 defines the ordinary signed array ordinal in R3
         * after Enumerate; no callback crosses its real loop interval. */
        __asm__("" : : "r"(candidate_index));
        display_match_output = match_output;
        /* This actual late address copy lives in IP only across memory/loop
         * work; Initialize consumes it as R1 before the first following BL. */
        __asm__("" : : "r"(display_match_output));
        /* The original first predicate consumes the already-zero written
         * ordinal. The root-cell copy belongs only to the entered loop edge. */
        if (written < count) {
            loop_root = &data_03002818;
            __asm__("" : "+r"(loop_root));
            do {
            candidate = candidate_codes[candidate_index];
            {
                u32 observed_root = *loop_root;
                u32 category_offset = OFFSET(ChoiceContext, snapshot)
                                    + OFFSET(UnitSnapshot, category);
                /* Native word observation precedes the short literal; both
                 * actual ADD operands are low until their immediate consumer. */
                __asm__("" : "+l"(category_offset) : "r"(candidate), "l"(observed_root));
                {
                    u8 *category_address = (u8 *)observed_root;
                    /* The real original low-register effective-address ADD
                     * consumes this short offset without a saved high copy. */
                    __asm__("add %0, %0, %1" : "+l"(category_address) : "l"(category_offset));
                    if (candidate == *category_address)
                        *match_output = written;
                }
            }
            {
                u32 observed_root = *loop_root;
                u32 candidates_offset = OFFSET(ChoiceContext, candidates);
                __asm__("" : "+l"(candidates_offset) : "r"(candidate), "l"(observed_root));
                {
                    u8 *candidates_address = (u8 *)observed_root;
                    __asm__("add %0, %0, %1" : "+l"(candidates_address) : "l"(candidates_offset));
                    candidates_address[written] = candidate;
                }
            }
            written++;
            candidate_index++;
            } while (candidate_index < count);
        }
        gChoiceContext->candidate_count = written;
        {
            register u32 selected_work __asm__("r4");
            ChoiceContext *publish_root = gChoiceContext;
            s32 selected_match = first_match;
            selected_work = OFFSET(ChoiceContext,selected);
            /* Native D43E defines the real selected member offset after
             * written's last store; the same R4 word becomes an address,
             * then its loaded byte, only after Initialize has returned. */
            __asm__("" : "+r"(selected_work) : "r"(publish_root), "r"(selected_match));
            *((u8 *)publish_root + selected_work) = selected_match;
            InitializeChoiceDisplay(gChoiceContext->display,display_match_output);
            {
                register ChoiceContext *dispatch_context __asm__("r1") = gChoiceContext;
                register u8 *candidates_base __asm__("r0");
                __asm__("" : "+r"(dispatch_context));
                /* Native D454 is a destructive ADD with the root first;
                 * D456/D458 form the real candidate base before D45A reads. */
                __asm__("add %0, %1, %0" : "+l"(selected_work) : "l"(dispatch_context));
                candidates_base = dispatch_context->candidates;
                __asm__("" : "+r"(candidates_base));
                selected_work = *(u8 *)selected_work;
                __asm__("" : : "r"(selected_work));
                DispatchChoiceCandidate(candidates_base[selected_work],dispatch_context->category);
            }
        }
        ConfigureChoiceWindow(1,gChoiceContext->display,7,0,0,0);
        row = 2;
        for (remaining = 4; remaining >= 0; remaining--) {
            value = ReadChoiceUiValue(7,1,0,row);
            WriteChoiceUiValue(7,value,0,20);
            row += 2;
        }
        UpdateChoiceDisplay();
        {
            register u8 *resume_destination __asm__("r0") = &gChoiceResume;
            register u32 resume_word __asm__("r1");
            /* Native defines this real address before the SI seven word.
             * Both initialized values die at their actual byte-store use. */
            __asm__("" : : "r"(resume_destination));
            resume_word = 7;
            __asm__("" : : "r"(resume_word), "r"(resume_destination));
            *resume_destination = resume_word;
        }
        PublishEarlyState(state, 10);
        break;
    }
    case 2: {
        register s32 candidate_index __asm__("r3");
        register s32 *match_output __asm__("r6");
        register s32 *display_match_output __asm__("r12");
        register u32 *loop_root __asm__("r1");
        register s32 written __asm__("r4");
        s32 row;
        s32 remaining;
        register s32 count __asm__("r5");
        register u8 candidate __asm__("r2");
        u16 *value;
        ChoiceContext *context;
        UnitSnapshot *snapshot_destination;
        u8 *snapshot_source;
        {
            register ChoiceContext *selection_root asm("r0") = gChoiceContext;
            u8 selected_category;
            /* D4EE..D4F8 retains the real root through both member accesses. */
            asm("" : "+r"(selection_root));
            selected_category = selection_root->category;
            selection_root->selected = selected_category;
        }
        {
            register ChoiceContext *copy_root __asm__("r1") = gChoiceContext;
            /* Native D3AA/D4FE single observed root remains R1 through
             * both true copy address calculations, then source replaces it. */
            __asm__("" : "+r"(copy_root));
            snapshot_destination = &copy_root->snapshot;
            {
            /* OriginalD504 defines this member offset only for the
             * pre-copy source load; later enumeration reloads it afresh. */
            register u32 unit_member_offset __asm__("r3") = OFFSET(ChoiceContext,unit);
            __asm__("" : "+r"(unit_member_offset));
            snapshot_source = *(u8 **)((u8 *)copy_root + unit_member_offset);
            }
            CopyChoiceUnit(snapshot_destination,snapshot_source,264);
        }
        {
            ChoiceContext *reset_root = gChoiceContext;
            register u32 reset_offset asm("r1") = OFFSET(ChoiceContext,reset_flag);
            /* Native D512 observes the post-copy root before D514 offset. */
            asm("" : "+r"(reset_offset) : "l"(reset_root));
            *((u8 *)reset_root + reset_offset) = 0;
        }
        ResetChoiceDisplay();
        ConfigureChoiceDisplay(30);
        {
            ChoiceContext *mode_root = gChoiceContext;
            register u32 mode_offset asm("r2") = OFFSET(ChoiceContext,view_mode);
            /* Native D524..D52C defines this case's offset before the value. */
            asm("" : "+r"(mode_offset) : "l"(mode_root));
            *((u8 *)mode_root + mode_offset) = 1;
        }
        match_output = &second_match;
        /* The actual R6 OUT pointer survives Enumerate and remains the loop
         * conditional-store base; the later IP copy serves Initialize only. */
        __asm__("" : "+r"(match_output));
        written = 0;
        /* The actual zero working ordinal is already in saved R4 before
         * Enumerate; preserve its known zero for the first loop test. */
        __asm__("" : : "r"(written));
        {
            register s32 *initial_store_address __asm__("r0") = match_output;
            /* Native D3E2/D530 copies the genuine OUT address into R0
             * for this initial word write; R6 remains the loop OUT base. */
            __asm__("" : : "r"(initial_store_address), "r"(written));
            *initial_store_address = written;
        }
        count = (u8)EnumerateChoiceCandidates(gChoiceContext->unit,candidate_codes);
        /* Native low-byte return is zero-extended into R5 and used only
         * through this loop bound; the root-cell copy follows its definition. */
        __asm__("" : : "r"(count));
        candidate_index = 0;
        /* NativeD3F8/D548 defines the ordinary signed array ordinal in R3
         * after Enumerate; no callback crosses its real loop interval. */
        __asm__("" : : "r"(candidate_index));
        display_match_output = match_output;
        /* This actual late address copy lives in IP only across memory/loop
         * work; Initialize consumes it as R1 before the first following BL. */
        __asm__("" : : "r"(display_match_output));
        /* The original first predicate consumes the already-zero written
         * ordinal. The root-cell copy belongs only to the entered loop edge. */
        if (written < count) {
            loop_root = &data_03002818;
            __asm__("" : "+r"(loop_root));
            do {
            candidate = candidate_codes[candidate_index];
            {
                u32 observed_root = *loop_root;
                u32 category_offset = OFFSET(ChoiceContext, snapshot)
                                    + OFFSET(UnitSnapshot, category);
                /* Native word observation precedes the short literal; both
                 * actual ADD operands are low until their immediate consumer. */
                __asm__("" : "+l"(category_offset) : "r"(candidate), "l"(observed_root));
                {
                    u8 *category_address = (u8 *)observed_root;
                    /* The real original low-register effective-address ADD
                     * consumes this short offset without a saved high copy. */
                    __asm__("add %0, %0, %1" : "+l"(category_address) : "l"(category_offset));
                    if (candidate == *category_address)
                        *match_output = written;
                }
            }
            {
                u32 observed_root = *loop_root;
                u32 candidates_offset = OFFSET(ChoiceContext, candidates);
                __asm__("" : "+l"(candidates_offset) : "r"(candidate), "l"(observed_root));
                {
                    u8 *candidates_address = (u8 *)observed_root;
                    __asm__("add %0, %0, %1" : "+l"(candidates_address) : "l"(candidates_offset));
                    candidates_address[written] = candidate;
                }
            }
            written++;
            candidate_index++;
            } while (candidate_index < count);
        }
        gChoiceContext->candidate_count = written;
        context = gChoiceContext;
        context->selected = context->restored_selected;
        InitializeChoiceDisplay(gChoiceContext->display,display_match_output);
        {
            register ChoiceContext *dispatch_context __asm__("r1") = gChoiceContext;
            /* Original dispatch consumes one observed root in R1; its
             * category byte becomes the actual R1 argument after indexing. */
            __asm__("" : "+r"(dispatch_context));
            {
                register u8 *selected_address asm("r4") = &dispatch_context->selected;
                /* Native D5A4 retains the real selection address until D5AA. */
                asm("" : "+r"(selected_address));
                DispatchChoiceCandidate(dispatch_context->candidates[*selected_address],dispatch_context->category);
            }
        }
        ConfigureChoiceWindow(1,gChoiceContext->display,7,0,0,0);
        row = 2;
        for (remaining = 4; remaining >= 0; remaining--) {
            value = ReadChoiceUiValue(7,1,0,row);
            WriteChoiceUiValue(7,value,0,20);
            row += 2;
        }
        UpdateChoiceDisplay();
        {
            register u8 *resume_destination __asm__("r0") = &gChoiceResume;
            register u32 resume_word __asm__("r1");
            /* Native defines this real address before the SI seven word.
             * Both initialized values die at their actual byte-store use. */
            __asm__("" : : "r"(resume_destination));
            resume_word = 7;
            __asm__("" : : "r"(resume_word), "r"(resume_destination));
            *resume_destination = resume_word;
        }
        PublishTerminalState(state, 10);
        break;
    }
    case 4: {
        s32 row;
        s32 remaining;
        u16 *value;
        ChoiceContext *context;
        InitializeChoiceDisplay(gChoiceContext->display,&display_output);
        {
            register ChoiceContext *dispatch_context __asm__("r1") = gChoiceContext;
            /* Original dispatch consumes one observed root in R1; its
             * category byte becomes the actual R1 argument after indexing. */
            __asm__("" : "+r"(dispatch_context));
            {
                register u32 selected_offset __asm__("r0") = OFFSET(ChoiceContext,selected);
                register u32 category_offset __asm__("r7");
                u32 candidate_value;
                __asm__("" : "+r"(selected_offset));
                {
                    register u8 *selected_address __asm__("r2") = (u8 *)dispatch_context + selected_offset;
                    register u32 candidates_offset __asm__("r3");
                    register u8 *candidate_base __asm__("r0");
                    __asm__("" : : "r"(selected_address));
                    candidates_offset = OFFSET(ChoiceContext,candidates);
                    __asm__("" : "+r"(candidates_offset) : "r"(selected_address));
                    candidate_base = (u8 *)dispatch_context + candidates_offset;
                    __asm__("" : : "r"(candidate_base), "r"(selected_address));
                    candidate_value = candidate_base[*selected_address];
                }
                category_offset = OFFSET(ChoiceContext,category);
                /* Original D658 loads a distinct category literal only after
                 * the actual candidate-byte read; no selected-minus-two. */
                __asm__("" : "+r"(category_offset) : "r"(candidate_value));
                DispatchChoiceCandidate(candidate_value,*((u8 *)dispatch_context + category_offset));
            }
        }
        ConfigureChoiceWindow(1,gChoiceContext->display,7,0,0,0);
        row = 2;
        for (remaining = 4; remaining >= 0; remaining--) {
            value = ReadChoiceUiValue(7,1,0,row);
            WriteChoiceUiValue(7,value,0,20);
            row += 2;
        }
        {
            register u8 *resume_destination __asm__("r0") = &gChoiceResume;
            register u32 resume_word __asm__("r1");
            /* Native defines this real address before the SI seven word.
             * Both initialized values die at their actual byte-store use. */
            __asm__("" : : "r"(resume_destination));
            resume_word = 7;
            __asm__("" : : "r"(resume_word), "r"(resume_destination));
            *resume_destination = resume_word;
        }
        PublishEarlyState(state, 10);
        break;
    }
    case 7: {
        ChoiceContext *context;
        register u32 *continuation_root_cell asm("r6");
        u16 action;
        register u32 count __asm__("r5");
        if (PollChoiceInput(1) == 255) {
            {
                register u8 *mode_address asm("r0");
                register u32 clear_word asm("r3");
                {
                    ChoiceContext *mode_root = gChoiceContext;
                    register u32 mode_offset asm("r3") = OFFSET(ChoiceContext,input_mode);
                    asm("" : "+r"(mode_offset) : "l"(mode_root));
                    mode_address = (u8 *)mode_root + mode_offset;
                }
                /* D6D2 overwrites the dead offset with the real zero word,
                 * before the mode-byte write that it survives. */
                clear_word = 0;
                asm("" : : "r"(clear_word), "l"(mode_address));
                *mode_address = 8;
                {
                    ChoiceContext *clear_root = gChoiceContext;
                    register u32 clear_offset asm("r7") = OFFSET(ChoiceContext,selection_state);
                    asm("" : "+r"(clear_offset) : "l"(clear_root), "r"(clear_word));
                    *((u8 *)clear_root + clear_offset) = clear_word;
                }
            }
            PublishEarlyState(state, 18);
            break;
        }
        {
            register u32 *action_root_cell asm("r1") = &data_03002818;
            /* D6F4's actual cell address dies at the D6F6 word observation. */
            asm("" : : "r"(action_root_cell));
            {
                register ChoiceContext *loaded_root asm("r3") = (ChoiceContext *)*action_root_cell;
                /* Native D6F6 separates the cell address R1 from its word R3. */
                asm("" : "+r"(loaded_root));
                context = loaded_root;
            }
            {
                register u32 action_offset asm("r2") = OFFSET(ChoiceContext,action);
                /* D6F8's offset dies as R2 receives the halfword at D6FC. */
                register u16 *action_address asm("r0");
                asm("" : "+r"(action_offset) : "l"(context));
                action_address = (u16 *)((u8 *)context + action_offset);
                /* D6FA computes R0 only until the actual halfword read. */
                asm("" : : "r"(action_address));
                action = *action_address;
            }
            /* D6FE retains the actual cell address only after action capture.
             * Later helpers may replace its word, so every use reloads it. */
            continuation_root_cell = action_root_cell;
            asm("" : "+r"(continuation_root_cell) : "r"(action));
        }
        if (action == 1) {
            PlayChoiceSound(100);
            StartChoiceUi(7,5);
            {
                ChoiceContext *clear_root = (ChoiceContext *)*continuation_root_cell;
                register u32 clear_offset asm("r3") = OFFSET(ChoiceContext,selection_state);
                /* D712 observes a fresh helper-visible root before D714. */
                asm("" : "+r"(clear_offset) : "l"(clear_root));
                *((u8 *)clear_root + clear_offset) = 0;
            }
            PublishTerminalState(state, 18);
            break;
        }
        if (action == 2) {
            PlayChoiceSound(104);
            StartChoiceUi(7,5);
            {
                ChoiceContext *clear_root = (ChoiceContext *)*continuation_root_cell;
                register u32 clear_offset asm("r1") = OFFSET(ChoiceContext,selection_state);
                /* D73E reloads the real root; D740's offset dies before zero. */
                asm("" : "+r"(clear_offset) : "l"(clear_root));
                *((u8 *)clear_root + clear_offset) = 0;
            }
            {
                register u8 *action_state asm("r2");
                register u32 next_state asm("r0") = 18;
                /* Native D748 defines the byte value before its D74A address. */
                asm("" : : "r"(next_state));
                asm("mov %0, %1" : "=l"(action_state)
                    : "h"(state), "r"(next_state));
                *action_state = next_state;
            }
            break;
        }
        if (context->category == 1) {
            register u8 *count_address __asm__("r4") = &context->candidate_count;
            count = *count_address;
            /* NativeD760-D772 retains the actual byte address in R4. Capture
             * that address after the first read, keeping its byte value known. */
            __asm__("" : "+r"(count_address) : "r"(count));
            if (count > 1) {
                if (action == 16) {
                    /* Original D776 falls through to zero; the less-than
                     * edge reaches the increment, then one shared store. */
                    if (context->selected >= *count_address - 1)
                        context->selected = 0;
                    else
                        context->selected++;
                    ((ChoiceContext *)*continuation_root_cell)->selection_state = 0;
                    gChoiceResume = 4;
                    PublishTerminalState(state, 11);
                } else if (action == 32) {
                    {
                        register u8 *previous_address asm("r1");
                        register u32 previous_selection asm("r0");
                        {
                            register u32 selected_offset asm("r0") = OFFSET(ChoiceContext,selected);
                            asm("" : "+r"(selected_offset));
                            previous_address = (u8 *)context + selected_offset;
                        }
                        /* Native D7B6 retains this one byte address through D7CA. */
                        asm("" : "+r"(previous_address));
                        previous_selection = *previous_address;
                        if (previous_selection == 0)
                            previous_selection = count - 1;
                        else
                            previous_selection--;
                        /* Both native predecessors produce this full word
                         * before the one actual D7CA byte publication. */
                        asm("" : : "r"(previous_selection));
                        *previous_address = previous_selection;
                    }
                    {
                        ChoiceContext *clear_root = (ChoiceContext *)*continuation_root_cell;
                        register u32 clear_offset asm("r1") = OFFSET(ChoiceContext,selection_state);
                        /* D7CC refreshes the root after the selected-byte write. */
                        asm("" : "+r"(clear_offset) : "l"(clear_root));
                        *((u8 *)clear_root + clear_offset) = 0;
                    }
                    gChoiceResume = 4;
                    {
                        register u8 *backward_state asm("r2");
                        register u32 next_state asm("r0") = 11;
                        /* D7DC defines the real value before D7DE address. */
                        asm("mov %0, %1" : "=l"(backward_state)
                            : "h"(state), "r"(next_state));
                        *backward_state = next_state;
                    }
                }
            }
        }
        {
            ChoiceContext *mode_root = (ChoiceContext *)*continuation_root_cell;
            register u32 mode_offset asm("r3") = OFFSET(ChoiceContext,input_mode);
            /* D7E2 refreshes the root; its offset replaces the dead old root R3. */
            asm("" : "+r"(mode_offset) : "l"(mode_root));
            if (*((u8 *)mode_root + mode_offset) == 6) {
                StartChoiceUi(7,2);
                StartChoiceUi(8,2);
            }
        }
        break;
    }
    case 9:
        if (gChoiceUiSlots[gChoiceActiveUi].status == 0)
            PublishTerminalState(state, gChoiceResume);
        break;
    case 10: {
        register u32 raw asm("r3");
        register s32 signed_transition asm("r0");
        register ChoiceUiSlot *initial_ui asm("r1") = gChoiceUiSlots;
        register ChoiceUiSlot *retained_ui asm("r4");
        register TransitionByte *transition_address asm("r2");
        {
            register u32 transition_offset asm("r0") = 8 * sizeof(ChoiceUiSlot) + OFFSET(ChoiceUiSlot,transition);
            /* Own the one original address ADD, with its actual inputs/flags. */
            asm("add %0, %1, %2" : "=l"(transition_address)
                : "r"(initial_ui), "r"(transition_offset) : "cc");
        }
        raw = transition_address->raw;
        signed_transition = transition_address->signed_value;
        /* D83E retains the actual array base only after both byte views. */
        asm("add %0, %1, #0" : "=l"(retained_ui)
            : "r"(initial_ui), "r"(raw), "r"(signed_transition),
              "r"(transition_address) : "cc");
        if (signed_transition <= 20) {
            {
                register ChoiceContext *ui_context asm("r1") = gChoiceContext;
                register u32 category_offset asm("r2") = OFFSET(ChoiceContext,category);
                register u8 *category_address asm("r0");
                asm("add %0, %1, %2" : "=l"(category_address)
                    : "r"(ui_context), "r"(category_offset) : "cc");
                if (*category_address == 1) {
                    register u32 count_offset asm("r3") = OFFSET(ChoiceContext,candidate_count);
                    register u8 *count_address asm("r0");
                    asm("add %0, %1, %2" : "=l"(count_address)
                        : "r"(ui_context), "r"(count_offset) : "cc");
                    if (*count_address > 1) {
                        register u32 state_offset asm("r7") = OFFSET(ChoiceContext,selection_state);
                        register u8 *state_address asm("r1");
                        asm("add %0, %1, %2" : "=l"(state_address)
                            : "r"(ui_context), "r"(state_offset) : "cc");
                        *state_address = 7;
                    }
                }
            }
            {
                register u32 transition_offset asm("r0") = 8 * sizeof(ChoiceUiSlot) + OFFSET(ChoiceUiSlot,transition);
                register TransitionByte *writeback_address asm("r1");
                /* D864..D86C keeps the retained array base separate from its field. */
                asm("add %0, %1, %2" : "=l"(writeback_address)
                    : "r"(retained_ui), "r"(transition_offset) : "cc");
                writeback_address->raw = 20;
            }
            {
                register u32 resume_value asm("r0") = gChoiceResume;
                register u8 *resume_state asm("r1");
                /* D86E..D874 consumes the byte before defining its destination. */
                asm("mov %0, %1" : "=l"(resume_state)
                    : "h"(state), "r"(resume_value));
                *resume_state = resume_value;
            }
        } else {
            {register u32 decremented_transition asm("r0");
             /* One actual full-word decrement, followed by its typed byte store.
              * This owns the original arithmetic instruction and flags only. */
             asm("sub %0, %1, #2" : "=l"(decremented_transition) : "r"(raw) : "cc");
             transition_address->raw = decremented_transition;}
        }
        StartChoiceUi(8,3);
        break;
    }
    case 11: {
        u8 raw;
        register ChoiceUiSlot *ui_base asm("r0") = gChoiceUiSlots;
        register u32 transition_offset asm("r2") = 8 * sizeof(ChoiceUiSlot) + OFFSET(ChoiceUiSlot,transition);
        register TransitionByte *transition_address asm("r1");
        /* Own the actual address addition; the offset is consumed in R2
         * before that register is replaced by the raw byte read. */
        asm("add %0, %1, %2" : "=l"(transition_address)
            : "r"(ui_base), "r"(transition_offset) : "cc");
        raw = transition_address->raw;
        if (transition_address->signed_value > 29) {
            transition_address->raw = 30;
            {
                register u32 resume_value asm("r0") = gChoiceResume;
                register u8 *resume_state asm("r3");
                /* D8AC..D8B2 reads the value before defining this byte address. */
                asm("mov %0, %1" : "=l"(resume_state)
                    : "h"(state), "r"(resume_value));
                *resume_state = resume_value;
            }
        } else {
            transition_address->raw = raw + 2;
        }
        StartChoiceUi(8,3);
        break;
    }
    case 17:
        StartChoiceUi(7,5);
        PublishTerminalState(state, 18);
        break;
    case 5: case 6: case 8: case 12: case 13: case 14: case 15: case 16: case 18:
        break;
    }
}
