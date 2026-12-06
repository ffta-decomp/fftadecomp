#ifndef FFTA_NUMBER_TEXT_H
#define FFTA_NUMBER_TEXT_H
#include "ffta/unsigned_types.h"
/* Number truncates to U16, field width to U8 (zero becomes one).
 * Returns bytes written including NUL; shorter widths keep leading digits. */
u16 WriteZeroPaddedHalfwordNumberText(void *destination, u32 number,
    u32 field_width) __asm__("func_080142DC");
/* These callback returns are U32 zero, not byte lengths. */
u32 WriteIndexedByteNumberText(u8 *destination, u8 index) __asm__("func_08019398");
u32 WriteStoredByteNumberText(u8 *destination) __asm__("func_080193CC");
#endif
