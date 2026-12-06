/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/08015858.c
 * Original SHA-256: 98843554aaa0636dd0825acdc2b0dce566d984de2df574f3df3d8e7bd2aef18e
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
#include "abi/upstream/shubshub/ffta.h"

/* 0x08015858..0x08015C90: 1080 bytes. */
typedef struct __attribute__((packed)) {
    u16 mission_id : 10;
    u16 unknown_0a : 6;
    u8 flags;
} SelectedMissionPanelRecord;

typedef struct {
    SelectedMissionPanelRecord *current;
    u32 unknown_04;
    u32 unknown_08;
    u16 fallback_mission_id;
    u8 unknown_0e[2];
    u8 selection_10;
    u8 selection_11;
    u8 mode;
    u8 unknown_13[0xA1];
    u8 field_b4;
} MissionPanelContext;

extern MissionPanelContext gMissionPanelContext __asm__("g_state_020020D0");
extern u8 GetGameFlag(u16 bitIndex) __asm__("func_080C9540");
extern u32 GetMissionDefinitionProperty(u16 id, u32 field) __asm__("func_080CE4DC");

#define CURRENT_MISSION_PANEL_ID \
    (gMissionPanelContext.current \
        ? gMissionPanelContext.current->mission_id : gMissionPanelContext.fallback_mission_id)

/* The selected mission ID macro deliberately rereads its original fields.
 * Selector 4 is kept physical: byte 3 bits 4..6, with no inferred rank name. */
enum {
    MISSION_DEFINITION_KIND = 2,
    MISSION_DEFINITION_BYTE03_BITS4_6 = 4
};

void DrawMissionPanelTilemap(u16 *, u8, u8, u8, u8, u8, u16, u8)
    __asm__("func_08015858");
void DrawMissionPanelTilemap(u16 *tilemap, u8 x, u8 y, u8 width, u8 height,
                   u8 row_stride_tiles, u16 first_tile, u8 palette_bank)
{
    u16 *row;
    u16 tile_entry;
    u16 tilemap_offset;
    u16 tile_column;
    u16 tile_pair_line;
    s32 i;
    u16 paired_row_stride;
    u32 insert_blank_row = 0;

    tilemap_offset = row_stride_tiles * y + x;
    row = tilemap + tilemap_offset;
    tile_entry = first_tile + (palette_bank << 12);
    paired_row_stride = row_stride_tiles * 2;
    tile_entry += 4;
    for (tile_column = 2; tile_column < width; tile_column++) {
        row[tile_column] = tile_entry++;
        (row + row_stride_tiles)[tile_column] = tile_entry++;
    }

    if (!(gMissionPanelContext.mode == 4 && gMissionPanelContext.field_b4)
        && (GetGameFlag(CURRENT_MISSION_PANEL_ID + 0x2FF)
            || (CURRENT_MISSION_PANEL_ID == 0x1A && GetGameFlag(0x36)))) {
        {
            for (i = 0; i < 6; i++)
                (row + width - 6)[i] = 0xD089 + i;
        }
    }

    if (!(gMissionPanelContext.mode == 4 && gMissionPanelContext.field_b4)) {
        {
            for (i = 0; i < 4; i++)
                (row + row_stride_tiles - 5 + width)[i] = 0xD081 + i;
        }
        (row + row_stride_tiles)[width - 1] = 0xD01E
            + GetMissionDefinitionProperty(CURRENT_MISSION_PANEL_ID, MISSION_DEFINITION_BYTE03_BITS4_6);
    }

    row += paired_row_stride;
    for (tile_column = 0; tile_column < width; tile_column++)
        row[tile_column] = 0xC050;
    row[-1] = 0xC051;
    row[width] = 0xC451;

    if (gMissionPanelContext.mode != 3) {
        row += (height - 2) * paired_row_stride;
        {
            for (i = 0; i < 3; i++)
                (row + row_stride_tiles - 6 + width)[i] = 0xD085 + i;
        }
        (row + row_stride_tiles)[width - 3] = 0xD01F + gMissionPanelContext.selection_10;
        (row + row_stride_tiles)[width - 2] = 0xD088;
        (row + row_stride_tiles)[width - 1] = 0xD01E + gMissionPanelContext.selection_11;
    }

    row = tilemap + (u16)(row_stride_tiles * y + x) + 3 * row_stride_tiles;
    if (GetMissionDefinitionProperty(CURRENT_MISSION_PANEL_ID, MISSION_DEFINITION_KIND) == 3) {
        if (gMissionPanelContext.selection_10 == 1)
            insert_blank_row = 1;
    } else if (gMissionPanelContext.selection_10 == 2) {
        insert_blank_row = 1;
    }

    if (insert_blank_row) {
        for (tile_pair_line = 1; tile_pair_line < height - 3; tile_pair_line++) {
            for (tile_column = 0; tile_column < width; tile_column++) {
                row[tile_column] = tile_entry++;
                (row + row_stride_tiles)[tile_column] = tile_entry++;
            }
            row += paired_row_stride;
        }
        for (tile_column = 0; tile_column < width; tile_column++)
            row[tile_column] = 0;
        row += row_stride_tiles;
        for (tile_column = 0; tile_column < width; tile_column++) {
            row[tile_column] = tile_entry++;
            (row + row_stride_tiles)[tile_column] = tile_entry++;
        }
    } else {
        for (tile_pair_line = 1; tile_pair_line < height - 1; tile_pair_line++) {
            for (tile_column = 0; tile_column < width; tile_column++) {
                row[tile_column] = tile_entry++;
                (row + row_stride_tiles)[tile_column] = tile_entry++;
            }
            row += paired_row_stride;
        }
    }
}
