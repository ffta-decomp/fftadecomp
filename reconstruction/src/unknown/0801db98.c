#include "abi/upstream/shubshub/headers-bad4d0d19d61/ffta.h" /* Imported from https://github.com/shubshub/fftadecomp; commit e1149cf7e771448e8d531abeded13923916237fc; src/0801DB98.c; SHA256 c18afe726519d86ce7ed27371c8e58f792db248cf762b736a4620753f630708f; upstream contributors; original notices retained; no additional license grant inferred. */

typedef struct __attribute__((packed)) {
    u8 unknown_00[0x50];
    u32 resource_offset;
    u8 normal;
    u8 alternate;
    u8 unknown_56[2];
} ResourceRecord;

typedef struct {
    u16 selected;
} ResourceSelection;

extern ResourceSelection data_02007F10;
extern const ResourceRecord data_08569104[];
extern u8 func_0801AE9C(void);

/* Complete [0x0801DB98, 0x0801DC04): 108 bytes, 47 instructions. */
u8 func_0801DB98(s16 index)
{
    u8 result;

    if (index == -1)
        index = data_02007F10.selected;
    result = 0xFF;
    if (index != 0xFF) {
        u8 use_alternate = 0;

        if (func_0801AE9C() != 0)
            use_alternate = data_08569104[index].alternate != 0xFF;
        if (use_alternate == 0)
            result = data_08569104[index].normal;
        else
            result = data_08569104[index].alternate;
    }
    return result;
}
