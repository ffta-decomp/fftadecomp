/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: include/script_record.h
 * Original SHA-256: fc167867153532ecc8e72f7d812a245ecd03c936f1c7f996f69d5c5cf3ef32d9
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
#ifndef SCRIPT_RECORD_H
#define SCRIPT_RECORD_H

#include "ffta.h"

typedef struct {
    u8 unknown_00[0x1C];
    const u8 *values;
    u8 unknown_20[2];
    u8 value22;
    u8 unknown_23[3];
    u8 value26;
    u8 unknown_27;
} ScriptRecord;

extern const ScriptRecord g_table_0854CD54[];

#endif
