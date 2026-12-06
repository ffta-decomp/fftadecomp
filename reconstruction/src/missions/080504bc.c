/* Method-local interface declarations from the frozen build. */
#include "ffta/unsigned_types.h"
typedef signed char s8;
struct OptionContext { u8 unknown_00[8]; u8 mode; u8 unknown_09[135]; s8 *options; };
typedef char OptionsOffsetCheck[(unsigned)&((struct OptionContext *)0)->options == 144 ? 1 : -1];
extern u8 GetGameFlag(u16 flag);
extern u32 CountAvailableMissionRecords(void *output, u32 limit);
extern u16 CountSelectedRecordFlags(void);
extern u32 CountNonzeroFourByteRecords(void *output);
extern u32 CountNonzeroSavedHalfwords(void *output);
extern u32 CountActiveContextRecords(struct OptionContext *context, void *output);

u32 RefreshContextOptionAvailability(struct OptionContext *context);
u32 RefreshContextOptionAvailability(struct OptionContext *context)
{
    if (context->mode != 1)
        return 0;
    if (GetGameFlag(0x207)) {
        s8 **options = &context->options;
        u32 previous_first = (u8)(*options)[3];
        u32 previous_second = (u8)(*options)[4];
        u32 count;
        u16 selected_count;
        u8 active_count;
        count = CountAvailableMissionRecords(0, 16);
        if (count == 0)
            (*options)[0] = count;
        selected_count = CountSelectedRecordFlags();
        if (selected_count == 0)
            (*options)[1] = selected_count;
        active_count = (u8)CountNonzeroFourByteRecords(0);
        if (active_count == 0)
            (*options)[3] = active_count;
        active_count = (u8)CountNonzeroSavedHalfwords(0);
        if (active_count == 0)
            (*options)[4] = active_count;
        count = CountActiveContextRecords(context, 0);
        if (count == 0)
            (*options)[5] = count;
        {
            u32 changed = 0;
            if (previous_first != (*options)[3] || previous_second != (*options)[4])
                changed = 1;
            return changed;
        }
    } else {
        s8 **options = &context->options;
        u32 previous_first = (u8)(*options)[3];
        u32 count;
        u16 selected_count;
        u8 active_count;
        count = CountAvailableMissionRecords(0, 16);
        if (count == 0)
            (*options)[0] = count;
        selected_count = CountSelectedRecordFlags();
        if (selected_count == 0)
            (*options)[1] = selected_count;
        active_count = (u8)CountNonzeroFourByteRecords(0);
        if (active_count == 0)
            (*options)[3] = active_count;
        count = CountActiveContextRecords(context, 0);
        if (count == 0)
            (*options)[4] = count;
        return previous_first != (*options)[3];
    }
}
