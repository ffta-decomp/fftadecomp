#ifndef SOURCE52_00026580_INTERFACES_H
#define SOURCE52_00026580_INTERFACES_H
#include "ffta/unsigned_types.h"
extern u32 GetSelectedIndex(const void *);
extern void CollectStageBytes(u16, u8 *);
extern u32 GetJobProperty(u8, u8, u8);
extern u32 SelectedPredicateOne(const void *);
extern u32 SelectedPredicateTwo(const void *);
extern u32 ContentMetric(const void *);

#endif
