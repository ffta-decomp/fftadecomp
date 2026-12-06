/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/08006C88.c
 * Original SHA-256: 637f4619021312a668a2f6cedce8a37f7bc569dd9d24d12b6f10fd6b14cc26b0
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
#include "abi/upstream/shubshub/ffta.h"

typedef struct {
    u8 head_low;
    u8 head_high;
    u8 selected_low;
    u8 selected_high;
    u8 count_low;
    u8 count_high;
} FreePoolIndexView;

typedef struct {
    u8 unknown_00[6];
    u8 size_low;
    u8 size_high;
    u8 previous_low;
    u8 previous_high;
    u8 next_low;
    u8 next_high;
} FreePoolFreeBlockView;

static inline u16 ReadFreePoolHalfword(const u8 *field)
{
    u32 low = field[0];
    u32 high = field[1];
    return (high << 8) | low;
}

static inline FreePoolFreeBlockView *DecodeFreePoolWordOffset(FreePoolIndexView *owner, u16 offset)
{
    return offset ? (FreePoolFreeBlockView *)((u8 *)owner + offset * 4) : 0;
}

/* Complete target [0x08006C88, 0x08006D36): 174 bytes, 87 instructions. */
/* Target bytes: f0b5051c161c1f1c09040c0c002038603060a978e87800020843002802d08000281800e00020031c002b3dd09979d87900020843844228d80be09979d87900020843844205d99179d07900020843844228d91a1c117a507a00020843002802d08000281800e00020031c002be5d119e09979d87900020843844205d99179d0790002084384420dd9131c997ad87a00020843002802d08000281800e00020021c002ae5d133603a60f0bc01bc0047 */
/* Offsets count 32-bit words; byte-pair fields retain their original widths. */
void FindFreePoolSizeNeighbors(FreePoolIndexView *owner, u16 requested_words,
                               FreePoolFreeBlockView **before, FreePoolFreeBlockView **selected)
    __asm__("func_08006C88");

void FindFreePoolSizeNeighbors(FreePoolIndexView *owner, u16 requested_words,
                  FreePoolFreeBlockView **before, FreePoolFreeBlockView **selected)
{
    FreePoolFreeBlockView *lower;
    FreePoolFreeBlockView *upper;

    *selected = 0;
    *before = 0;
    lower = DecodeFreePoolWordOffset(owner, ReadFreePoolHalfword(&owner->selected_low));
    if (lower) {
        if (requested_words <= ReadFreePoolHalfword(&lower->size_low)) {
            while ((upper = lower,
                    lower = DecodeFreePoolWordOffset(owner,
                        ReadFreePoolHalfword(&upper->previous_low))) != 0) {
                if (requested_words > ReadFreePoolHalfword(&lower->size_low) &&
                    requested_words <= ReadFreePoolHalfword(&upper->size_low))
                    break;
            }
        } else {
            while ((upper = DecodeFreePoolWordOffset(owner,
                    ReadFreePoolHalfword(&lower->next_low))) != 0) {
                if (requested_words > ReadFreePoolHalfword(&lower->size_low) &&
                    requested_words <= ReadFreePoolHalfword(&upper->size_low))
                    break;
                lower = upper;
            }
        }
        *before = lower;
        *selected = upper;
    }
}
