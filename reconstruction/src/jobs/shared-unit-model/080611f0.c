/* Method-local interface declarations from the frozen build. */
#include "ffta/unsigned_types.h"
struct Unit {u8 gap[4];u8 active;u8 gap2[2];u8 job;u8 tail[256];};
extern struct Unit gUnits[];
extern u32 gClearRoutine;
extern u8 gContext[];
extern void ClearTrampoline(void *,int,u32);
extern int ReadProperty(u16,int);
extern void FillUnitIndices(u8,u8 *);
extern u8 CheckUnitMask(struct Unit *,int);
extern u8 Check8310(struct Unit *);
extern u8 Check82D8(struct Unit *);
extern u8 Check82F4(struct Unit *);
extern u8 ReadJobGroup(u8);


u8 CollectPropertyEligibleUnitPointers(u16 property_id, struct Unit **output, u8 *indices)
{
    int group;
    int count;
    int index;
    struct Unit *unit;
    ClearTrampoline(output,92,gClearRoutine);
    group = ReadProperty(property_id,48);
    FillUnitIndices(gContext[20],indices);
    count = 0;
    index = 0;
    do {
        if (indices[index] != 255) {
            unit = &gUnits[indices[index]];
            if (unit->active && !CheckUnitMask(unit,2) && !CheckUnitMask(unit,8) && !Check8310(unit) && !Check82D8(unit) && !Check82F4(unit)) {
                if (property_id && group && ReadJobGroup(unit->job) != group) goto next;
                output[count] = unit;
                count++;
            }
        }
next:
        index++;
    } while (index <= 23);
    return count;
}
