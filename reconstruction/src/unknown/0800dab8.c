/* Fill one halfword pair through the definition object data buffer.
 * The empty operand retains the actual stack-source address before packing bytes. */
typedef unsigned char u8;
typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;
extern u8 *RetailCall_0800c614(void *object);
extern void RetailCall_0814186c(const void *source, void *destination, u32 control);
extern void RetailCall_0800c64c(void *object);

void CoreDependency29_0000DAB8(void *object, s16 first_index, u8 count,
    u8 low_value, u8 high_value)
{
    u16 fill_value;
    if (first_index <= 159) {
        u8 *destination = RetailCall_0800c614(object);
        register u16 *fill_destination asm("r2") = &fill_value;
        asm("" : "+r"(fill_destination));
        *fill_destination = ((u32)high_value << 8) | low_value;
        RetailCall_0814186c(&fill_value, destination + first_index * 2,
            0x01000000 | count);
        RetailCall_0800c64c(object);
    }
}
