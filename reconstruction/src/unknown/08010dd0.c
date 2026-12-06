/* Advance each original sprite slot, unlink stopped entries, then update cells.
 * The unlink context operand preserves the actual post-callback pointer phase;
 * it emits no instructions. Selectors and later flags read the array entry.
 */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
struct SpriteEntry {
    u8 active;
    u8 unknown_01[19];
    u16 flags;
    u8 unknown_16[6];
    u8 list;
    u8 unknown_1d[27];
    struct SpriteEntry *previous;
    struct SpriteEntry *next;
};
struct SpriteRuntime {
    u16 count;
    u16 unknown_02;
    struct SpriteEntry *list2;
    struct SpriteEntry *list0;
    struct SpriteEntry *list1;
    struct SpriteEntry *list3;
    struct SpriteEntry *entries;
};
extern struct SpriteRuntime data_02009170;

#define SPRITE_RUNTIME (*(struct SpriteRuntime *)(&data_02009170))
extern u32 RetailCall_08010afc(struct SpriteEntry *);
extern void RetailCall_08010d2c(struct SpriteEntry *);
void CoreFrontier_00010DD0(void)
{
    struct SpriteEntry *entry = SPRITE_RUNTIME.entries;
    int remaining = SPRITE_RUNTIME.count;
    do {
        if (entry->active) {
            if (RetailCall_08010afc(entry) == 0) {
                register struct SpriteEntry *unlinked asm("r3") = entry;
                struct SpriteEntry **head;
                struct SpriteEntry *previous;
                struct SpriteEntry *next;
                asm("" : "+r"(unlinked));
                head = 0;
                switch (entry->list) {
                case 0: head = &SPRITE_RUNTIME.list0; break;
                case 1: head = &SPRITE_RUNTIME.list1; break;
                case 2: head = &SPRITE_RUNTIME.list2; break;
                case 3: head = &SPRITE_RUNTIME.list3; break;
                }
                previous = unlinked->previous;
                next = unlinked->next;
                if (previous)
                    previous->next = next;
                else
                    *head = next;
                if (next)
                    next->previous = previous;
                unlinked->active = 0;
            }
            if ((entry->flags & 6) == 0)
                RetailCall_08010d2c(entry);
        }
        ++entry;
        --remaining;
    } while (remaining > 0);
}
