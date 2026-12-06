typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;

typedef struct ScanlineTask ScanlineTask;

struct RowContext {
    u8 reserved0[336];
    volatile s32 leading_rows;
    u8 reserved340[132];
    ScanlineTask *transfer;
};

extern volatile u8 *RetailCall_080d9b08(ScanlineTask *transfer);
extern void RetailCall_080d9b98(ScanlineTask *transfer);
extern const volatile u8 ScanlinePairSourceBytes[] __asm__("data_083992B8");



void RemainingBand43_000ED308(struct RowContext *scene)
{
    volatile u8 *row = RetailCall_080d9b08(scene->transfer);
    u8 scanline = 0;
    u32 index;
    s32 leading;
    u8 value;

    while (scanline < scene->leading_rows) {
        (void)row[0];
        row[0] = 0;
        (void)row[1];
        row[1] = 16;
        ++scanline;
        row += 2;
    }

    {
        register u32 initial_index __asm__("r5") = 0;
        __asm__ volatile("" : "+r"(initial_index));
        index = initial_index;
    }
    leading = scene->leading_rows;
    if (leading < 0)
        index = (u8)(0u - (u32)leading);
    if (index <= 30) {
        register const volatile u8 *even __asm__("r6") =
            ScanlinePairSourceBytes;
        register const volatile u8 *odd __asm__("r12");

        __asm__ volatile("" : "+r"(even));
        odd = even + 1;
        __asm__ volatile("" : "+r"(odd));
        do {
            value = even[2 * index];
            (void)row[0];
            row[0] = value;
            value = odd[2 * index];
            (void)row[1];
            row[1] = value;
            index = (u8)(index + 1);
            ++scanline;
            row += 2;
            if (scanline > 159)
                goto commit;
        } while (index <= 30);
    }

    while (scanline <= 159) {
        (void)row[0];
        row[0] = 16;
        (void)row[1];
        row[1] = 16;
        ++scanline;
        row += 2;
    }

commit:
    RetailCall_080d9b98(scene->transfer);
}
