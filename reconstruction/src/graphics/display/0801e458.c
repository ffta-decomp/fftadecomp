typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed short s16;

struct DisplayChannel {
    u8 reserved[12];
    u8 width_units;
    u8 height_units;
    u8 reserved14[2];
    u32 first_surface;
    u32 second_surface;
};

struct DisplayChannelTable {
    struct DisplayChannel *channel[4];
};

extern void RetailCall_081443fc(void *destination, const void *source, u32 size);
extern u32 RetailCall_08003a74(u32 surface);
extern u32 RetailCall_08003a80(u32 surface);
extern void RetailCall_080034b8(u16 flags, u8 channel);
extern void RetailCall_08003508(s16 x, u8 channel);
extern void RetailCall_08003558(s16 y, u8 channel);

extern const u16 DisplayLayoutFlags[] __asm__("data_08149914");
extern const u16 DisplayFormatFlags[] __asm__("data_0814991C");
extern const struct DisplayChannelTable DisplayChannelPointers __asm__("data_08149924");
extern const u16 DisplayWidthHalfwords[] __asm__("data_0836DA94");
extern const u16 DisplayHeightHalfwords[] __asm__("data_0836DA9C");


void CoreFrontier_0001E458(u8 channel, u8 layout, u8 format, u16 x, u16 y,
                          u32 first_surface, u32 second_surface)
{
    u16 layout_flags[4];
    u16 format_flags[4];
    struct DisplayChannelTable channels;
    struct DisplayChannel *record;
    u32 second_flags;
    u32 first_flags;
    u32 flags;

    RetailCall_081443fc(layout_flags, DisplayLayoutFlags, sizeof(layout_flags));
    RetailCall_081443fc(format_flags, DisplayFormatFlags, sizeof(format_flags));
    channels = DisplayChannelPointers;

    second_flags = RetailCall_08003a74(second_surface);
    first_flags = RetailCall_08003a80(first_surface);
    flags = layout_flags[layout] | second_flags | first_flags | format_flags[format];
    RetailCall_080034b8((u16)flags, channel);
    RetailCall_08003508((s16)x, channel);
    RetailCall_08003558((s16)y, channel);

    record = channels.channel[channel];
    record->width_units = DisplayWidthHalfwords[layout] >> 3;
    {
        register const u16 *height_base __asm__("r0");
        register const u16 *height_address __asm__("r9");
        register u32 encoded_height __asm__("r0");
        register const u16 *load_base __asm__("r7");
        height_base = DisplayHeightHalfwords;
        __asm__ volatile("" : "+r"(height_base));
        height_address = &height_base[layout];
        __asm__ volatile("mov %1, %2\n\tldrh %0, [%1]"
                         : "=l"(encoded_height), "=&l"(load_base)
                         : "h"(height_address)
                         : "memory");
        record->height_units = encoded_height >> 3;
    }
    record->first_surface = first_surface;
    record->second_surface = second_surface;
}
