/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/0801F098.c
 * Original SHA-256: 9eb82c25c99710809cb19bfe7d794ad3d4426804e4098e5a3729fb3c7fa9b464
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
#include "abi/upstream/shubshub/ffta.h"

extern u8 data_02007CB0[];

static inline u16 read_u16(const u8 *data)
{
    return data[0] | (data[1] << 8);
}

static inline s32 take_byte(const u8 **stream)
{
    s32 value = **stream;
    (*stream)++;
    return value;
}

void func_0801F098(const u8 *data, const u16 *lookup)
{
    u8 *base = data_02007CB0;

    do {
        u16 offset = read_u16(data);
        u16 *destination = (u16 *)(base + offset);
        s16 i;
        data += 2;

        if (lookup) {
            s16 count = take_byte(&data);
            i = 0;
            if (i < count) {
                do {
                    u8 index = take_byte(&data);
                    *destination++ = lookup[index];
                    i++;
                } while (i < count);
            }
        } else {
            u16 count = read_u16(data);
            data += 2;
            for (i = 0; i < count / 2; i++) {
                u16 value = read_u16(data);
                data += 2;
                *destination++ = value;
            }
        }
    } while (data[0] | data[1]);
}
