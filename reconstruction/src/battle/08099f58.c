/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: b787571731c1d91846a29da77a5dae50e217db45
 * Original file: src/08099F58.c
 * Original SHA-256: 804442aec687a54c164cbff3d6c0fc335b6df8c9f6bd9a4e6a3b7d1600c54d5b
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred.
 */
#include "abi/interfaces/08001fec_bindings.h"

typedef struct Node08099F58 Node08099F58;
typedef struct List08099F58 List08099F58;

typedef struct {
    u8 unknown_00[0x10];
    List08099F58 *objects;
} Lookup08099F58;

typedef struct {
    u8 unknown_00[0x80];
    Lookup08099F58 *lookup;
} Object08099F58;

typedef struct {
    u8 unknown_00[4];
    s8 x;
    s8 y;
    u8 unknown_06[2];
    Object08099F58 *match;
} Search08099F58;

typedef s32 (*SearchCallback08099F58)(const Node08099F58 *, Search08099F58 *);

/* The root consumes the full return word. Every complete 08097504 return
 * defines that word with MOV 0/1; incoming coordinates consume low signed
 * bytes and the range consumes its low unsigned byte.
 */
extern s32 CheckBattleCoordinateGate(Object08099F58 *, s8, s8, u8) __asm__("func_08097504");
extern s32 ContentUnitCoordinateSelectCallback(const Node08099F58 *, Search08099F58 *) __asm__("func_0809ABB0");
extern void VisitLinkedNodes(List08099F58 *, SearchCallback08099F58,
                         Search08099F58 *) __asm__("func_080C7CC0");

/* Complete [0x08099F58,0x08099FAE): 86 bytes.
 * The actual callback reads signed bytes4/5 and can store the pointer at8.
 * Other local fields remain unspecified. These are conditional transport
 * views, not initialization, effect, bounds or termination guarantees.
 */
s32 CheckBattleCoordinateGateWithOccupancy(Object08099F58 *object, s8 x, s8 y, u8 range) __asm__("func_08099F58");
s32 CheckBattleCoordinateGateWithOccupancy(Object08099F58 *object, s8 x, s8 y, u8 range)
{
    Search08099F58 search;
    Lookup08099F58 *lookup;
    s32 column = x;
    s32 row = y;

    if (!CheckBattleCoordinateGate(object, column, row, range))
        return 0;
    lookup = object->lookup;
    search.match = 0;
    search.x = column;
    search.y = row;
    VisitLinkedNodes(lookup->objects, ContentUnitCoordinateSelectCallback, &search);
    if (search.match != 0 && search.match != object)
        return 0;
    return 1;
}
