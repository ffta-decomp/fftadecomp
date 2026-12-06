#ifndef HISTORY_UNIT_H /* Imported from https://github.com/shubshub/fftadecomp, commit ce9961e68f9b1895829cf0e982d911f5959c1cd2; include/history_unit.h; SHA256 a863afc452700b365ba5c996d61ab3f09e72bed2096c012d8e5233bf26c607e7; original notices retained. */
#define HISTORY_UNIT_H

#include "abi/upstream/shubshub/headers-abf21d825bd8/ffta.h"

typedef struct UnitRecord080C62CC {
    u8 unknown_00[4];
    u8 active;
    u8 unknown_05[0xF1];
    u8 x;
    u8 y;
    u8 facing;
    u8 unknown_F9[0x0F];
} HistoryUnit;

struct State080C62CC;

struct State080C62CC *func_080C6858(HistoryUnit *records, s32 count);

#endif
