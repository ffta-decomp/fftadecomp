/* Source reuse: shubshub/fftadecomp aac1e1343862fc1cfc96148120ca2c6e1336334b, src/08146DC8.c.
 * No independent-authorship claim or additional license grant; original notices retained. */
/* Upstream reuse/adaptation: https://github.com/shubshub/fftadecomp
 * aac1e1343862fc1cfc96148120ca2c6e1336334b, src/08146DC8.c
 * Git blob b5872031b995f20f14e52158117a2c3f8aef2e85.
 * Body unchanged; original export-name-only adaptation.
 */
#include "abi/upstream/shubshub/headers-abf21d825bd8-aac1e134/ffta.h"

typedef struct EffectInterval {
    u16 kind;
    u16 setting;
    u16 flags;
    u16 first;
    u16 last;
    u8 unknown_0a[0x1A];
    struct EffectInterval *previous;
    struct EffectInterval *next;
} EffectInterval;

typedef struct {
    void *allocator;
    EffectInterval *head;
} EffectIntervalList;

extern EffectIntervalList EffectIntervals __asm__("data_03003C60");
extern void *PassThroughIntervalHandle(EffectInterval *entry)
    __asm__("func_0814873C");
extern void RemoveIntervalRecord(void *handle)
    __asm__("func_08148498");

/* Complete [0x08146DC8, 0x08146E52): 138 bytes, 63 instructions.
 * 002cc8d1f0bc01bc0047
 */
void RemoveOrTrimType1Intervals(u16 first, u16 last, u16 flags)
    __asm__("CoreLibrary42_00146DC8");

void RemoveOrTrimType1Intervals(u16 first, u16 last, u16 flags)
{
    EffectInterval *entry;

    for (entry = EffectIntervals.head; entry != 0; entry = entry->next) {
        if (entry->kind == 1 && (flags & entry->flags) == entry->flags) {
            if (entry->first >= first && entry->last <= last)
                RemoveIntervalRecord(PassThroughIntervalHandle(entry));
            else if (entry->last >= first && entry->last <= last)
                entry->last = first - 1;
            else if (entry->first >= first && entry->first <= last)
                entry->first = last + 1;
            else if (entry->first <= first && entry->last >= last)
                RemoveIntervalRecord(PassThroughIntervalHandle(entry));
        }
    }
}
