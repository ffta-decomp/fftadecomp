typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

/* These are the original direct-call targets.  Their bodies remain existing
 * engine/menu interfaces; this method only preserves the arguments and order. */
u32 RetailCall_080c8d14(u32 selection, void *rows);
void RetailCall_080cb9e0(void *source, u32 selected_byte);
void RetailCall_0814186c(const void *source, void *destination, u32 count);
u32 RetailCall_080cba14(u8 selected_byte);
void RetailCall_0802ab64(void *record_rows, u32 computed_index, u32 halfword_value,
                         u32 scale_byte, u32 constant_four, u32 callback_byte,
                         u32 packed_low_six);
u32 RetailCall_0806f5fc(void *record_rows, u32 first_byte, u32 second_byte);

typedef struct { u8 bytes_00[8]; u8 control; u8 bytes_09[23]; } MenuTableRecord;
extern const MenuTableRecord data_0851D180[];
/* Layout reference: shubshub/fftadecomp ba4956759124c4504c321204a19d0050a76bead9,
 * Parked/0806F994/0806F994.c. Local adaptation retains original callback CFG. */
typedef struct { u16 id; u16 kind; u8 sources[4]; } GrantedAbility;
typedef struct { u16 count; u16 field_02; GrantedAbility entries[3]; } GrantedAbilities;
typedef struct { u32 fields_00[4]; u8 *tile_data; } MenuGraphicsSource;
extern MenuGraphicsSource data_030008B0;

void CoreRegion_0006F994(u8 *record)
{
    GrantedAbilities abilities;
    u16 icon_tiles[128];
    u8 iteration_count;
    u8 scale_byte = record[26];
    const MenuTableRecord *table = data_0851D180;
    u32 table_index = *(u16 *)(record + 6);
    u8 table_control = table[table_index].control;
    u8 iteration;
    u32 scaled_width;
    void *row_source;
    u32 index_base;
    u8 *record_rows;

    if (table_control == 27) {
        record_rows = record + 52;
    } else {
        iteration_count = (u8)RetailCall_080c8d14(table_index,
                                                  (void *)&abilities);
        iteration = 0;
        record_rows = record + 52;
        if (iteration < iteration_count) {
            scaled_width = (u32)scale_byte << 3;
            row_source = icon_tiles;
            index_base = scaled_width - scale_byte + 1u;
            do {
            u32 packed;
            register u32 low_six asm("r8");
            u32 low_six_test;
            u32 iteration_stride;
            u32 upper_two;
            u32 halfword_value;
            u32 selected_byte;
            u8 *selected_base;
            u32 callback_byte;
            u32 computed_index;
            u8 updated;
            u8 *row_cell;
            u32 observed;

            /* Mixed: retain the original four address instructions. This
             * computes the real tick-cell pointer, not an empty constraint. */
            asm("mov r0,%1\n\tadd r0,#2\n\tmov r1,%2\n\tadd %0,r0,r1"
                : "=l"(row_cell) : "r"(record), "r"((u32)iteration)
                : "r0", "r1", "cc");
            packed = *row_cell;
            /* Mixed: native low-six result has two real simultaneous
             * carriers: a saved call argument and the immediate branch test.
             * The five instructions compute both; R2 and flags are clobbered. */
            asm("mov r2,#63\n\tmov %0,r2\n\tmov %1,%0\n\tand %1,%2\n\tmov %0,%1"
                : "=&h"(low_six), "=&l"(low_six_test)
                : "l"(packed) : "r2", "cc");
            iteration_stride = (u32)iteration << 3;

            if (low_six_test == 0) {
                upper_two = packed >> 6;
                halfword_value = (u16)(*(u16 *)(record + 80) +
                                       scaled_width +
                                       iteration_stride);
                selected_byte = abilities.entries[iteration].sources[upper_two];

                RetailCall_080cb9e0(row_source,
                                     selected_byte);

                /* Reload the source-global pointer after the callback, as the
                 * original materializes this field inside each loop body. */
                {
                    MenuGraphicsSource *graphics = &data_030008B0;
                    u32 tile_byte_offset = halfword_value << 5;
                    selected_base = graphics->tile_data;
                    RetailCall_0814186c(row_source,
                                         (void *)(selected_base + tile_byte_offset),
                                         128u);
                }

                selected_byte = abilities.entries[iteration].sources[upper_two];
                callback_byte = (u8)RetailCall_080cba14(selected_byte);
                computed_index = (u16)(index_base +
                                       ((u32)iteration *
                                        ((u32)scale_byte << 2)));

                RetailCall_0802ab64(record_rows, computed_index,
                                     halfword_value, scale_byte, 4u,
                                     callback_byte, low_six);
            }

            {
                u8 clear_value;
                u8 *kind_base;
                updated = (u8)(*row_cell + 1u);
                clear_value = 0;
                *row_cell = updated;
                /* Mixed: retain the original post-STRB byte read. */
                asm("ldrb %0,[%1]" : "=l"(observed)
                    : "l"(row_cell), "m"(*row_cell));
                kind_base = (u8 *)&abilities + iteration_stride;
                if ((observed >> 6) == *(u16 *)(kind_base + 6)) {
                    *row_cell = clear_value;
                }
            }
            iteration = (u8)(iteration + 1u);
            } while (iteration < iteration_count);
        }
    }

    RetailCall_0806f5fc(record_rows, record[26], record[27]);
}
