#ifndef FFTA_RESOURCE_DICTIONARY_H
#define FFTA_RESOURCE_DICTIONARY_H

#include "ffta/unsigned_types.h"

/* Appends one entry to the active output/count slots initialized by the caller.
 * Returns 1 for a complete entry, 0 for unsupported mode or length overrun. */
int DecodeDictionaryEntryToActiveBuffer(const u8 *input, const u8 *header)
    __asm__("CoreFrontier_000051C4");

#endif
