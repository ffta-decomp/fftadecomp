/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ece7856b4816550174d46a7e6e9b246a5a70a54c
 * Original file: src/08061C9C.c
 * Original SHA-256: e5fa16af9c75f0eed68497fcd3a9823e4a453e90b086da6c264d906d4a7aa172
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred. Local verification recorded in data/upstream-imports.json.
 */
#include "abi/interfaces/08001fec_bindings.h"

typedef struct {
    u32 first;
    u32 second;
} TextCacheKey;

typedef struct {
    u8 text[0x14];
    TextCacheKey key;
    u8 status;
    u8 ready;
    u8 unknown_1E[2];
} TextCacheRequest;

typedef struct {
    u8 unknown_00[0xCC];
    TextCacheRequest request;
} TextCacheOwner;

typedef struct {
    u8 text[0x14];
    u8 status;
    u8 age;
    u8 unknown_16[6];
} TextCacheEntry;

typedef struct {
    u8 unknown_00[0x18];
    TextCacheKey keys[16];
    u8 unknown_98[0x17];
    u8 selected;
    u8 unknown_B0[0x7C8];
    TextCacheEntry entries[16];
} KeyedTextCache;

typedef void (*CacheBufferInitializer)(void *destination, u32 bytes);
typedef void (*CacheBufferCopier)(void *destination, const void *source,
                                    u32 bytes);

extern TextCacheOwner *gTextCacheOwner __asm__("data_0200F450");
extern KeyedTextCache gKeyedTextCache __asm__("g_state_020020D0");
extern CacheBufferInitializer gTextCacheClearCallbacks[] __asm__("g_callbacks_0836D4B8");
extern CacheBufferCopier gTextCacheCopyMemory __asm__("data_0836D4BC");
extern s32 CompareNullTerminatedText(const u8 *first, const u8 *second) __asm__("func_08061BFC");
extern void RenormalizeTextCacheAges(void) __asm__("func_08061C30");

/* 0x08061C9C..0x08061DD0: 308 bytes, 128 instructions. */
TextCacheEntry *AcquireKeyedTextCacheEntry(void) __asm__("func_08061C9C");
TextCacheEntry *AcquireKeyedTextCacheEntry(void)
{
    TextCacheRequest *request = &gTextCacheOwner->request;
    int selected = 0;
    TextCacheEntry *entry = gKeyedTextCache.entries;
    TextCacheEntry *oldest;
    int i;
    int minimum_age;

    for (i = 0; i < 16; ++i, ++entry) {
        if (entry->status &&
            request->key.first == gKeyedTextCache.keys[i].first &&
            request->key.second == gKeyedTextCache.keys[i].second &&
            CompareNullTerminatedText(request->text, entry->text) == 0) {
            entry->status = request->status;
            entry->age = 0xFF;
            gKeyedTextCache.selected = i;
            RenormalizeTextCacheAges();
            return entry;
        }
    }

    entry = gKeyedTextCache.entries;
    oldest = 0;
    for (i = 0, minimum_age = 0xFF; i < 16; ++i, ++entry) {
        if (!entry->status) {
            gKeyedTextCache.selected = i;
            gKeyedTextCache.keys[i] = request->key;
            gTextCacheCopyMemory(entry, request->text, 0x14);
            entry->status = request->status;
            entry->age = 0xFF;
            request->ready = 1;
            RenormalizeTextCacheAges();
            return entry;
        }
        if (minimum_age > entry->age) {
            minimum_age = entry->age;
            selected = i;
            oldest = entry;
        }
    }

    gTextCacheClearCallbacks[0](oldest, sizeof(*oldest));
    gKeyedTextCache.keys[selected] = request->key;
    gKeyedTextCache.selected = selected;
    gTextCacheCopyMemory(oldest, request->text, 0x14);
    oldest->status = request->status;
    oldest->age = 0xFF;
    request->ready = 1;
    RenormalizeTextCacheAges();
    return oldest;
}
