#include "ffta/types.h"

typedef struct {
    u8 reserved[76];
    u8 first : 8;
    u8 second : 8;
} PreferenceBytes;

extern volatile PreferenceBytes PlayerPreferences;
extern s32 DivideSigned(s32 numerator, s32 denominator);

void InterpolateAudioPreferences(u16 duration, u16 elapsed,
                                 u8 start_first, u8 start_second,
                                 u8 end_first, u8 end_second)
    asm("CoreRegistered40_0013ED14");

void InterpolateAudioPreferences(u16 duration, u16 elapsed,
                                 u8 start_first, u8 start_second,
                                 u8 end_first, u8 end_second)
{
    if (duration <= elapsed) {
        register volatile PreferenceBytes *preferences asm ("r0") = &PlayerPreferences;
        asm ("" : "+r" (preferences));
        preferences->first = end_first;
        preferences->second = end_second;
    } else {
        register volatile PreferenceBytes *preferences asm ("r4") = &PlayerPreferences;
        asm ("" : "+r" (preferences));
        preferences->first = start_first + DivideSigned((end_first - start_first) * elapsed, duration);
        preferences->second = start_second + DivideSigned((end_second - start_second) * elapsed, duration);
    }
}
