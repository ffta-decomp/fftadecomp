/* Original FFTA [08146864,08146BAE), whole842B, ASM-derived C.
 * This module shifts paired u16 and 12-byte records on a countdown event.
 * Neutral names preserve unverified semantics; all four original IWRAM views
 * remain bound externally. No guessed record capacity or helper body.
 */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;
struct RotationState {
    u16 reload;
    u16 remaining;
    u16 fixedInterval;
    u16 countdown;
    u16 scheduleIndex;
    u16 scheduleCount;
    const u16 *schedule;
    u8 steps;
};
struct RotationAction {
    u16 type;
    u16 flags;
    u16 unknown04;
    u16 first;
    u16 last;
    u16 unknown0a;
    struct RotationState state;
};
struct NativeRecord {
    u16 main;
    u16 fields[3];
    u8 flags[3];
};
typedef char RecordStride[sizeof(struct NativeRecord)==12?1:-1];
extern u16 gPairedValues[];
extern struct NativeRecord gRecords[];
/* These are overlapping byte views at offsets0,2,8 within each12Brecord.
 * Only halfwords0/2/4/6 and bytes8/9/10 move; byte11 is untouched. */
#define MAIN(i) (gRecords[i].main)
#define FIELD(i,j) (gRecords[i].fields[j])
#define FLAG(i,j) (gRecords[i].flags[j])
void CoreLibrary42_00146864(struct RotationAction *action)
{
    struct NativeRecord saved;
    struct RotationState *state=&action->state;
    u16 savedValue;
    u16 step,index;
    if(--state->countdown==0) {
        for(step=0;step<state->steps;step++) {
            if(action->flags&2) {
                savedValue=gPairedValues[action->last];
                saved.main=MAIN(action->last);
                {
                    u16 field;
                    for(field=0;field<3;field++) {
                        saved.fields[field]=FIELD(action->last,field);
                        saved.flags[field]=FLAG(action->last,field);
                    }
                }
                for(index=action->last;index>=action->first;) {
                    s32 adjacent = index - 1;
                    gPairedValues[index]=gPairedValues[adjacent];
                    MAIN(index)=MAIN(adjacent);
                    {
                        u16 field;
                        for(field=0;field<3;field++) {
                            FIELD(index,field)=FIELD(adjacent,field);
                            FLAG(index,field)=FLAG(adjacent,field);
                        }
                    }
                    index = adjacent;
                }
                gPairedValues[action->first]=savedValue;
                MAIN(action->first)=saved.main;
                {
                    u16 field;
                    for(field=0;field<3;field++) {
                        FIELD(action->first,field)=saved.fields[field];
                        FLAG(action->first,field)=saved.flags[field];
                    }
                }
            } else {
                savedValue=gPairedValues[action->first];
                saved.main=MAIN(action->first);
                {
                    u16 field;
                    for(field=0;field<3;field++) {
                        saved.fields[field]=FIELD(action->first,field);
                        saved.flags[field]=FLAG(action->first,field);
                    }
                }
                for(index=action->first;index<=action->last;) {
                    s32 adjacent = index + 1;
                    gPairedValues[index]=gPairedValues[adjacent];
                    MAIN(index)=MAIN(adjacent);
                    {
                        u16 field;
                        for(field=0;field<3;field++) {
                            FIELD(index,field)=FIELD(adjacent,field);
                            FLAG(index,field)=FLAG(adjacent,field);
                        }
                    }
                    index = adjacent;
                }
                gPairedValues[action->last]=savedValue;
                MAIN(action->last)=saved.main;
                {
                    u16 field;
                    for(field=0;field<3;field++) {
                        FIELD(action->last,field)=saved.fields[field];
                        FLAG(action->last,field)=saved.flags[field];
                    }
                }
            }
        }
        if(state->fixedInterval)
            state->countdown=state->fixedInterval;
        else {
            if(++state->scheduleIndex>=state->scheduleCount)
                state->scheduleIndex=0;
            state->countdown=state->schedule[state->scheduleIndex];
        }
        state->remaining--;
    }
    if(!state->remaining) {
        if(action->flags&4)
            state->remaining=state->reload;
        else
            action->type=0;
    }
}
