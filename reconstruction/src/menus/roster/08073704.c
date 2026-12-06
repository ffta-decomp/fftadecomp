/* ASM-derived MENU299-73704 reconstruction; M2C CFG assistance.
 * Whole original 2440B owner. Known widths and native callback ABI override
 * the tool's guesses. Offset views make no whole-workspace capacity claim.
 * Flag-byte layout corroborated by upstream fftadecomp f6df61ff src/0807411C.c.
 */
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;
typedef signed int s32;
typedef void (*TaskCallback)(u32, u8 *);
extern void TaskCallback_08076560(u32, u8 *);
extern void TaskCallback_0808BAD0(u32, u8 *);
extern void TaskCallback_0807411C(u32, u8 *);
/* 76B transition stride is native 08073F86 MUL76; native C case uses slot3+byte5. */
struct TransitionRecord { u8 tag; u8 unknown1[4]; u8 field5; u8 unknown6[70]; };
typedef char TransitionRecordSize[sizeof(struct TransitionRecord)==76?1:-1];
struct InputState { u16 held; u16 pressed; u16 repeated; };
struct MenuTransferFlags {
    u8 bit0:1, unknown1:1, bits23:2, upper:4;
} __attribute__((packed));
struct MenuFlagByte {
    u8 bit0:1, bit1:1, bit2:1, bit3:1, bit4:1, bit5:1, upper:2;
} __attribute__((packed));
typedef char MenuFlagByteSize[sizeof(struct MenuFlagByte)==1 ? 1 : -1];
extern u8 *gMenuWorkspace;
extern struct InputState gInput;
extern u8 gResumeState, gFollowingState, gTransitionIndex;
extern u8 gRosterSelection[], gUnitRecords[], gTaskGroup[];
extern u8 gDisplayContext[], gTransitionBank[], gTextScratch[];
extern const u8 gMenuText[], gFrameTilesA[], gFrameTilesB[];
#define BYTE_AT(p,n) (*(u8 *)((u8 *)(p)+(n)))
#define HALF_AT(p,n) (*(u16 *)((u8 *)(p)+(n)))
#define SIGNED_HALF_AT(p,n) (*(s16 *)((u8 *)(p)+(n)))
#define PTR_AT(p,n) (*(void **)((u8 *)(p)+(n)))
#define MENU_FLAGS(p) ((struct MenuFlagByte *)((u8 *)(p)+0x98b))
extern void HandleRosterInput(u16 keys, u32 fast);
extern void RetailCall_081416dc(u32);
extern void RetailCall_08087b30(u32);
extern void RetailCall_08072b74(u32);
extern u32 RetailCall_0808a084(void *);
extern void RetailCall_08074848(void), RetailCall_0807408c(void);
extern void RetailCall_08089540(void), RetailCall_08073380(u32);
extern void RetailCall_080735e0(void), RetailCall_08073254(void);
extern void RetailCall_08071378(void), RetailCall_0807478c(void);
extern void RetailCall_08141540(u32), RetailCall_08141520(u32);
extern s32 RetailCall_081426b8(s32, s32), RetailCall_08142950(s32, s32);
extern void RetailCall_080725b8(u32);
extern void RetailCall_0804c7a0(void *, u32);
extern void RetailCall_08072130(u32, void *);
extern u32 RetailCall_0808ef90(u32), RetailCall_08071888(u32);
extern void RetailCall_0800543c(void *, const void *);
extern void RetailCall_0814186c(const void *, void *, u32);
extern void RetailCall_08006adc(void *, u32, TaskCallback);
extern void RetailCall_08080e00(void);
extern void RetailCall_0804c524(void *,u32,u32,u32,u32,u32,u32,const void *,const void *,u32,u32);
extern void RetailCall_080734cc(void), RetailCall_0808a604(u32,u32);
extern void RetailCall_08087160(void), RetailCall_08087300(void);
extern void RetailCall_080712d0(void), RetailCall_080748a8(void);
extern void RetailCall_08021ad0(void *), RetailCall_08006b5c(void *);
/* Native retains the display-context object base and reads its word4 member;
 * folding the field address into an independent absolute symbol loses that graph. */
static inline void *ReadDisplayContextObject(void)
{
    u8 *display_context_base = gDisplayContext;
    asm("" : "+r"(display_context_base));
    return PTR_AT(display_context_base, 4);
}
static inline u8 *ReadTaskGroupState(void)
{
    u8 *task_group_base = gTaskGroup;
    asm("" : "+r"(task_group_base));
    return PTR_AT(task_group_base, 12);
}
void CoreFrame32_00073704(u32 unused_slot, u8 *state) {
    u32 selected_index;
    register s32 observed_state asm("r2");
    u8 *late_mode_field;
    u8 *late_inactive_field;
    u32 late_mode;
    u32 late_inactive;
    u32 selected_scroll_negated;
    register u32 motion_field_offset asm("r3");
    s32 scaled_x_word, scaled_y_word;
    s16 temp_r2_3;
    s16 temp_r2_8;
    s32 temp_r5_2;
    s32 temp_r5_3;
    u32 temp_r0_10;
    u32 temp_r0_7;
    u16 temp_r1_2;
    u16 temp_r1_3;
    u16 temp_r4_2;
    u16 temp_r5;
    u8 temp_r0_2;
    u8 temp_r0_3;
    u8 temp_r1;
    u8 temp_r1_25;
    u8 temp_r1_5;
    struct MenuFlagByte temp_r2_5;
    struct MenuFlagByte temp_r2_7;
    register u32 temp_r3 asm("r3");
    u8 temp_r3_3;
    struct MenuFlagByte temp_r3_4;
    void *temp_r0;
    void *temp_r0_11;
    void *temp_r0_12;
    void *temp_r0_4;
    void *temp_r0_5;
    void *temp_r0_6;
    void *temp_r0_8;
    void *temp_r0_9;
    void *temp_r1_10;
    void *temp_r1_11;
    void *temp_r1_12;
    void *temp_r1_13;
    void *temp_r1_14;
    void *temp_r1_15;
    void *temp_r1_16;
    void *temp_r1_17;
    void *temp_r1_18;
    void *temp_r1_19;
    void *temp_r1_20;
    void *temp_r1_21;
    void *temp_r1_22;
    void *temp_r1_23;
    void *temp_r1_24;
    void *temp_r1_26;
    void *temp_r1_27;
    void *temp_r1_28;
    void *temp_r1_4;
    void *temp_r1_6;
    void *temp_r1_7;
    void *temp_r1_8;
    void *temp_r1_9;
    void *temp_r2_10;
    void *temp_r2_11;
    void *temp_r2_2;
    void *temp_r2_4;
    void *temp_r2_6;
    void *temp_r2_9;
    void *temp_r3_2;
    register void *temp_r4 asm("r4");
    void *temp_r4_3;
    void *temp_r4_4;
    void *temp_r4_5;
    void *temp_r4_6;
    void *var_r0;

    register u8 **timer_root_cell asm("r5");
    u8 previous_timer;
    previous_timer = BYTE_AT(gMenuWorkspace, 36)++;
    timer_root_cell = &gMenuWorkspace;
    asm("" : "+r" (timer_root_cell));
    if (previous_timer > 15) {
        BYTE_AT(gMenuWorkspace, 0x24) = 0U;
    }
    observed_state = *state;
    asm("" : "+r" (observed_state));
    switch (observed_state) {                       /* original signed int dispatch */
    case 0x0:
        RetailCall_081416dc(0);
        /* fallthrough */
    case 0x1: {
        register u8 *record_bank asm("r8");
        u8 **selected_record_cell;
        u32 record_byte_offset;
        u32 selected_record_flags;
        u32 selected_record_side;
        u32 bank_to_selection;
        register u32 transfer_flag_offset asm("r3");
        register u8 *transfer_flag_field asm("r1");
        register u32 inactive_field_offset asm("r3");
        BYTE_AT(gMenuWorkspace, 0x44d) = 0;
        RetailCall_08087b30(0xFF);
        RetailCall_08072b74(0);
        selected_index = RetailCall_0808a084(gMenuWorkspace + 0x96C);
        temp_r2_9 = gMenuWorkspace;
        selected_record_cell = (u8 **)((u8 *)temp_r2_9 + 0x1d0c);
        record_byte_offset = 0x108 * selected_index;
        record_bank = gUnitRecords;
        asm("" : "+h" (record_bank));
        /* The scaled ordinal is consumed destructively as the address word;
         * the independent retained record bank remains live for its later step. */
        record_byte_offset += (u32)record_bank;
        temp_r1_14 = (void *)record_byte_offset;
        *selected_record_cell = temp_r1_14;
        /* Native reads and masks this real selected-record field before
         * forming the separate workspace byte destination. */
        selected_record_flags = 0x1C & HALF_AT(temp_r1_14, 0x28);
        BYTE_AT(temp_r2_9, 0x1d09) = selected_record_flags;
        RetailCall_08074848();
        RetailCall_0807408c();
        RetailCall_08089540();
        RetailCall_08073380(0);
        RetailCall_080735e0();
        temp_r1_15 = gMenuWorkspace;
        ((struct MenuTransferFlags *)((u8 *)temp_r1_15 + 0x95e))->bits23 = 0;
        transfer_flag_field = gMenuWorkspace;
        transfer_flag_offset = 0x970;
        /* Actual following ADD operand already binds this initialized offset. */
        /* Actual field pointer += byte offset: original ADD R1,R1,R3.
         * Both operands are defined and the result feeds the real byte RMW.
         * Owning only this 2B ADD avoids the extra address-copy temporary. */
        asm("add %0, %0, %1" : "+l"(transfer_flag_field)
            : "l"(transfer_flag_offset) : "cc");
        *transfer_flag_field = (u8)(*transfer_flag_field | 1);
        temp_r1_17 = gMenuWorkspace;
        MENU_FLAGS(temp_r1_17)->bit0 = 1;
        temp_r1_18 = gMenuWorkspace;
        MENU_FLAGS(temp_r1_18)->bit1 = 1;
        temp_r1_19 = gMenuWorkspace;
        MENU_FLAGS(temp_r1_19)->bit2 = 0;
        temp_r1_20 = gMenuWorkspace;
        MENU_FLAGS(temp_r1_20)->bit3 = 1;
        temp_r1_21 = gMenuWorkspace;
        MENU_FLAGS(temp_r1_21)->bit4 = 0;
        temp_r1_22 = gMenuWorkspace;
        MENU_FLAGS(temp_r1_22)->upper = 0;
        temp_r3_2 = gMenuWorkspace;
        bank_to_selection = 0x2050;
        /* The original mutates its retained bank before the byte20 read;
         * folding this into a fresh base+0x2064 address loses that operation. */
        asm("add %0, %1" : "+h"(record_bank) : "l"(bank_to_selection));
        /* Native reads the actual byte20 and projects bit7 before computing
         * the flag-byte destination address from the captured workspace. */
        {
            /* Native 0807389E copies the retained high bank into the actual
             * byte-load base R2; preserve that value at its real use. */
            register const u8 *bank_read_base asm("r2") = record_bank;
            asm("" : : "r"(bank_read_base));
            selected_record_side = BYTE_AT(bank_read_base, 20) >> 7;
        }
        MENU_FLAGS(temp_r3_2)->bit5 = selected_record_side;
        {
            register u8 *inactive_root asm("r0") = gMenuWorkspace;
            inactive_field_offset = 0x988;
            /* Original 080738B8 short offset is independent of flag offset98B. */
            /* Actual following ADD operand already binds this initialized offset. */
            /* Same observed destructive address phase as the matched970field;
             * root R0 becomes the real 988 byte destination before FF exists. */
            asm("add %0, %0, %1" : "+l"(inactive_root)
                : "l"(inactive_field_offset) : "cc");
            *inactive_root = 0xFF;
        }
        BYTE_AT(gMenuWorkspace, 0x25) = 0xFU;
        HandleRosterInput(0xFFFFU, 0);
        RetailCall_08073254();
        RetailCall_08071378();
        HALF_AT(gMenuWorkspace, 0x26) = 8U;
        gResumeState = 3U;
        *state = 7;
        return;
    }
    case 0x2: {
        register u8 *setup_scratch asm("r4");
        register u8 timer_clear asm("r4");
        s16 *scroll_delta_target;
        register u32 scroll_delta_field_offset asm("r3");
        u8 *setup_mode_field;
        register u32 setup_fast asm("r1");
        setup_scratch = gTextScratch;
        /* Native 0807391C captures this real base before the feedback call;
         * both text services consume that same pointer before R4 becomes zero. */
        asm("" : "+r"(setup_scratch));
        RetailCall_08089540();
        RetailCall_0800543c(setup_scratch, gMenuText);
        RetailCall_0814186c(setup_scratch, (void *)0x0600AB60, 0x1C0);
        RetailCall_08074848();
        RetailCall_0807408c();
        setup_mode_field = gMenuWorkspace + 0x450;
        setup_fast = 1;
        /* Native one full-word 1 supplies both the byte publication and the
         * actual int fast argument; the byte store must not narrow its carrier. */
        asm("" : "+r"(setup_fast));
        *setup_mode_field = setup_fast;
        HandleRosterInput(0xFFFFU, setup_fast);
        temp_r1_23 = gMenuWorkspace;
        selected_scroll_negated = 0U - (u16)SIGNED_HALF_AT(temp_r1_23, 0x994);
        /* Native 0807395A loads the independent target-field offset 0x99C;
         * it does not increment the already consumed source offset 0x994. */
        scroll_delta_field_offset = 0x99C;
        asm("" : "+r"(scroll_delta_field_offset));
        scroll_delta_target = (s16 *)((u8 *)temp_r1_23 + scroll_delta_field_offset);
        /* Native zero is defined before the field publication, retained across
         * the refresh call, and consumed by the real timer-byte clear. */
        timer_clear = 0;
        asm("" : : "r"(timer_clear));
        *scroll_delta_target = (s16)selected_scroll_negated;
        RetailCall_080735e0();
        BYTE_AT(gMenuWorkspace, 0x24) = timer_clear;
        gResumeState = 3U;
        *state = 0xE;
        return;
    }
    case 0x3: {
        register u32 bit1_mask asm("r8");
        register u8 flag_bit1 asm("r9");
        temp_r4 = gMenuWorkspace;
        /* Original 22-byte decode of the real flag byte. The two constant
         * masks have distinct native lifetimes (QI R9 and SI R8); the final
         * word result is explicitly narrowed before its genuine consumers.
         * One actual RAM byte is read through the initialized root input. */
        asm("mov r1, #151\n\tlsl r1, r1, #4\n\t"
            "add r0, %3, r1\n\tldrb r1, [r0]\n\t"
            "mov %2, #2\n\tmov %0, %2\n\t"
            "mov r0, #2\n\tmov %1, r0\n\t"
            "and r0, r1\n\tlsl r0, r0, #24\n\tlsr %2, r0, #24"
            : "=h"(flag_bit1), "=h"(bit1_mask), "=&l"(temp_r3)
            : "r"(temp_r4) : "r0", "r1", "cc", "memory");
        if (temp_r3 != 0) {
            goto refresh_roster;
        }
        temp_r1_2 = gInput.pressed;
        if (1 & temp_r1_2) {
            {
                register u32 mode_field_offset asm("r1") = 0x450;
                register u8 *mode_field asm("r0");
                /* Native 739C0..C6 keeps the workspace root and defines a
                 * separate field address before storing the real R2 state. */
                /* Actual following ADD operand already binds this initialized offset. */
                asm("add %0, %1, %2" : "=l"(mode_field)
                    : "l"(temp_r4), "l"(mode_field_offset) : "cc");
                asm("" : "+r"(observed_state));
                *mode_field = (u8)observed_state;
            }
            {
                register u8 *publication_root asm("r0") = gMenuWorkspace;
                register u32 count_field_offset asm("r2") = 0xBE4;
                register u16 *count_field asm("r1");
                register u32 cursor_zero asm("r2");
                register u32 cursor_field_offset asm("r3");
                /* Original count address dies at STRH before R3 is reused for
                 * the independent cursor field. R2 zero is a real later store. */
                /* Actual following ADD operand already binds this initialized offset. */
                asm("add %0, %1, %2" : "=l"(count_field)
                    : "l"(publication_root), "l"(count_field_offset) : "cc");
                cursor_zero = 0;
                asm("" : "+r"(cursor_zero));
                *count_field = (u16)temp_r3;
                cursor_field_offset = 0xC1C;
                /* Actual following ADD operand already binds this initialized offset. */
                asm("add %0, %0, %1" : "+l"(publication_root)
                    : "l"(cursor_field_offset) : "cc");
                *publication_root = cursor_zero;
            }
            RetailCall_08141540(0x64);
            temp_r4_4 = gMenuWorkspace;
            {
                register u32 selected_index_word asm("r1") = 0x986;
                register u8 *selected_index_field asm("r0");
                /* Native39E0..E4 reuses the offset carrier for the zero-extended
                 * index byte. UnlikeT18, no hard offset survives the read. */
                asm("add %0, %2, %1\n\tldrb %1, [%0]"
                    : "=&l"(selected_index_field), "+l"(selected_index_word)
                    : "l"(temp_r4_4) : "cc", "memory");
                temp_r0_6 = (u8 *)temp_r4_4 + selected_index_word * 20;
            }
            {
                register u32 selected_y_offset asm("r2") = 0x9F8;
                s32 selected_y;
                /* Native 739EE..9FC destructively changes this same field
                 * offset by100 after the selected-record halfword read. */
                asm("" : "+r"(selected_y_offset));
                selected_y = SIGNED_HALF_AT(temp_r0_6, selected_y_offset);
                selected_y_offset -= 100;
                asm("" : "+r"(selected_y_offset));
                {
                    register s32 workspace_y_word asm("r1") = (s32)((u8 *)temp_r4_4 + selected_y_offset);
                    /* Native39FA..FC zeroes R3 and destructively replaces the
                     * real field address R1 with its signed halfword value. */
                    asm("mov r3, #0\n\tldrsh %0, [%0, r3]"
                        : "+l"(workspace_y_word) : : "r3", "cc", "memory");
                    temp_r5_3 = selected_y - workspace_y_word + 0x2C;
                }
            }
            temp_r2_8 = SIGNED_HALF_AT(temp_r0_6, 0x9f6);
            scaled_x_word = temp_r2_8 * 8;
            motion_field_offset = 0xbe8;
            asm("" : "+r"(motion_field_offset));
            HALF_AT(temp_r4_4, motion_field_offset) = (s16)scaled_x_word;
            scaled_y_word = temp_r5_3 * 8;
            motion_field_offset += 2;
            asm("" : "+r"(motion_field_offset));
            HALF_AT(temp_r4_4, motion_field_offset) = (s16)scaled_y_word;
            HALF_AT(temp_r4_4, 0xbf0) = ({
                register u32 extent_word asm("r0");
                /* Original full-word constant is formed in R0 after its
                 * destination address, then stored through the real u16 field. */
                asm("mov %0, #128\n\tlsl %0, %0, #3"
                    : "=l"(extent_word) : : "cc");
                extent_word;
            });
            motion_field_offset += 8;
            /* Following real ADD already consumes the initialized R3 offset. */
            {
                register u16 *extent_field asm("r1");
                register u32 extent_word asm("r0");
                /* Native 3A28/3CEA derives the actual destination separately
                 * from its offset R3, before defining the stored extent. */
                asm("add %0, %1, %2" : "=l"(extent_field)
                    : "l"(temp_r4_4), "l"(motion_field_offset) : "cc");
                asm("mov %0, #224\n\tlsl %0, %0, #1"
                    : "=l"(extent_word) : : "cc");
                *extent_field = extent_word;
            }
            HALF_AT(temp_r4_4, 0xbec) = RetailCall_081426b8((0x80 - temp_r2_8) * 8, 0x1E);
            HALF_AT(temp_r4_4, 0xbee) = RetailCall_081426b8((0x38 - temp_r5_3) * 8, 0x1E);
            BYTE_AT(temp_r4_4, 0x453) = 8;
            RetailCall_08141520(0x9D);
            temp_r1_12 = gMenuWorkspace;
            MENU_FLAGS(temp_r1_12)->bit0 = 0;
            RetailCall_080725b8(1);
            RetailCall_0807478c();
            RetailCall_0804c7a0(ReadDisplayContextObject(), 0x18);
            gResumeState = 9U;
            *state = 4;
            return;
        }
        /* Native 3AC8 copies the surviving mask R8 into a real low
         * working word before destructively intersecting pressed keys. */
        {
        register u32 pressed_bit1 asm("r0");
        asm("mov %0, %1\n\tand %0, %2" : "=&l"(pressed_bit1)
            : "h"(bit1_mask), "l"(temp_r1_2) : "cc");
        if (pressed_bit1) {
            RetailCall_08141540(0x69);
            gResumeState = 0xFF;
            *state = 8;
            return;
        }
        }
        HandleRosterInput(gInput.repeated, 0);
        temp_r2_2 = gMenuWorkspace;
        temp_r0_2 = BYTE_AT(temp_r2_2, 0x25);
        if (temp_r0_2 != 0) {
            BYTE_AT(temp_r2_2, 0x25) = (u8) (temp_r0_2 - 1);
            goto refresh_roster;
        }
        if (BYTE_AT(temp_r2_2, 0x450) == 8) {
            goto refresh_roster;
        }
        temp_r1_3 = gInput.pressed;
        temp_r4_2 = 0x100 & temp_r1_3;
        /* Original priority and physical fallthrough: L, then R, then Select.
         * The L path branches forward to the single shared refresh tail. */
        if (temp_r4_2 != 0) {
        u8 *roster_selection_base;
        RetailCall_08141540(0x9C);
        /* Actual immutable object base is born after the feedback helper;
         * byte20/21 remain member offsets of that one call-crossing base. */
        roster_selection_base = gRosterSelection;
        asm("" : : "r"(roster_selection_base));
        temp_r1_5 = BYTE_AT(roster_selection_base, 20);
        if ((0x7F & temp_r1_5) != BYTE_AT(roster_selection_base, 21)) {
            temp_r1_6 = gMenuWorkspace;
            MENU_FLAGS(temp_r1_6)->bit0 = 1;
            temp_r1_7 = gMenuWorkspace;
            BYTE_AT(temp_r1_7, 0x98b) |= flag_bit1;
            {
                register u8 *side_flag_root asm("r2") = gMenuWorkspace;
                u32 selected_side = BYTE_AT(roster_selection_base, 20) >> 7;
                /* Root lives across projection; the projected scalar dies
                 * destructively in its real bitfield publication. UnlikeT26,
                 * no fixed R1 interval survives through the lowered AND. */
                asm("" : "+r"(side_flag_root), "+r"(selected_side));
                MENU_FLAGS(side_flag_root)->bit5 = selected_side;
            }
            temp_r1_8 = gMenuWorkspace;
            temp_r2_5 = *MENU_FLAGS(temp_r1_8);
            MENU_FLAGS(temp_r1_8)->bit3 = ~temp_r2_5.bit2;
            BYTE_AT(roster_selection_base, 20) = (u8) ((0x80 & BYTE_AT(roster_selection_base, 20)) | BYTE_AT(roster_selection_base, 21));
            RetailCall_08072130(BYTE_AT(roster_selection_base, 20), gMenuWorkspace + 0x9BA);
        } else {
            {
                register u32 toggled_side_word asm("r0") = 0x80;
                /* Native 3BA8..AC uses the mask as destructive word result;
                 * the real byte read remains in R1 and C owns the byte store. */
                asm("eor %0, %1" : "+l"(toggled_side_word)
                    : "l"(temp_r1_5) : "cc");
                BYTE_AT(roster_selection_base, 20) = toggled_side_word;
            }
            temp_r1_9 = gMenuWorkspace;
            MENU_FLAGS(temp_r1_9)->bit0 = 1;
            temp_r1_10 = gMenuWorkspace;
            BYTE_AT(temp_r1_10, 0x98b) |= flag_bit1;
            {
                register u8 *side_flag_root asm("r2") = gMenuWorkspace;
                u32 selected_side = BYTE_AT(roster_selection_base, 20) >> 7;
                /* Root lives across projection; the projected scalar dies
                 * destructively in its real bitfield publication. UnlikeT26,
                 * no fixed R1 interval survives through the lowered AND. */
                asm("" : "+r"(side_flag_root), "+r"(selected_side));
                MENU_FLAGS(side_flag_root)->bit5 = selected_side;
            }
            temp_r1_11 = gMenuWorkspace;
            temp_r2_7 = *MENU_FLAGS(temp_r1_11);
            MENU_FLAGS(temp_r1_11)->bit3 = ~temp_r2_7.bit2;
            RetailCall_08072130(BYTE_AT(roster_selection_base, 20), gMenuWorkspace + 0x9BA);
        }
        RetailCall_08071378();
        RetailCall_080725b8(0);
        HandleRosterInput(0xFFFFU, 0);
        BYTE_AT(gMenuWorkspace, 0x25) = 0xFU;
            goto refresh_roster;
        }
        {
            temp_r5 = 0x200 & temp_r1_3;
            if (temp_r5 != 0) {
                u8 *roster_index_base;
                RetailCall_08141540(0x64);
                roster_index_base = gRosterSelection;
                asm("" : : "r"(roster_index_base));
                temp_r0_3 = BYTE_AT(roster_index_base, 21);
                if ((u32) temp_r0_3 <= 3U) {
                    BYTE_AT(roster_index_base, 21) = (u8) (temp_r0_3 + 1);
                } else {
                    BYTE_AT(roster_index_base, 21) = (u8) temp_r4_2;
                }
                RetailCall_08071378();
                RetailCall_080725b8(0);
                HandleRosterInput(0xFFFFU, 0);
                goto refresh_roster;
            }
            {
            register u32 select_key_word asm("r0") = 8;
            /* Native 3C78..7C preserves the loaded key word and destructively
             * intersects the independent real mask before the C condition. */
            asm("and %0, %1" : "+l"(select_key_word)
                : "l"(temp_r1_3) : "cc");
            if (select_key_word) {
                if (RetailCall_0808ef90(6) == 0) {
                    RetailCall_08141540(0x6A);
                    return;
                }
                /* Native 08073C96 materializes this actual mode after the
                 * query, independently of the earlier switch selector. */
                late_mode_field = gMenuWorkspace + 0x450;
                asm("mov %0, %1" : "=l"(late_mode) : "I"(3) : "cc");
                *late_mode_field = (u8)late_mode;
                temp_r4_3 = gMenuWorkspace;
                HALF_AT(temp_r4_3, 0xbe4) = temp_r5;
                temp_r0_4 = temp_r4_3 + (BYTE_AT(temp_r4_3, 0x986) * 0x14);
                temp_r5_2 = (SIGNED_HALF_AT(temp_r0_4, 0x9f8) - SIGNED_HALF_AT(temp_r4_3, 0x994)) + 0x2C;
                temp_r2_3 = SIGNED_HALF_AT(temp_r0_4, 0x9f6);
                scaled_x_word = temp_r2_3 * 8;
                motion_field_offset = 0xbe8;
                asm("" : "+r"(motion_field_offset));
                HALF_AT(temp_r4_3, motion_field_offset) = (s16)scaled_x_word;
                scaled_y_word = temp_r5_2 * 8;
                motion_field_offset += 2;
                asm("" : "+r"(motion_field_offset));
                HALF_AT(temp_r4_3, motion_field_offset) = (s16)scaled_y_word;
                HALF_AT(temp_r4_3, 0xbf0) = ({
                register u32 extent_word asm("r0");
                /* Original full-word constant is formed in R0 after its
                 * destination address, then stored through the real u16 field. */
                asm("mov %0, #128\n\tlsl %0, %0, #3"
                    : "=l"(extent_word) : : "cc");
                extent_word;
            });
                motion_field_offset += 8;
                /* Following real ADD already consumes the initialized R3 offset. */
                {
                register u16 *extent_field asm("r1");
                register u32 extent_word asm("r0");
                /* Native 3A28/3CEA derives the actual destination separately
                 * from its offset R3, before defining the stored extent. */
                asm("add %0, %1, %2" : "=l"(extent_field)
                    : "l"(temp_r4_3), "l"(motion_field_offset) : "cc");
                asm("mov %0, #224\n\tlsl %0, %0, #1"
                    : "=l"(extent_word) : : "cc");
                *extent_field = extent_word;
            }
                HALF_AT(temp_r4_3, 0xbec) = RetailCall_081426b8((0x80 - temp_r2_3) * 8, 0x1E);
                HALF_AT(temp_r4_3, 0xbee) = RetailCall_081426b8((0x38 - temp_r5_2) * 8, 0x1E);
                BYTE_AT(temp_r4_3, 0x453) = 8;
                RetailCall_08141520(0x9D);
                RetailCall_080725b8(1);
                temp_r1_4 = gMenuWorkspace;
                MENU_FLAGS(temp_r1_4)->bit0 = 0;
                RetailCall_0807478c();
                gResumeState = 0xAU;
                *state = 5;
                goto refresh_roster;
            }
            }
            goto refresh_roster;
                }
refresh_roster:
        RetailCall_08073254();
        RetailCall_08071378();
        return;
    
    }
    case 0x4:
        RetailCall_08073254();
        if (RetailCall_08071888(0) == 0) {
            return;
        }
        temp_r0_8 = gMenuWorkspace;
        HALF_AT(temp_r0_8, 0xc08) = 0;
        HALF_AT(temp_r0_8, 0x998) = 0;
        {
            register u8 *registration_group asm("r0") = gTaskGroup;
            register TaskCallback registration_callback asm("r2") = TaskCallback_08076560;
            register u32 registration_slot asm("r1");
            /* T23 observed correct pointer-before-slot argument definition. */
            asm("" : "+r"(registration_group), "+r"(registration_callback));
            registration_slot = 1;
            /* Native case4 owns this call separately from case5. Attach writes
             * callbacks[slot] and slot_state[slot]; preserve these real effects.
             * All caller-clobbered values and LR/CC are declared. */
            asm volatile("bl RetailCall_08006adc"
                : "+r"(registration_group), "+r"(registration_slot),
                  "+r"(registration_callback)
                : : "r3", "r12", "lr", "cc", "memory");
        }
        goto resume_menu_state;
    case 0x5:
        RetailCall_08073254();
        if (RetailCall_08071888(1) == 0) {
            return;
        }
        RetailCall_08006adc(gTaskGroup, 1, TaskCallback_0808BAD0);
        goto resume_menu_state;
    case 0x6:
        return;
    case 0x9: {
        register u8 *loaded_task_group asm("r0") = gTaskGroup;
        u8 *held_task_group;
        u8 task_state;
        /* Native keeps the group object, not the address of its word12 cell.
         * The R0 base is consumed by the first field read before the held copy. */
        asm("" : "+r"(loaded_task_group));
        task_state = BYTE_AT(PTR_AT(loaded_task_group, 12), 1);
        held_task_group = loaded_task_group;
        asm("" : "+r"(held_task_group));
        if (task_state == 0xFD) {
            if (1 & BYTE_AT(gMenuWorkspace, 0x95e)) {
                RetailCall_08080e00();
                temp_r0_9 = gMenuWorkspace;
                ((struct MenuTransferFlags *)((u8 *)temp_r0_9 + 0x95e))->bit0 = 0;
            }
            *state = 0xFB;
        }
        if (BYTE_AT(PTR_AT(held_task_group, 12), 1) != 0xFF) {
            return;
        }
        goto block_84;
    }
    case 0xA:
        if (BYTE_AT(ReadTaskGroupState(), 1) != 0xFF) {
            return;
        }
        RetailCall_0804c524(ReadDisplayContextObject(), 0x19, 0, 0, 0, 0, 3, gFrameTilesA, gFrameTilesB, 0x1B0, 0);
block_84:
        *state = 2;
        return;
    case 0xB: {
        register u8 *transition_root_b asm("r0");
        if (BYTE_AT(gMenuWorkspace, 0x450) != 8) {
            return;
        }
        RetailCall_080734cc();
        transition_root_b = gTransitionBank;
        asm("" : "+r"(transition_root_b));
        BYTE_AT(transition_root_b, 233) = 1;
        RetailCall_0808a604(3, 0xB);
        *state = 0xC;
        return;
    }
    case 0xC: {
        register u8 *transition_root asm("r0");
        register u32 resume_after_transition asm("r4");
        if (!(1 & gInput.pressed)) {
            return;
        }
        gTransitionIndex = 3;
        transition_root = gTransitionBank;
        asm("" : "+r"(transition_root));
        /* Native 3EB2 defines a separate full word after the record base load.
         * It survives the transition helper and supplies only the resume byte. */
        asm("mov %0, %1" : "=l"(resume_after_transition) : "I"(3) : "cc");
        ((struct TransitionRecord *)transition_root)[3].field5 = 1;
        RetailCall_0808a604(3, 0xC);
        gResumeState = (u8)resume_after_transition;
        *state = 0xD;
        return;
    }
    case 0x7:
        temp_r4_5 = gMenuWorkspace;
        BYTE_AT(temp_r4_5, 0x25) = RetailCall_08142950(BYTE_AT(temp_r4_5, 0x25) + 1, 0xF0);
        temp_r1_13 = gMenuWorkspace;
        temp_r0_7 = HALF_AT(temp_r1_13, 0x26) - 1;
        HALF_AT(temp_r1_13, 0x26) = temp_r0_7;
        if (((u32) temp_r0_7 << 0x10) == 0) {
            *state = gResumeState;
            gResumeState = (u8) gFollowingState;
        }
        var_r0 = gMenuWorkspace;
        goto block_99;
    case 0x8:
        temp_r4_6 = gMenuWorkspace;
        BYTE_AT(temp_r4_6, 0x25) = RetailCall_08142950(BYTE_AT(temp_r4_6, 0x25) + 1, 0xF0);
        temp_r1_24 = gMenuWorkspace;
        temp_r0_10 = HALF_AT(temp_r1_24, 0x26) + 1;
        HALF_AT(temp_r1_24, 0x26) = temp_r0_10;
        if ((u16)temp_r0_10 == 8) {
            if (1 & BYTE_AT(temp_r1_24, 0x95e)) {
                RetailCall_08080e00();
                temp_r0_11 = gMenuWorkspace;
                ((struct MenuTransferFlags *)((u8 *)temp_r0_11 + 0x95e))->bit0 = 0;
            }
            *state = gResumeState;
            gResumeState = (u8) gFollowingState;
            timer_root_cell = &gMenuWorkspace;
        }
        var_r0 = *timer_root_cell;
block_99:
        RetailCall_08087554(8, (u8) HALF_AT(var_r0, 0x26));
        return;
    case 0xD: {
        register struct TransitionRecord *transition_records asm("r2") =
            (struct TransitionRecord *)gTransitionBank;
        /* Native 08073F80 defines the real record bank before the index load. */
        asm("" : "+r"(transition_records));
        /* Original 08073F90 takes the nonzero exit, then the zero edge jumps
         * to the existing common resume store. Keep that explicit CFG order. */
        if (transition_records[gTransitionIndex].tag != 0) {
            return;
        }
        goto resume_menu_state;
    }
    case 0xE:
        RetailCall_08073254();
        if (BYTE_AT(gMenuWorkspace, 36)++ > 10) {
            temp_r1_26 = gMenuWorkspace;
            MENU_FLAGS(temp_r1_26)->bit0 = 1;
            temp_r1_27 = gMenuWorkspace;
            MENU_FLAGS(temp_r1_27)->bit1 = 1;
            {
                register u8 *flag_field asm("r2") = gMenuWorkspace + 0x98b;
                register u32 flag_snapshot asm("r3");
                register u32 copied_bit5 asm("r1");
                register u32 copied_flags asm("r0");
                /* Original same-byte bit5 publication is a real one-load RMW:
                 * (snapshot & ~32) | (snapshot & 32). Preserve the observed
                 * destructive word masks; C still forms its field and stores
                 * the byte. Outputs are early-clobber and RAM read explicit. */
                asm("ldrb %0, [%3]\n\t"
                    "mov %1, #32\n\tand %1, %0\n\t"
                    "mov %2, #33\n\tneg %2, %2\n\t"
                    "and %2, %0\n\torr %2, %1"
                    : "=&l"(flag_snapshot), "=&l"(copied_bit5), "=&l"(copied_flags)
                    : "l"(flag_field) : "cc", "memory");
                *flag_field = copied_flags;
            }
            temp_r2_11 = gMenuWorkspace;
            temp_r3_4 = *MENU_FLAGS(temp_r2_11);
            MENU_FLAGS(temp_r2_11)->bit3 = ~temp_r3_4.bit2;
            temp_r1_28 = gMenuWorkspace;
            BYTE_AT(temp_r1_28, 0x970) = (u8) (BYTE_AT(temp_r1_28, 0x970) | 1);
            RetailCall_080725b8(0);
resume_menu_state:
            *state = gResumeState;
            return;
        }
        break;
    case 0xFD:
        if (BYTE_AT(gMenuWorkspace, 0x96c) == 0xFF) {
        case 0xFB:
            RetailCall_08006adc(gTaskGroup, 4, TaskCallback_0807411C);
            RetailCall_08087160();
            RetailCall_08087300();
            RetailCall_080712d0();
            *state = 1;
            return;
        }
        break;
    case 0xFF:
        RetailCall_08021ad0(PTR_AT(gMenuWorkspace, 0x440));
        RetailCall_080748a8();
        RetailCall_08006b5c(gTaskGroup);
        /* Native 08074072 materializes the inactive sentinel after all
         * teardown calls. This real instruction is a 2-byte mixed island. */
        late_inactive_field = gMenuWorkspace + 0x44f;
        asm("mov %0, %1" : "=l"(late_inactive) : "I"(255) : "cc");
        *late_inactive_field = (u8)late_inactive;
        break;
    }
}
