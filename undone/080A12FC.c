/* Worker9 ordinary nonexact candidate, derived from retained worker5/worker11 reconstruction.
 * Only new hypothesis: native signed16 normalization at remainder assignment,
 * then full32 selection storage/index. Historical constraints retained; not pure-C credit. */
/* Retains worker5 T19 original-operation reconstruction. Worker11 separates
 * the native division-denominator definition phase from earlier major/minor
 * geometry magnitudes. Full original770B remains the acceptance range. */
/* Original Thumb 080a12fc..080a15fe; object roles beyond offsets tentative. */
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;
typedef signed int s32;

extern s32 Call_081426b8(s32, s32);
extern u32 Call_08099c1c(const u8 *, s32, s32);
extern void Call_080a0bb8(u8 *, s32, s32, s32, s32, s32, s32,
                          s32, s32, u32, u32);
extern u32 Call_080a0dec(u8 *, const u8 *, s32, u32, u32 *, u32, u32);
extern u32 Call_080c8240(const u8 *);
extern u32 Call_08002804(void);

#define WORD(base, offset) (*(u32 *)((base) + (offset)))
#define SHALF(base, offset) (*(s16 *)((base) + (offset)))

u32 CoreClosure31_000A12FC(u8 *context, u8 *object_a, u8 *object_b,
                             s32 start_x_arg, s32 start_y_arg,
                             s32 limit_arg, s32 geometry_arg,
                             u32 *output_a, u32 *output_b,
                             u32 candidate_arg, u32 path_arg,
                             u32 shared_arg)
{
    u32 x_shifted;
    u32 y_shifted;
    u32 limit_input_shifted;
    u8 start_x_byte;
    u8 start_y_byte;
    u32 selection;
    register u32 limit_byte __asm__("r10");
    s32 shifted_limit;
    s32 projected_x_shifted;
    s32 projected_y_shifted;
    s32 geometry_shifted;
    s32 start_x;
    s32 start_y;
    s32 target_x;
    s32 target_y;
    s32 signed_limit;
    s32 delta_x;
    s32 delta_y;
    s32 abs_x;
    s32 abs_y;
    s32 major;
    s32 minor;
    s32 error;
    s32 x_step;
    s32 y_step;
    s32 current_x;
    s32 current_y;
    s32 selected_xy[2];
    s32 *selected_x_ptr;
    s32 *selected_y_ptr;
    s32 displacement;
    s32 projected_start;
    s32 projected_selected;
    s32 candidate_count;
    s32 i;
    u32 candidate_pair[2];
    register u32 *candidate_base __asm__("r10");
    u32 *candidate_cursor;
    u32 candidate_results[2];
    u32 first_class;
    u32 second_class;
    u8 *target_record;

    x_shifted = (u32)start_x_arg << 24;
    y_shifted = (u32)start_y_arg << 24;
    limit_input_shifted = (u32)limit_arg << 24;
    __asm__("" : "+r"(x_shifted), "+r"(y_shifted), "+r"(limit_input_shifted));
    selection = 0;
    *output_a = selection;
    start_x_byte = x_shifted >> 24;
    start_y_byte = y_shifted >> 24;
    limit_byte = limit_input_shifted >> 24;
    __asm__("" : "+r"(limit_byte));
    start_x = (s32)x_shifted >> 24;
    start_y = (s32)y_shifted >> 24;
    target_record = (u8 *)WORD(object_b, 0);
    target_x = target_record[246];
    target_y = target_record[247];
    signed_limit = (s32)limit_input_shifted >> 24;
    selected_x_ptr = &selected_xy[0];
    selected_y_ptr = &selected_xy[1];
    delta_x = target_x - start_x;
    delta_y = target_y - start_y;
    abs_x = delta_x < 0 ? -delta_x : delta_x;
    abs_y = delta_y < 0 ? -delta_y : delta_y;
    if (abs_x >= abs_y) {
        major = abs_x;
        minor = abs_y;
    } else {
        major = abs_y;
        minor = abs_x;
    }
    error = major >> 1;
    x_step = 0;
    if (delta_x != 0) {
        s32 divisor = delta_x;
        if (divisor < 0)
            divisor = -divisor;
        x_step = Call_081426b8(delta_x, divisor);
    }
    y_step = 0;
    if (delta_y != 0) {
        s32 divisor = delta_y;
        if (divisor < 0)
            divisor = -divisor;
        y_step = Call_081426b8(delta_y, divisor);
    }
    current_x = start_x;
    current_y = start_y;
    *selected_x_ptr = start_x;
    *selected_y_ptr = start_y;
    /* Original 080a13c4..13da captures these real projection inputs
       before traversal; their signed consumers occur after traversal. */
    projected_x_shifted = (u32)start_x_byte << 24;
    projected_y_shifted = (u32)start_y_byte << 24;
    geometry_shifted = (u32)geometry_arg << 16;
    __asm__("" : "+r"(projected_x_shifted), "+r"(projected_y_shifted),
                   "+r"(geometry_shifted));
    shifted_limit = (s32)(limit_byte << 24);
    __asm__("" : "+r"(shifted_limit));
    candidate_base = candidate_pair;
    __asm__("" : "+r"(candidate_base));
    for (;;) {
        displacement = current_x - start_x;
        if (displacement < 0)
            displacement = -displacement;
        i = current_y - start_y;
        if (i < 0)
            i = -i;
        if (displacement + i > signed_limit)
            break;
        *selected_x_ptr = current_x;
        *selected_y_ptr = current_y;
        if (current_x == target_x && current_y == target_y)
            break;
        if (abs_x >= abs_y) {
            current_x += x_step;
            error -= minor;
            if (error < 0) {
                error += major;
                current_y += y_step;
            }
        } else {
            current_y += y_step;
            error -= minor;
            if (error < 0) {
                error += major;
                current_x += x_step;
            }
        }
    }

    projected_start = (s32)(Call_08099c1c(object_a, projected_x_shifted >> 24, projected_y_shifted >> 24) << 20) >> 16;
    projected_selected = (s32)(Call_08099c1c(object_b, (s8)(*selected_x_ptr), (s8)(*selected_y_ptr)) << 20) >> 16;
    Call_080a0bb8(context, (projected_x_shifted >> 24) * 32 + 16, projected_start,
                  (projected_y_shifted >> 24) * 32 + 16, (s16)((*selected_x_ptr) * 32 + 16),
                  projected_selected, (s16)((*selected_y_ptr) * 32 + 16),
                  ((shifted_limit >> 24)) * 32, geometry_shifted >> 16,
                  path_arg, shared_arg);

    candidate_base[0] = 0;
    candidate_base[1] = 0;
    candidate_count = SHALF(context, 72);
    candidate_cursor = candidate_base;
    for (i = 0; i < candidate_count; i++) {
        *(u16 *)(context + 76) = 0;
        candidate_results[i] =
            Call_080a0dec(context, object_a, i, 0x10000,
                          candidate_cursor, candidate_arg, shared_arg);
        ++candidate_cursor;
        candidate_count = SHALF(context, 72);
    }

    candidate_count = SHALF(context, 72);
    if (candidate_count > 0) {
        if (candidate_base[0] != 0) {
            if (candidate_base[1] == 0) {
                first_class = Call_080c8240((u8 *)WORD(object_b, 0));
                second_class = Call_080c8240((u8 *)WORD((u8 *)candidate_base[0], 0));
                if ((u8)first_class != (u8)second_class &&
                    SHALF(context, 72) > 1)
                    selection = 1;
            } else if (candidate_base[0] != candidate_base[1]) {
                if (candidate_base[0] == (u32)object_b) {
                    selection = 0;
                } else if (candidate_base[1] == (u32)object_b) {
                    selection = 1;
                } else {
                    first_class = Call_080c8240((u8 *)WORD(object_b, 0));
                    second_class = Call_080c8240((u8 *)WORD((u8 *)candidate_base[0], 0));
                    if ((u8)first_class == (u8)second_class) {
                        selection = 0;
                    } else {
                        first_class = Call_080c8240((u8 *)WORD(object_b, 0));
                        second_class = Call_080c8240((u8 *)WORD((u8 *)candidate_base[1], 0));
                        if ((u8)first_class == (u8)second_class)
                            selection = 1;
                        else
                            selection = (s32)(s16)((s16)Call_08002804() % 2);
                    }
                }
            }
        } else if (candidate_base[1] != 0) {
            first_class = Call_080c8240((u8 *)WORD(object_b, 0));
            second_class = Call_080c8240((u8 *)WORD((u8 *)candidate_base[1], 0));
            if ((u8)first_class == (u8)second_class)
                selection = 1;
        }
    }

    *output_b = candidate_results[selection];
    *output_a = candidate_base[selection];
    return selection;
}
