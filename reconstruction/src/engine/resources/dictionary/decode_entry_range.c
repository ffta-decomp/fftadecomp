/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/08005318.c
 * Original SHA-256: 4e115eb2fb9fbdda48ef0326d4d87050b36bbb7766019aa7e61bef97268f712f
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
#include "abi/interfaces/08001fec_bindings.h"
#include "engine/resource_dictionary.h"

extern u32 data_03002BB8;
extern u32 data_03002BB4;
extern u32 data_03002BB0;


/* Target: complete [0x08005318, 0x080053D4), 188 bytes. */
s32 func_08005318(const void *data, u8 *output, u16 start, u16 count)
{
    const u8 *source = data;
    u16 total = (source[2] << 8) | source[3];
    u16 first;
    const u8 *bytes;
    const u8 *dictionary;
    u32 offset;

    if (start >= total)
        return 1;
    if (count > total || count == 0)
        count = total;
    if (start + count > total)
        count = total - start;

    first = start;
    bytes = source + 4;
    offset = (bytes[0] << 24) | (bytes[1] << 16)
           | (bytes[2] << 8) | bytes[3];
    dictionary = source + offset;

    {
        u32 destination = (u32)output;
        s32 previous = -1;

        data_03002BB8 = destination;
        data_03002BB4 = previous;
        *(u8 *)destination = 0;
    }
    data_03002BB0 = 0;

    for (; start < count + first; start++)
    {
        const u8 *entry = source + (start * 4 + 8);
        u32 entryOffset = (entry[0] << 24) | (entry[1] << 16)
                        | (entry[2] << 8) | entry[3];
        if (!DecodeDictionaryEntryToActiveBuffer(source + entryOffset, dictionary))
            return 1;
    }
    return 0;
}
