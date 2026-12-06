#ifndef FFTA_TEXT_CONTENT_TEXT_H
#define FFTA_TEXT_CONTENT_TEXT_H

#include "ffta/unsigned_types.h"

/* Content-text entry points retain their original linker identities. */
extern u8 DispatchTextCallback(u8 *destination, u8 code) __asm__("func_08018CEC");
extern u32 WriteMappedContentTextFromContextIndex(u8 *destination) __asm__("func_08018D4C");
extern u32 WriteItemPropertyContentText(u8 *destination) __asm__("func_08018D80");
extern u32 WriteItemOrExtendedContentText(u8 *destination) __asm__("func_08018DAC");
extern u32 WriteContextOrDefaultContentText(u8 *destination) __asm__("func_08018DF0");

#endif
