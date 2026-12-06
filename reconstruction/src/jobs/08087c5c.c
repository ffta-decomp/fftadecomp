typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;
typedef signed int s32;

/* Contract-only overlay: original SP-relative local ranges and widths. */
typedef struct CoreScene34_00087C5C_WorkFrame {
    u8 record[264];
    u8 property_slot[4];
    const u8 *candidate_input;
    u8 *derived_output;
    u32 threshold_word;
    u32 saved_record_byte;
} CoreScene34_00087C5C_WorkFrame;

#define W2_OFFSETOF(type, member) ((u32)&(((type *)0)->member))
typedef char W2_frame_size_is_284[(sizeof(CoreScene34_00087C5C_WorkFrame) == 284) ? 1 : -1];
typedef char W2_record_offset_is_0[(W2_OFFSETOF(CoreScene34_00087C5C_WorkFrame, record) == 0) ? 1 : -1];
typedef char W2_property_slot_offset_is_264[(W2_OFFSETOF(CoreScene34_00087C5C_WorkFrame, property_slot) == 264) ? 1 : -1];
typedef char W2_input_pointer_offset_is_268[(W2_OFFSETOF(CoreScene34_00087C5C_WorkFrame, candidate_input) == 268) ? 1 : -1];
typedef char W2_output_pointer_offset_is_272[(W2_OFFSETOF(CoreScene34_00087C5C_WorkFrame, derived_output) == 272) ? 1 : -1];
typedef char W2_threshold_offset_is_276[(W2_OFFSETOF(CoreScene34_00087C5C_WorkFrame, threshold_word) == 276) ? 1 : -1];
typedef char W2_saved_offset_is_280[(W2_OFFSETOF(CoreScene34_00087C5C_WorkFrame, saved_record_byte) == 280) ? 1 : -1];
typedef char W2_pointer_width_is_32[(sizeof(void *) == 4) ? 1 : -1];

extern void RetailCall_081443FC(void *destination, const void *source, u32 byte_count);
typedef void (*UnitAreaInitializer)(void *, u32);
extern UnitAreaInitializer UnitAreaInitializers[];
extern u8 UnitField01AboveOne(const void *record);
extern s32 SignedModulo(s32 dividend, s32 divisor);
extern void ApplyUnitJob(void *record, u8 candidate_value);
extern u32 ReadUnitRecordPropertyAndSlot(const void *record, u8 *slot);
extern void BattleStateDependency_00005318(const void *source, void *destination,
                                          u8 table_value, u32 one);
extern void BiosCpuSet(const void *source, void *destination, u32 halfword_count);

/* Symbol bindings only; no helper bodies or emitted instructions. */


/* Unsized original EWRAM byte storage; no guessed unit capacity. */
/* Layout reference: shubshub/fftadecomp aac1e134, src/08087B30.c.
 * Only physical +0x80, stride0x108/+4 are transferred. Current accessed fields
 * below come from 08087C5C itself, not a global semantic reconstruction. */
struct UnitRecord08087C5C {
    u8 unknown00[4];
    u8 field04, field05, unknown06, field07;
    u8 unknown08[34];
    u16 clear_fields[5];
    u8 callback_area[212];
};
struct GameState08087C5C {
    u8 unknown00[0x80];
    struct UnitRecord08087C5C units[24];
};
typedef char unit_size_is264[(sizeof(struct UnitRecord08087C5C)==264)?1:-1];
typedef char clear_field_offset42[(W2_OFFSETOF(struct UnitRecord08087C5C,clear_fields)==42)?1:-1];
typedef char callback_offset52[(W2_OFFSETOF(struct UnitRecord08087C5C,callback_area)==52)?1:-1];
typedef char units_offset128[(W2_OFFSETOF(struct GameState08087C5C,units)==128)?1:-1];
extern struct GameState08087C5C OriginalGameState;


/* Actual081443FC body is forward memcpy returning destination (verified source). */
extern void *memcpy(void *, const void *, u32);


/* Same pinned ROM callback table and verified standard Thumb veneers. */


/* Own ROM access proves row stride14 and byte member+2; no row count guessed. */
extern const u8 ThresholdRows08087C5C[][14];
typedef char threshold_row_size14[(sizeof(ThresholdRows08087C5C[0])==14)?1:-1];


/* Same fixed-ROM table view as adjacent08087B30; full32bit index retained. */
extern const u8 PortraitVariantRows08087C5C[][2];
typedef char portrait_row_size2[(sizeof(PortraitVariantRows08087C5C[0])==2)?1:-1];


extern const u8 data_083B5A5C[];
extern u8 data_02003CB0[640];


/* Separate automatic objects preserve the original stack-local lifetimes. */



void CoreScene34_00087C5C(u32 unit_selector, s32 candidate_count,
                          const u8 *candidate_bytes, u8 *derived_bytes)
{
    struct UnitRecord08087C5C record_work;
    u8 property_slot;
    u8 unit_index;
    u16 *clear_field, *clear_lower;
    register u32 clear_zero asm("r2");
    u8 *callback_area;
    u32 threshold_word;
    u32 saved_record_byte;
    s32 index;
    u8 candidate_value;
    u32 property_index;
    u32 candidate_byte_offset;
    u32 destination_address;
    u8 display_table_value;

    unit_index = (u8)unit_selector;
    record_work = OriginalGameState.units[unit_index];
    threshold_word = 0;

    callback_area = record_work.callback_area;
    clear_lower = &record_work.clear_fields[0];
    clear_zero = 0;
    /* Same original five real stores as retained C16, before cursor r0. */
    asm ("" : "+r" (clear_zero));
    clear_field = &record_work.clear_fields[4];
    do {
        *clear_field-- = clear_zero;
    } while ((s32)clear_field >= (s32)clear_lower);

    UnitAreaInitializers[0](callback_area, 156U);
    saved_record_byte = record_work.field04;
    /* Preserve the actual full-word snapshot before its later byte view. */
    asm ("" : "+r" (saved_record_byte));
    if ((u8)UnitField01AboveOne(&record_work) != 0) {
        const u8 *threshold_row = ThresholdRows08087C5C[record_work.field04];
        threshold_word = threshold_row[2];
    }
    record_work.field04 = 1;
    record_work.field05 = record_work.field07;

    index = 0;
    if (index < candidate_count) {
        register struct UnitRecord08087C5C *selection_record asm("r8");
        register u32 second_page_offset asm("r10");
        u32 first_page_offset;
        u8 *property_out;
        selection_record = &record_work;
        /* Preserve the actual cached record address across this call loop. */
        asm ("" : "+r" (selection_record));
        second_page_offset = 0U - 8U * 640U;
        /* The actual second VRAM stream survives every helper in this loop. */
        asm ("" : "+r" (second_page_offset));
        first_page_offset = 0;
        property_out = &property_slot;
        do {
        if (index <= 7)
            destination_address = 0x06011000U + first_page_offset;
        else
            destination_address = 0x06015300U + second_page_offset;

        candidate_byte_offset = (u32)candidate_count - (u32)index;
        candidate_byte_offset = (u32)SignedModulo((s32)candidate_byte_offset,
                                                  candidate_count);
        candidate_value = (u8)(candidate_bytes[candidate_byte_offset] & 0x7fU);
        {
            register u8 selected_job asm("r0");
            if (candidate_value == threshold_word)
                selected_job = (u8)saved_record_byte;
            else
                selected_job = 1;
            /* Retain the actual QI byte result, not a promoted SI copy. */
            asm ("" : "+r" (selected_job));
            {
                register struct UnitRecord08087C5C *byte_store_record asm("r2") =
                    selection_record;
                /* Native r2 owns this actual address only at the byte store.
                 * It ends here, before r0 becomes the next helper argument. */
                asm ("" : : "r" (byte_store_record));
                byte_store_record->field04 = selected_job;
            }
        }

        ApplyUnitJob(&record_work, candidate_value);
        property_index = ReadUnitRecordPropertyAndSlot(&record_work,
                                                       property_out);
        *derived_bytes = *property_out;
        derived_bytes++;

        display_table_value = PortraitVariantRows08087C5C[property_index][0];
        BattleStateDependency_00005318(data_083B5A5C,
                                       data_02003CB0,
                                       display_table_value, 1U);

        BiosCpuSet(data_02003CB0, (void *)destination_address,
                   320U);
        second_page_offset += 640U;
        first_page_offset += 640U;
        ++index;
        } while (index < candidate_count);
    }
}
