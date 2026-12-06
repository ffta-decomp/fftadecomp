/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/080C1B8C.c
 * Original SHA-256: bdc7f96bdd908c6bbaaa37493fe52ca4a1a136c58522c6f87c2f1a739678f4d9
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
typedef unsigned char u8;
typedef unsigned short u16;

typedef struct Unit Unit;

typedef struct {
    Unit *unit;
} Owner;

typedef struct {
    Owner *owner;
    u8 unknown_04[0x324];
} GroupEntry;

typedef struct {
    GroupEntry entries[13];
    u16 count;
} Group;

extern u8 func_080C8298(const Unit *unit);
extern u8 func_080CD50C(const Unit *unit);
extern u8 func_080C8240(const Unit *unit);
extern u8 func_080CD9BC(const Unit *unit);
extern u8 func_080CDCEC(const Unit *unit);

/* 0x080C1B8C..0x080C1C38: 172 bytes, 78 instructions. */
void FilterBattleGroupCandidates(Owner *source, Group *group,
                                Owner **candidates, int count) __asm__("func_080C1B8C");
/* Preserve each live predicate read and the original unchecked append count. */
void FilterBattleGroupCandidates(Owner *source, Group *group,
                                Owner **candidates, int count)
{
    u8 kind;
    int i;

    if (func_080C8298(source->unit))
        kind = 14;
    else
        kind = func_080CD50C(source->unit);

    group->count = 0;
    for (i = 0; i < count; i++) {
        if ((func_080C8240(source->unit) == func_080C8240((*candidates)->unit)
             || kind == 14 || !func_080CD9BC((*candidates)->unit))
            && !func_080CDCEC((*candidates)->unit)) {
            group->entries[group->count].owner = *candidates;
            group->count++;
        }
        candidates++;
    }
}
