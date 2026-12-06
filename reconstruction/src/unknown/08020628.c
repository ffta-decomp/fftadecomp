/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/08020628.c
 * Original SHA-256: 8c738e9f5ac8ea2ec5d249fa999451b91b9170cb23d24c2a3ca59ca0e52fcbf7
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
#include "abi/upstream/shubshub/ffta.h"

typedef struct __attribute__((packed)) {
    u8 unknown_00[0x50];
    u32 resource_offset;
    u8 unknown_54[4];
} ResourceRecord08020628;

typedef struct {
    u16 selected;
} ResourceSelection08020628;

extern const u8 data_08569104[];
extern ResourceSelection08020628 data_02007F10;

u8 func_08020628(void)
{
    const u8 *base = data_08569104;
    ResourceSelection08020628 *selection = &data_02007F10;
    const ResourceRecord08020628 *record =
        &((const ResourceRecord08020628 *)base)[selection->selected];

    return record->resource_offset != 0;
}
