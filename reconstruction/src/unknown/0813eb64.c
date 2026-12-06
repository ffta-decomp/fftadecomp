#include "ffta/types.h"

typedef struct {
    u8 state;
    u8 reserved_01;
    u16 elapsed;
    u16 duration;
    u8 start;
    u8 end;
} PreferenceTransition;

extern volatile u8 PlayerPreferences[];
extern s32 DivideSigned(s32 numerator, s32 denominator);

void AdvancePackedPreference(PreferenceTransition *transition)
    asm("CoreRegistered40_0013EB64");

void AdvancePackedPreference(PreferenceTransition *transition)
{
    u8 state = transition->state;
    register s32 value asm ("r4");
    s32 end;
    u32 duration;
    u32 elapsed;
    register u32 late_elapsed asm ("r1");

    switch (state) {
    case 1:
        value = transition->start;
        asm ("" : "+r" (value));
        end = transition->end;
        duration = transition->duration;
        elapsed = transition->elapsed;
        if (elapsed >= duration)
            value = end;
        else
            value += DivideSigned((end - value) * (s32)elapsed, duration);

        asm ("" : "+r" (value));
        PlayerPreferences[78] = value;
        late_elapsed = transition->elapsed;
        asm ("" : "+r" (late_elapsed));
        if (transition->duration <= late_elapsed)
            transition->state = 0;
        else {
            register u32 next_elapsed asm ("r0") = late_elapsed + 1;
            asm ("" : "+r" (next_elapsed));
            transition->elapsed = next_elapsed;
        }
        break;
    case 0:
    default:
        break;
    }
}
