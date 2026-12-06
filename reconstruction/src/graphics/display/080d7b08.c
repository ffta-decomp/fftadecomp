/* Original-range reconstruction: 080D7B08..080D82E0, 2008 bytes.
 * Task node/event/payload register inputs are preserved. The body explicitly
 * writes R0=0 at its shared return; the task dispatcher ignores that value.
 * Draft assisted by pinned vendor/m2c, then checked against original widths.
 * Palette counts are the observed 17-byte object; no invented guard/expanded
 * array is introduced. Initialized register constraints and small, identified
 * instruction islands retain measured native phases. Allocator roles remain
 * provisional until native validation. Original helper bodies are external.
 */
#include "ffta/types.h"
#ifndef NULL
#define NULL 0
#endif
struct TaskNode;
typedef struct { u8 flip_x,flip_y,format,transparent; u16 fill_tile,tile_base,tile_limit,pad0A; u8 *tile_dest,*map_dest; u8 x,y,width,height; } TileDescriptor;
typedef struct { u16 phase,unknown; const TileDescriptor *parameters; } TileEvent;
typedef struct { u8 *tile_dest,*map_dest; u16 tile_progress,tile_base,tile_limit,x,y,map_x,map_y; u8 flip_x,flip_y,format,transparent,x_begin,x_end,y_begin,y_end; u16 fill_tile; u16 *progress; u8 tile_scratch[0x800]; u16 map_scratch[0x400]; u8 ring; u8 pad1025[3]; const u8 *tile_source; u16 load_progress; u16 pad102E; u8 *bank0,*bank1; u16 delay; u16 pad103A; } TilePayload;
struct TransferContext;
extern struct TransferContext *RetailCall_080d3af8(void);
extern void RetailCall_08000a98(struct TransferContext*,const void*,void*,u32);
extern void RetailCall_08000adc(struct TransferContext*,const void*,void*,u32);
extern void RetailCall_08000b68(struct TransferContext*,u32,void*,u32);
extern u8 *RetailCall_0800a654(u32);
extern void RetailCall_0800a668(u8*);
extern u8 *RetailCall_08005b28(u32);
extern void RetailCall_08005b40(u8*);
extern const u8 *RetailCall_0801e6a8(void);
extern const u16 *RetailCall_0801ad1c(u32);
extern u32 RetailCall_0801e648(void);
extern u32 RetailCall_0801e658(void);
extern u32 RetailCall_0801e6e4(void);
extern void RetailCall_08141868(const void*,void*,u32);
extern void RetailCall_0814186c(const void*,void*,u32);
extern void RetailCall_0814224c(void*,u32,u32);
typedef void (*TileClearCallback)(void *,u32);
extern TileClearCallback const data_0836D4B8;
extern const u8 data_083954D8[]; extern const u8 data_08395500[];
extern const u8 data_08395528[]; extern const u8 data_0839552A[]; extern const u8 data_0839552C[];
u32 RemainingBand43_000D7B08(struct TaskNode*,TileEvent*,TilePayload*);

typedef char TilePayloadSizeCheck[(sizeof(TilePayload)==0x103C)?1:-1];

/* The original computes each map cell only at its actual write, after
 * the pixel helpers. This owns that two-byte ADD and its real flag write. */
static inline u32 LateMapCellIndex(u32 row_offset, u32 column)
{
    u32 index;
    asm volatile("add %0, %1, %2" : "=l"(index)
                 : "l"(row_offset), "l"(column) : "cc");
    return index;
}

/* This row-index calculation belongs to the second table access, not the
 * earlier row-limit lookup. Both source words are real initialized values. */
static inline u32 TileRowIndex(u32 row, u32 transform_offset)
{
    register u32 index asm("r0");
    asm volatile("add %0, %1, %2" : "=l"(index)
                 : "l"(row), "l"(transform_offset) : "cc");
    return index;
}

u32 RemainingBand43_000D7B08(struct TaskNode *arg0, TileEvent *arg1, TilePayload *arg2) {
    u8 fill_source[4] __attribute__((aligned(4)));
    u8 palette_counts[17];
    u16 fill_half;
    u32 sp20;
    u32 sp24;
    s32 sp28;
    s32 sp2C;
    u32 sp30;
    u8 *sp34;
    s32 sp38;
    s32 sp3C;
    u8 *sp40;
    u8 *sp44;
    u32 sp48;
    s32 sp4C;
    u8 *sp50;
    u8 *sp54;
    u32 sp58;
    u32 sp5C;
    u32 palette_work;
    u32 clear_pattern;
    u8 *sp64;
    s32 sp68;
    u16 *sp6C;
    u16 *sp70;
    u8 *sp74;
    s32 sp78;
    s32 sp7C;
    s32 sp80;
    s32 sp84;
    s32 sp88;
    s32 sp8C;
    u16 *sp90;
    TileDescriptor *temp_r2;
    s32 temp_r1_4;
    register s32 temp_r1_5 asm("r1");
    s32 first_row_coordinate;
    u32 current_format;
    u32 current_tile_limit;
    const u8 *x_step_table;
    register s32 palette_format asm("r0");
    s32 var_r3_3;
    u16 *temp_r1_13;
    u32 temp_r0_2;
    u16 temp_r0_5;
    u16 temp_r0_8;
    u16 temp_r1_2;
    u16 temp_r2_2;
    u16 temp_r2_3;
    u16 temp_r2_4;
    u16 temp_r3_4;
    u16 temp_r3_5;
    register u32 temp_r4_2 asm("r4");
    u32 var_r1_2;
    u16 var_r2;
    register u32 var_r4_2 asm("r4");
    register u32 var_r9 asm("r9");
    u32 temp_r1_6;
    u32 temp_r1_8;
    register u32 var_r2_4 asm("r2");
    register u32 var_r3 asm("r3");
    u32 var_r6;
    u32 var_r7_2;
    register u8 *temp_r1_10 asm("r1");
    register u8 *temp_r1_11 asm("r1");
    register u8 *var_r8 asm("r8");
    u8 temp_r0;
    u8 temp_r0_3;
    u8 temp_r0_4;
    u8 temp_r0_6;
    u8 temp_r0_7;
    u32 temp_r0_9;
    u8 temp_r1_12;
    u8 temp_r1_3;
    u8 temp_r1_7;
    u8 temp_r1_9;
    u8 temp_r4;
    register u32 x_selector_in asm("r1");
    u32 x_selector;
    u8 temp_r6;
    u8 temp_r6_2;
    u8 temp_r7;
    u8 var_r0_2;
    u8 var_r0_3;
    register u32 var_r3_2 asm("r3");
    u16 var_r4;
    register u32 var_r7 asm("r7");
    register u32 var_sl asm("r10");
    register u8 *var_r2_2 asm("r2");
    register u8 *var_r2_3 asm("r2");

    switch (arg1->phase) {                              /* irregular */
    case 0x0:
        temp_r2 = arg1->parameters;
        arg2->flip_x = temp_r2->flip_x;
        arg2->flip_y = temp_r2->flip_y;
        arg2->format = temp_r2->format;
        arg2->transparent = temp_r2->transparent;
        arg2->fill_tile = temp_r2->fill_tile;
        arg2->tile_base = temp_r2->tile_base;
        arg2->tile_limit = temp_r2->tile_limit;
        arg2->tile_dest = temp_r2->tile_dest;
        arg2->map_dest = temp_r2->map_dest;
        temp_r0_3 = temp_r2->x;
        arg2->x_begin = temp_r0_3;
        arg2->x_end = temp_r0_3 + temp_r2->width;
        temp_r0_4 = temp_r2->y;
        arg2->y_begin = temp_r0_4;
        arg2->y_end = temp_r0_4 + temp_r2->height;
        var_r1_2 = temp_r2->fill_tile;
        if (arg2->format == 1) {
            var_r1_2 |= var_r1_2 << 8;
        }
        *(u32 *)fill_source = var_r1_2 | (var_r1_2 << 0x10);
        RetailCall_08141868(fill_source, arg2->map_scratch, 0x01000200U);
        arg2->bank0 = RetailCall_0800a654(0x4000U);
        arg2->bank1 = RetailCall_08005b28(0x1000U);
        arg2->tile_source = RetailCall_0801e6a8();
        arg2->x = (u16) arg2->x_begin;
        arg2->y = (u16) arg2->y_begin;
        break;
    case 0x1:
        break;
    case 0x100:
        temp_r1_2 = arg2->load_progress;
        if ((u32) temp_r1_2 > 0x4FFFU) {
            arg1->phase = 0x101;
        } else {
            if ((u32) temp_r1_2 > 0x3FFFU) {
                RetailCall_08000adc(RetailCall_080d3af8(), &arg2->tile_source[arg2->load_progress], ({ u32 window_base = (u32)arg2->bank1; window_base -= 0x4000U; (u8 *)(window_base + arg2->load_progress); }), 0x200U);
            } else {
                RetailCall_08000adc(RetailCall_080d3af8(), &arg2->tile_source[arg2->load_progress], &arg2->bank0[arg2->load_progress], 0x200U);
            }
            arg2->load_progress += 0x800;
        }
        break;
    case 0x101:
        temp_r6 = arg2->format;
        if (temp_r6 == 1) {
            temp_r0 = arg2->transparent;
            if (temp_r0 != 0) {
                u32 clear_byte;
                /* Original CA4/CA6 capture two real working words before
                 * destructive byte replication; both feed the following ORs. */
                asm("mov %0, %2\n\tmov %1, %0"
                    : "=l"(clear_pattern), "=l"(clear_byte)
                    : "l"((u32)temp_r0) : "cc");
                clear_pattern |= clear_pattern << 8;
                clear_pattern |= clear_byte << 16;
                clear_pattern |= clear_byte << 24;
                RetailCall_08000b68(RetailCall_080d3af8(), clear_pattern, arg2->tile_dest, 0x10U);
                arg2->tile_progress = (u16) temp_r6;
            }
        }
        if (arg2->progress != NULL) {
            *arg2->progress = 0;
        }
        arg1->phase += 1;
        break;
    case 0x102:
        sp3C = 0;
        temp_r0_5 = arg2->delay;
        if (temp_r0_5 != 0) {
            arg2->delay = temp_r0_5 - 1;
        } else {
            data_0836D4B8(arg2->tile_scratch, 0x800U);
            temp_r3_4 = arg2->tile_progress;
            sp30 = (u32) temp_r3_4;
            sp34 = arg2->tile_scratch + (arg2->ring << 9);
            sp44 = (u8 *)arg2->map_scratch;
            sp40 = &arg2->tile_dest[temp_r3_4 << data_0839552A[arg2->format]];
            sp38 = 0;
            var_r7 = 0;
            asm("" : "+l"(var_r7));
            sp20 = 0;
            temp_r3_5 = arg2->y;
            sp24 = (u32) temp_r3_5;
            sp28 = 0;
            sp2C = (s32) arg2->map_y;
            if ((u32) temp_r3_5 >= (u32) arg2->y_end) {

            } else {
loop_36:
                temp_r2_2 = arg2->x;
                sp20 = (u32) temp_r2_2;
                sp28 = (s32) arg2->map_x;
                temp_r0_6 = arg2->x_begin;
                arg2->x = (u16) temp_r0_6;
                arg2->map_x = (u16) temp_r0_6;
                temp_r1_3 = arg2->x_end;
                if ((u32) temp_r2_2 >= (u32) temp_r1_3) {
                    sp20 = (u32) temp_r0_6;
                    sp28 = 0;
                    if ((u32) temp_r0_6 >= (u32) temp_r1_3) {
                        goto block_116;
                    }
                }
                x_selector_in = arg2->flip_x;
                sp90 = &fill_half;
                sp80 = sp2C << 5;
tile_chunk_loop:
                sp48 = sp20;
                sp4C = (s32) arg2->format;
                x_selector = x_selector_in;
                temp_r4 = arg2->flip_y;
                var_r8 = sp34;
                asm("" : : "r"(var_r8));
                sp50 = arg2->bank0;
                sp54 = arg2->bank1;
                sp58 = (u32) arg2->transparent;
                sp5C = 0;
                palette_work = 0;
                sp64 = sp34;
                {
                    register u8 *histogram_out asm("r0");
                    register u32 histogram_bytes asm("r1");
                    register TileClearCallback clear_callback asm("r2");
                    clear_callback = data_0836D4B8;
                    asm volatile("add %0, sp, #4" : "=l"(histogram_out));
                    histogram_bytes = sizeof(palette_counts);
                    /* The actual clear writes this real 17-byte stack object.
                     * Its normal call clobbers and output are fully declared. */
                    asm volatile("bl _call_via_r2"
                        : "+r"(histogram_out), "+r"(histogram_bytes),
                          "+r"(clear_callback),
                          "=m"(*(u32 *)&palette_counts[0]),
                          "=m"(*(u32 *)&palette_counts[4]),
                          "=m"(*(u32 *)&palette_counts[8]),
                          "=m"(*(u32 *)&palette_counts[12])
                        : : "r3", "r12", "lr", "cc", "memory");
                }
                if (sp4C == 0) {
                    *sp90 = (s16) sp4C;
                    {
                        register const u16 *fill_input asm("r0");
                        register u8 *fill_output asm("r1");
                        register u32 fill_control asm("r2");
                        /* Native DB4/DB6/DB8 prepares these real ABI inputs. */
                        fill_input = sp90;
                        fill_output = sp34;
                        asm("" : "+r"(fill_input), "+r"(fill_output));
                        fill_control = 0x01000010U;
                        asm("" : "+r"(fill_control));
                        RetailCall_0814186c(fill_input, fill_output, fill_control);
                    }
                } else {
                    *sp90 = (s16) ((sp58 << 8) | sp58);
                    {
                        register const u16 *fill_input asm("r0");
                        register u8 *fill_output asm("r1");
                        register u32 fill_control asm("r2");
                        /* Native DE6/DE8/DEA uses the same preparation order. */
                        fill_input = sp90;
                        fill_output = sp34;
                        asm("" : "+r"(fill_input), "+r"(fill_output));
                        fill_control = 0x01000020U;
                        asm("" : "+r"(fill_control));
                        RetailCall_0814186c(fill_input, fill_output, fill_control);
                    }
                }
                sp68 = (s32) (u16) RetailCall_0801e6e4();
                sp6C = RetailCall_0801ad1c(0U);
                sp70 = RetailCall_0801ad1c(1U);
                var_r2 = 0;
                var_sl = data_083954D8[temp_r4 * 8];
                asm("" : : "r"(var_sl));
                first_row_coordinate = sp24 + var_sl;
                temp_r1_4 = temp_r4 * 8;
                sp88 = temp_r1_4;
                sp7C = var_r7 + 1;
                sp78 = sp28 + 1;
                if (first_row_coordinate > 0x3F) {

                } else {
                    sp84 = x_selector * 8;
render_row:
                    var_r9 = 0;
                    asm("" : : "r"(var_r9));
                    sp8C = var_r2 + 1;
                    {
                        u32 row_table_index;
                        register const u8 *row_table asm("r4");
                        row_table_index = TileRowIndex(var_r2, sp88);
                        row_table = data_08395500;
                        asm("" : "+r"(row_table));
                        sp74 = (u8 *)(row_table_index + (u32)row_table);
                    }
render_pixel:
                    {
                        register u32 column_sample asm("r0");
                        register u32 x_origin asm("r2");
                        column_sample = data_083954D8[({ register u32 pixel_table_index asm("r1") = sp84; /* Actual per-read index; do not cache across pixel calls. */ asm volatile("add %0, %1" : "+l"(pixel_table_index) : "r"(var_r9) : "cc"); pixel_table_index; })];
                        x_origin = sp48;
                        /* Native E4E adds the real sampled column to X. */
                        asm volatile("add %0, %1, %2" : "=l"(temp_r1_5)
                            : "l"(x_origin), "l"(column_sample) : "cc");
                    }
                    if (temp_r1_5 > 0x3F) {
                        u32 clipped_pixels_high;
                        register u32 remaining_pixels asm("r0");
                        register u32 current_pixel asm("r3");
                        remaining_pixels = 7;
                        /* Native E56/E58 captures the live high ordinal and
                         * subtracts it from the real seven-pixel remainder. */
                        asm("mov %0, %2\n\tsub %1, %1, %0"
                            : "=&l"(current_pixel), "+l"(remaining_pixels)
                            : "r"(var_r9) : "cc");
                        clipped_pixels_high = remaining_pixels << 24;
                        var_r0_2 = clipped_pixels_high >> 24;
                        if (sp4C == 0) {
                            var_r0_2 = clipped_pixels_high >> 25;
                        }
                        var_r8 = &var_r8[(u8) (var_r0_2 + 1)];
                        goto render_pixels_done;
                    } else {
                        register u32 tile_index_high asm("r0");
                        var_r6 = 0;
                        var_r7_2 = 0;
                        tile_index_high = (((sp24 + var_sl) << 6) + temp_r1_5) << 16;
                        /* Native E8A projects the computed index into R4. */
                        asm("lsr %0, %1, #16" : "=l"(temp_r4_2)
                            : "l"(tile_index_high) : "cc");
                        if ((RetailCall_0801e648() << 0x18) != 0) {
                            temp_r2_3 = sp6C[temp_r4_2];
                            if (temp_r2_3 != sp68) {
                                register u32 tile_mask asm("r0");
                                register u32 tile_word asm("r1");
                                u32 tile_row_bytes;
                                u8 *tile_row_data;
                                register u32 tile_bank_limit asm("r2");
                                u32 tile_column_index;
                                register const u8 *column_table asm("r3");
                                register u32 column_low_bit asm("r0");
                                /* Native EA6/EA8 keep both real working words.
                                 * The first copy precedes the second input use. */
                                tile_word = 0x3FFU;
                                asm("mov %0, %1\n\tmov %1, %2"
                                    : "=&l"(tile_mask), "+l"(tile_word)
                                    : "l"((u32)temp_r2_3) : "cc");
                                asm("and %0, %1" : "+l"(tile_word)
                                    : "l"(tile_mask) : "cc");
                                sp5C = temp_r2_3 >> 0xC;
                                /* The native comparison consumes a 512 word,
                                 * rather than a folded comparison with 511. */
                                tile_bank_limit = 0x200U;
                                asm("" : "+l"(tile_bank_limit));
                                if (tile_word >= tile_bank_limit) {
                                    register u32 bank_bias asm("r3");
                                    register u32 tile_byte_offset asm("r0");
                                    register u8 *selected_bank asm("r1");
                                    bank_bias = 0xFFFFFE00U;
                                    asm("add %0, %1, %2" : "=l"(tile_byte_offset)
                                        : "l"(tile_word), "l"(bank_bias) : "cc");
                                    tile_byte_offset <<= 5;
                                    selected_bank = sp54;
                                    asm("add %0, %1, %2" : "=l"(var_r2_2)
                                        : "l"(selected_bank), "l"(tile_byte_offset)
                                        : "cc");
                                } else {
                                    register u32 tile_byte_offset asm("r0");
                                    register u8 *selected_bank asm("r3");
                                    tile_byte_offset = tile_word << 5;
                                    selected_bank = sp50;
                                    asm("add %0, %1, %2" : "=l"(var_r2_2)
                                        : "l"(selected_bank), "l"(tile_byte_offset)
                                        : "cc");
                                }
                                tile_row_bytes = (u32)*sp74 * 4;
                                /* Native ED8 advances the real selected bank
                                 * pointer into the sampled row. */
                                asm("add %0, %0, %1" : "+l"(var_r2_2)
                                    : "l"(tile_row_bytes) : "cc");
                                tile_column_index = sp84;
                                asm volatile("add %0, %1" : "+l"(tile_column_index)
                                    : "r"(var_r9) : "cc");
                                column_table = data_08395500;
                                asm("" : "+r"(column_table));
                                temp_r1_7 = *(const u8 *)(tile_column_index + (u32)column_table);
                                var_r6 = var_r2_2[temp_r1_7 >> 1];
                                column_low_bit = 1;
                                asm("and %0, %1" : "+l"(column_low_bit)
                                    : "l"((u32)temp_r1_7) : "cc");
                                if (column_low_bit != 0) {
                                    var_r6 >>= 4;
                                } else {
                                    var_r6 &= 0xF;
                                }
                            }
                        }
                        if ((RetailCall_0801e658() << 0x18) != 0) {
                            if (var_r6 == 0) {
                                register u32 second_map_address asm("r0");
                                register const u16 *second_map_base asm("r4");
                                register s32 second_empty_tile asm("r0");
                                second_map_address = temp_r4_2 << 1;
                                second_map_base = sp70;
                                /* Native F12 forms the actual second map address. */
                                asm("add %0, %0, %1" : "+l"(second_map_address)
                                    : "l"((u32)second_map_base) : "cc");
                                temp_r2_4 = *(const u16 *)second_map_address;
                                second_empty_tile = sp68;
                                asm("" : "+r"(second_empty_tile));
                                if (temp_r2_4 != second_empty_tile) {
                                    u32 second_row_bytes;
                                    u8 *second_row_data;
                                    register u32 second_bank_limit asm("r2");
                                    u32 second_column_index;
                                    register const u8 *second_column_table asm("r4");
                                    register u32 second_column_low_bit asm("r0");
                                    register u32 second_tile_mask asm("r0");
                                    register u32 second_tile_word asm("r1");
                                    /* Native F1E/F20 repeats the real mask and
                                     * tile working-word captures. */
                                    second_tile_word = 0x3FFU;
                                    asm("mov %0, %1\n\tmov %1, %2"
                                        : "=&l"(second_tile_mask), "+l"(second_tile_word)
                                        : "l"((u32)temp_r2_4) : "cc");
                                    asm("and %0, %1" : "+l"(second_tile_word)
                                        : "l"(second_tile_mask) : "cc");
                                    palette_work = temp_r2_4 >> 0xC;
                                    second_bank_limit = 0x200U;
                                    asm("" : "+l"(second_bank_limit));
                                    if (second_tile_word >= second_bank_limit) {
                                        register u32 bank_bias asm("r3");
                                        register u32 tile_byte_offset asm("r0");
                                        register u8 *selected_bank asm("r4");
                                        bank_bias = 0xFFFFFE00U;
                                        asm("add %0, %1, %2" : "=l"(tile_byte_offset)
                                            : "l"(second_tile_word), "l"(bank_bias) : "cc");
                                        tile_byte_offset <<= 5;
                                        selected_bank = sp54;
                                        asm("add %0, %1, %2" : "=l"(var_r2_3)
                                            : "l"(selected_bank), "l"(tile_byte_offset)
                                            : "cc");
                                    } else {
                                        register u32 tile_byte_offset asm("r0");
                                        register u8 *selected_bank asm("r1");
                                        tile_byte_offset = second_tile_word << 5;
                                        selected_bank = sp50;
                                        asm("add %0, %1, %2" : "=l"(var_r2_3)
                                            : "l"(selected_bank), "l"(tile_byte_offset)
                                            : "cc");
                                    }
                                    second_row_bytes = (u32)*sp74 * 4;
                                    asm("add %0, %0, %1" : "+l"(var_r2_3)
                                        : "l"(second_row_bytes) : "cc");
                                    second_column_index = sp84;
                                    asm volatile("add %0, %1" : "+l"(second_column_index)
                                        : "r"(var_r9) : "cc");
                                    second_column_table = data_08395500;
                                    asm("" : "+r"(second_column_table));
                                    temp_r1_9 = *(const u8 *)(second_column_index + (u32)second_column_table);
                                    var_r7_2 = var_r2_3[temp_r1_9 >> 1];
                                    second_column_low_bit = 1;
                                    asm("and %0, %1" : "+l"(second_column_low_bit)
                                        : "l"((u32)temp_r1_9) : "cc");
                                    if (second_column_low_bit != 0) {
                                        var_r7_2 >>= 4;
                                    } else {
                                        var_r7_2 &= 0xF;
                                    }
                                }
                                goto block_68;
                            }
                            goto block_71;
                        }
block_68:
                        if (var_r6 != 0)
                            goto block_71;
                        if (var_r7_2 != 0)
                            goto select_second_color;
                        var_r2_4 = 0;
                        var_r3 = 0x10;
                        goto color_selected;
block_71:
                        {
                            register u32 first_hist_palette asm("r0");
                            var_r2_4 = var_r6;
                            asm volatile("add %0, sp, #4" : "=l"(temp_r1_11));
                            first_hist_palette = sp5C;
                            asm("add %0, %0, %1" : "+l"(temp_r1_11)
                                : "l"(first_hist_palette) : "cc");
                            *temp_r1_11 += 1;
                            var_r3 = sp5C;
                            goto color_selected;
                        }
select_second_color:
                        {
                            register u32 second_hist_palette asm("r3");
                            var_r2_4 = var_r7_2;
                            asm volatile("add %0, sp, #4" : "=l"(temp_r1_10));
                            second_hist_palette = palette_work;
                            asm("add %0, %0, %1" : "+l"(temp_r1_10)
                                : "l"(second_hist_palette) : "cc");
                            *temp_r1_10 += 1;
                            var_r3 = palette_work;
                        }
color_selected:
                        /* Native merge carries the real pixel and palette words. */
                        asm("" : "+r"(var_r2_4), "+r"(var_r3));
                        if (sp4C == 0) {
                            if (1 & var_r9) {
                                register u32 high_nibble asm("r1");
                                register u8 *pixel_byte asm("r2");
                                register u32 old_pixel asm("r0");
                                register u32 pixel_advance asm("r3");
                                high_nibble = var_r2_4 * 0x10;
                                pixel_byte = var_r8;
                                /* One actual read of the captured byte address. */
                                asm("ldrb %0, [%1]" : "=l"(old_pixel)
                                    : "l"(pixel_byte), "m"(*pixel_byte));
                                asm("orr %0, %1" : "+l"(high_nibble)
                                    : "l"(old_pixel) : "cc");
                                *pixel_byte = (u8)high_nibble;
                                pixel_advance = 1;
                                /* High-register ADD preserves the flags. */
                                asm("add %0, %1" : "+r"(var_r8)
                                    : "l"(pixel_advance));
                            } else {
                                register u8 *even_pixel_pointer asm("r4");
                                asm("mov %0, %1" : "=l"(even_pixel_pointer)
                                    : "r"(var_r8));
                                *even_pixel_pointer = (u8)var_r2_4;
                            }
                        } else {
                            register u32 palette_mask asm("r0");
                            register u32 packed_pixel asm("r0");
                            register u8 *eight_pixel_pointer asm("r1");
                            register u32 byte_advance asm("r2");
                            if (var_r2_4 == 0) {
                                var_r2_4 = sp58;
                            }
                            palette_mask = 0xF;
                            asm("and %0, %1" : "+l"(var_r3)
                                : "l"(palette_mask) : "cc");
                            packed_pixel = var_r3 << 4;
                            asm("orr %0, %1" : "+l"(packed_pixel)
                                : "l"(var_r2_4) : "cc");
                            asm("mov %0, %1" : "=l"(eight_pixel_pointer)
                                : "r"(var_r8));
                            *eight_pixel_pointer = (u8)packed_pixel;
                            byte_advance = 1;
                            asm("add %0, %1" : "+r"(var_r8)
                                : "l"(byte_advance));
                        }
                        temp_r0_8 = var_r9 + 1;
                        var_r9 = temp_r0_8;
                        asm("" : : "r"(var_r9));
                    }
                    if ((u32) temp_r0_8 <= 7U)
                        goto render_pixel;
render_pixels_done:
                    {
                        register u32 next_row_word asm("r3");
                        register u32 next_row_high asm("r0");
                        next_row_word = sp8C;
                        /* Native FF6 narrows the saved next-row word here. */
                        asm("lsl %0, %1, #16" : "=l"(next_row_high)
                            : "l"(next_row_word) : "cc");
                        var_r2 = next_row_high >> 16;
                    }
                    if ((u32) var_r2 > 7U)
                        goto render_rows_done;
                    var_sl = data_083954D8[({
                        register u32 row_transform asm("r4") = sp88;
                        register u32 row_limit_index asm("r1");
                        asm("add %0, %1, %2" : "=l"(row_limit_index)
                            : "l"((u32)var_r2), "l"(row_transform) : "cc");
                        row_limit_index;
                    })];
                    asm("" : : "r"(var_sl));
                    if ((s32) (sp24 + var_sl) <= 0x3F)
                        goto render_row;
render_rows_done:
                    ;
                }
                var_r3_2 = 0xFF;
                palette_format = sp4C;
                asm("" : "+r"(var_r3_2), "+r"(palette_format));
                if (palette_format == 0) {
                    register const u8 *selection_histogram asm("r2");
                    var_r4 = 0;
                    current_format = arg2->format;
                    current_tile_limit = arg2->tile_limit;
                    {
                        register const u8 *x_step_input asm("r1") = data_0839552C;
                        asm("" : "+r"(x_step_input));
                        x_step_table = x_step_input;
                    }
                    /* Original 8026 captures the same SP4 object once for
                     * this no-call selection loop, not across earlier helpers. */
                    asm volatile("add %0, sp, #4" : "=l"(selection_histogram));
                    do {
                        register u32 histogram_current asm("r0") =
                            (u32)selection_histogram + var_r4;
                        register u32 histogram_selected asm("r1") =
                            (u32)selection_histogram + var_r3_2;
                        /* Native 802C/802E reads both physical bytes. The
                         * initial selected offset is 255, outside the real
                         * 17B cleared histogram; retain that original read
                         * without inventing an expanded C object or guard.
                         * Both inputs are actual addresses and both outputs
                         * are defined by the two original zero-extending loads. */
                        asm volatile("ldrb %0, [%0]\n\tldrb %1, [%1]"
                            : "+l"(histogram_current), "+l"(histogram_selected)
                            : "X"(*(const u8 *)histogram_current),
                              "X"(*(const u8 *)histogram_selected));
                        if (histogram_current > histogram_selected) {
                            register u32 selected_index_high asm("r0");
                            selected_index_high = (u32)var_r4 << 24;
                            /* Native 8036 defines the narrowed candidate. */
                            asm("lsr %0, %1, #24" : "=l"(var_r3_2)
                                : "l"(selected_index_high) : "cc");
                        }
                        var_r4 = (u16) (var_r4 + 1);
                    } while ((u32) var_r4 <= 0xFU);
                } else {
                    var_r4_2 = 0;
                    var_r0_3 = *sp64;
                    current_format = arg2->format;
                    current_tile_limit = arg2->tile_limit;
                    {
                        register const u8 *x_step_input asm("r1") = data_0839552C;
                        asm("" : "+r"(x_step_input));
                        x_step_table = x_step_input;
                    }
                    goto palette_scan_test;
palette_scan_next:
                    {
                        register u32 scan_index_high asm("r0");
                        /* Actual 8060..8064 preserves the real u16 ordinal. */
                        asm("add %1, %0, #1\n\tlsl %1, %1, #16\n\tlsr %0, %1, #16"
                            : "+l"(var_r4_2), "=&l"(scan_index_high) : : "cc");
                    }
                    if ((u32) var_r4_2 > 0x3FU)
                        goto palette_scan_done;
                    var_r0_3 = sp64[var_r4_2];
palette_scan_test:
                    if (var_r0_3 == sp58)
                        goto palette_scan_next;
palette_scan_done:
                    if (var_r4_2 == 0x40) {
                        var_r3_2 = 0xFE;
                    }
                }
                /* The original projects the completed working palette word
                 * to a byte at this join, after either selection path. */
                {
                    register u32 completed_palette_high asm("r0");
                    /* Native 807C retains the word until this actual projection. */
                    asm("lsl %0, %1, #24" : "=l"(completed_palette_high)
                        : "l"(var_r3_2) : "cc");
                    temp_r1_12 = completed_palette_high >> 24;
                }
                if (sp30 < current_tile_limit) {
                    var_r3_3 = 0;
                    if (current_format == 0) {
                        if (temp_r1_12 == 0xFF) {
                            arg2->map_scratch[LateMapCellIndex(sp80, sp28)] = arg2->fill_tile;
                            goto block_106;
                        }
                        arg2->map_scratch[LateMapCellIndex(sp80, sp28)] = ({ register u32 map_tile_word asm("r0") = arg2->tile_base; register u32 map_palette_word asm("r1") = temp_r1_12; asm("add %0, %2, %0\n\tlsl %1, %1, #12\n\torr %0, %1" : "+l"(map_tile_word), "+l"(map_palette_word) : "l"(sp30) : "cc"); map_tile_word; });
                        goto block_107;
                    }
                    if ((arg2->transparent != 0) && (temp_r1_12 == 0xFE)) {
                        sp44[LateMapCellIndex(sp80, sp28)] = (u8) arg2->tile_base;
                    } else {
                        sp44[LateMapCellIndex(sp80, sp28)] = (u8) (*(u8 *)&arg2->tile_base) + sp30;
                        var_r3_3 = 1;
                    }
block_106:
                    if (var_r3_3 != 0) {
block_107:
                        sp34 = &sp34[data_08395528[arg2->format]];
                        sp30 = (u32) (u16) (sp30 + 1);
                        sp38 = (s32) (u8) (sp38 + 1);
                    }
                } else if (current_format == 0) {
                    arg2->map_scratch[LateMapCellIndex(sp80, sp28)] = arg2->fill_tile;
                } else {
                    sp44[LateMapCellIndex(sp80, sp28)] = (u8) arg2->fill_tile;
                }
                {
                    u32 completed_count = sp7C;
                    /* Original 8154 narrows the saved count at this phase.
                     * The value and flags are produced by the real shift. */
                    register u32 completed_count_high asm("r0");
                    asm volatile("lsl %0, %2, #24\n\tlsr %1, %0, #24"
                        : "=l"(completed_count_high), "=l"(var_r7)
                        : "l"(completed_count) : "cc");
                }
                x_selector_in = arg2->flip_x;
                {
                    register u32 x_step_address asm("r0");
                    register const u8 *x_step_base asm("r2") = x_step_table;
                    asm("add %0, %1, %2" : "=l"(x_step_address)
                        : "l"(x_selector_in), "l"(x_step_base) : "cc");
                    {
                        register u32 x_step_byte asm("r0") = *(const u8 *)x_step_address;
                        register u32 saved_x asm("r3") = sp20;
                        asm("add %0, %1, %0" : "+l"(x_step_byte) : "l"(saved_x) : "cc");
                        sp20 = (u32)(u16)x_step_byte;
                    }
                }
                {
                    register u32 next_map_column asm("r4") = sp78;
                    /* Original 816C narrows this independently saved word. */
                    register u32 next_map_column_high asm("r0");
                    asm volatile("lsl %0, %1, #16"
                        : "=l"(next_map_column_high) : "l"(next_map_column) : "cc");
                    sp28 = next_map_column_high >> 16;
                }
                if (var_r7 == 8) {
                    sp3C = 1;
                    goto tile_chunk_done;
                }
                if (sp20 < (u32) arg2->x_end)
                    goto tile_chunk_loop;
tile_chunk_done:
                if (sp20 >= (u32) arg2->x_end) {
block_116:
                    sp20 = (u32) arg2->x_begin;
                    sp28 = 0;
                    arg2->map_x = 0;
                    {
                        register u32 y_step_byte asm("r0") = data_0839552C[arg2->flip_y];
                        asm("add %0, %1, %0" : "+l"(y_step_byte)
                            : "l"(sp24) : "cc");
                        sp24 = (u32)(u16)y_step_byte;
                    }
                    sp2C = (s32) (u16) (sp2C + 1);
                    if (sp30 < (u32) arg2->tile_limit) {
                        temp_r1_13 = arg2->progress;
                        if (temp_r1_13 != NULL) {
                            *temp_r1_13 += 1;
                        }
                    }
                }
                if ((sp3C == 0) && (sp24 < (u32) arg2->y_end)) {
                    goto loop_36;
                }
            }
            if ((sp38 != 0) && ((s32) (sp30 - 8) < (s32) arg2->tile_limit)) {
                RetailCall_08000a98(RetailCall_080d3af8(), arg2->tile_scratch + (arg2->ring << 9), sp40, (u32) ((sp38 << data_0839552A[arg2->format]) << 0xF) >> 0x10);
                temp_r0_9 = arg2->ring + 1;
                arg2->ring = temp_r0_9;
                if ((u8) temp_r0_9 > 3U) {
                    arg2->ring = 0;
                }
                arg2->delay = 1;
            }
            if (sp3C != 0) {
                arg2->x = sp20;
                arg2->y = sp24;
                arg2->map_x = sp28;
                arg2->map_y = sp2C;
                arg2->tile_progress = sp30;
            } else {
                arg1->phase += 1;
            }
        }
        break;
    case 0x103:
        RetailCall_08000a98(RetailCall_080d3af8(), arg2->map_scratch, arg2->map_dest, 0x400U);
        arg2->delay = 4;
        arg1->phase += 1;
        break;
    case 0x104:
        temp_r0_2 = arg2->delay - 1;
        arg2->delay = temp_r0_2;
        if ((temp_r0_2 << 0x10) == 0) {
            RetailCall_0800a668(arg2->bank0);
            RetailCall_08005b40(arg2->bank1);
            arg1->phase = 2;
        }
        break;
    }
    return 0U;
}
