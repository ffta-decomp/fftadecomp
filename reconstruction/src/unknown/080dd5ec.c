/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/080DD5EC.c
 * Original SHA-256: 3b7ae5025ff85c4eff1a769dbc5d2de2ea5525e3ae5ea6bccd3f02658198cad2
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
/* 0x080DD5EC target: 10b5021c9189c809012400232040012800d10123002b10d0201c0840002802d01e21505e05e002200840002805d02021505e002801da012000e0002010bc02bc0847 */
#include "abi/upstream/shubshub/ffta.h"

typedef struct {
    u8 unknown_00[0x0C];
    u16 flags;
    u8 unknown_0e[0x10];
    s16 value_1e;
    s16 value_20;
} State080DD5EC;

static inline u8 object_enabled_flag(const State080DD5EC *object)
{
    return (object->flags >> 7) & 1;
}

static inline u8 object_is_enabled(const State080DD5EC *object)
{
    /* No instruction shows the sign of this flag; the bytes need it read into
       a narrow signed local before the comparison. */
    s8 temp = object_enabled_flag(object);
    return temp == 1;
}

u8 func_080DD5EC(const State080DD5EC *object)
{
    if (object_is_enabled(object)) {
        if (object->flags & 1) {
            if (object->value_1e < 0)
                return 1;
        } else if (object->flags & 2) {
            if (object->value_20 < 0)
                return 1;
        }
    }
    return 0;
}
