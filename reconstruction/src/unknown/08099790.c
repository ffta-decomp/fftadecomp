/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/08099790.c
 * Original SHA-256: d2fd7ae3f1f9c1383816d1c7a00ee838340b81ed16d0b8abb556aa8f6bf2489a
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
#include "abi/upstream/shubshub/ffta.h"

typedef struct {
    u8 unknown_00[0x10];
    void *first_context;
    void *second_context;
} Owner08099790;

typedef struct {
    u8 unknown_00[0x24];
    s32 key;
    u8 unknown_28[0x58];
    Owner08099790 *owner;
} Object08099790;

extern void *func_080C7BF4(void *context, u32 key);
extern void *func_080C7A74(void *context, void *value);
extern void *func_080C7AB4(void *context, void *value, s32 key);

/* 0x08099790..0x080997E6: 86 bytes, 37 instructions. */
void func_08099790(Object08099790 *object)
{
    if (!func_080C7BF4(object->owner->first_context, (u32)object)) {
        func_080C7A74(object->owner->first_context, object);
        func_080C7AB4(object->owner->first_context, object, object->key);
    }
    if (!func_080C7BF4(object->owner->second_context, (u32)object)) {
        func_080C7A74(object->owner->second_context, object);
        func_080C7AB4(object->owner->second_context, object, object->key);
    }
}
