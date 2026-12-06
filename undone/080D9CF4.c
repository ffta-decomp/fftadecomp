typedef unsigned char u8;
typedef unsigned short u16;
typedef signed short s16;
typedef signed int s32;

typedef unsigned int u32;

typedef struct SceneTask SceneTask;
typedef struct PolygonTask PolygonTask;

struct WindowEvent {
    u16 phase;
    u8 reserved[18];
    u16 center_x;
    u16 center_y;
    u16 mode;
};

struct WindowWork {
    u16 center_x;
    u16 center_y;
    u16 angle_a;
    u16 angle_b;
    u8 speed_countdown;
    u8 speed;
    u8 mode;
    u8 reverse;
    PolygonTask *first;
    PolygonTask *second;
};

struct Triangle {
    u16 anchor_x;
    u16 anchor_y;
    u16 edge_a_x;
    u16 edge_a_y;
    u16 edge_b_x;
    u16 edge_b_y;
};

extern s32 RetailCall_08007a60(u32 angle);
extern s32 RetailCall_08007a4c(u32 angle);
extern s32 RetailCall_08141870(s32 numerator, s32 divisor);
extern PolygonTask *RetailCall_080dab84(s32 lane, s32 argument1, s32 argument2, SceneTask *parent);
extern void RetailCall_080dadfc(PolygonTask *polygon);
extern void RetailCall_080dad74(PolygonTask *polygon, struct Triangle *points);
extern void RetailCall_080d9b98(PolygonTask *polygon);
extern PolygonTask *RetailCall_080d9b64(PolygonTask *polygon);

#define ADVANCE_SECOND_ANGLE(state) do { \
    register u32 angle __asm__("r0") = (state)->angle_b; \
    register u32 speed __asm__("r3") = (state)->speed; \
    __asm__ volatile("" : "+r"(angle), "+r"(speed)); \
    (state)->angle_b = angle + speed; \
} while (0)

#define REVERSE_ANGLE(value) ({ \
    register u32 complemented __asm__("r0") = ~(u32)(value); \
    __asm__ volatile("" : "+r"(complemented)); \
    (u8)(complemented + 1); \
})

#define SCALE_SAMPLE(raw_value, right_shift) ({ \
    register s32 sample __asm__("r0") = (s32)((u32)(raw_value) << 16) >> (right_shift); \
    __asm__ volatile("" : "+r"(sample)); \
    sample; \
})

#define SCALE_PRIMARY_AXIS(raw_value, right_shift, factor_shift, register_name) ({ \
    register s32 sample __asm__("r0") = SCALE_SAMPLE(raw_value, right_shift); \
    register s32 accumulator __asm__(register_name) = sample; \
    __asm__ volatile("" : "+r"(sample), "+r"(accumulator)); \
    sample *= 1 << (factor_shift); \
    __asm__ volatile("" : "+r"(sample)); \
    accumulator += sample; \
    __asm__ volatile("" : "+r"(accumulator)); \
    accumulator; \
})

#define SCALE_SECONDARY_X(raw_value, right_shift, factor_shift) ({ \
    register s32 shifted_bits __asm__("r0") = (s32)((u32)(raw_value) << 16); \
    register s32 partial __asm__("r7"); \
    __asm__ volatile("asr %1, %0, #" #right_shift "\n\t" \
                     "lsl %0, %1, #" #factor_shift "\n\t" \
                     "add %1, %1, %0\n\t" \
                     "add %0, %1, #0" \
                     : "+l"(shifted_bits), "=&l"(partial) \
                     : : "cc"); \
    shifted_bits; \
})

#define DIVIDE_DISPLACEMENT(value) ({ \
    register s32 numerator __asm__("r0") = (value); \
    register s32 denominator __asm__("r1") = 128; \
    __asm__ volatile("" : "+r"(denominator) : "r"(numerator)); \
    RetailCall_08141870(numerator, denominator << 1); \
})

s32 RemainingBand43_000D9CF4(SceneTask *parent, struct WindowEvent *event,
                            struct WindowWork *incoming_work)
{
    struct Triangle triangle;
    struct WindowEvent *volatile retained_event = event;
    register struct WindowWork *work __asm__("r4") = incoming_work;

    __asm__ volatile("" : "+r"(work) : "m"(retained_event));
    switch (event->phase) {
    case 0: {
        const struct WindowEvent *initial = retained_event;

        work->center_x = initial->center_x;
        work->center_y = initial->center_y;
        work->mode = initial->mode;
        break;
    }
    case 0x100:
        work->angle_a = 160;
        work->angle_b = 160;
        work->speed_countdown = 4;
        work->speed = 1;
        work->first = RetailCall_080dab84(0, 0, 0, parent);
        work->second = RetailCall_080dab84(1, 0, 0, parent);
        work->angle_a += 4;
        ADVANCE_SECOND_ANGLE(work);
        goto advance_phase;
    case 0x101: {
        s32 dx_a;
        s32 dy_a;
        s32 dx_b;
        register s32 dy_b __asm__("r6");
        register s32 last_component __asm__("r6");
        register s32 last_scaled_part __asm__("r0");
        u8 angle_a;
        register u32 mode __asm__("r0");
        register u32 countdown __asm__("r0");
        register u32 angle_b __asm__("r9");
        register u32 angle_b_sample __asm__("r0");
        register u32 x __asm__("r2");
        register struct Triangle *first_endpoints __asm__("r1");
        u16 y;

        {
            /* The four native fallback values are defined together.  Separate
             * outputs preserve their real carriers without tying later C
             * displacement uses (including the R5 snapshot) to these registers. */
            register s32 zero_dx_a __asm__("r10");
            register s32 zero_dx_b __asm__("r7");
            register s32 zero_dy_a __asm__("r8");
            register s32 zero_dy_b __asm__("r6");
            __asm__ volatile("movs r0, #0\n\t"
                             "mov %0, r0\n\t"
                             "movs %1, #0\n\t"
                             "movs r1, #0\n\t"
                             "mov %2, r1\n\t"
                             "movs %3, #0"
                             : "=h"(zero_dx_a), "=l"(zero_dx_b),
                               "=h"(zero_dy_a), "=l"(zero_dy_b)
                             : : "r0", "r1", "cc");
            dx_a = zero_dx_a;
            dx_b = zero_dx_b;
            dy_a = zero_dy_a;
            dy_b = zero_dy_b;
        }
        __asm__ volatile("" : "+r"(dy_b));
        countdown = work->speed_countdown - 1;
        work->speed_countdown = countdown;
        __asm__ volatile("" : "+r"(countdown));
        if ((countdown << 24) == 0) {
            ++work->speed;
            work->speed_countdown = 4;
        }
        work->angle_a += 4;
        ADVANCE_SECOND_ANGLE(work);
        RetailCall_080dadfc(work->first);
        RetailCall_080dadfc(work->second);
        angle_a = work->angle_a;
        angle_b_sample = (u8)work->angle_b;
        __asm__ volatile("" : "+r"(angle_b_sample));
        angle_b = angle_b_sample;
        __asm__ volatile("" : "+r"(angle_b));
        if (work->reverse != 0) {
            register u32 complement_input __asm__("r1");

            angle_a = REVERSE_ANGLE(angle_a);
            complement_input = angle_b;
            __asm__ volatile("" : "+r"(complement_input));
            angle_b = REVERSE_ANGLE(complement_input);
            __asm__ volatile("" : "+r"(angle_b));
        }
        mode = work->mode;
        __asm__ volatile("" : "+r"(mode));
        if (mode == 0) {
            dx_a = DIVIDE_DISPLACEMENT(SCALE_PRIMARY_AXIS(RetailCall_08007a60(angle_a), 11, 2, "r10"));
            dy_a = DIVIDE_DISPLACEMENT(SCALE_PRIMARY_AXIS(RetailCall_08007a4c(angle_a), 11, 2, "r8"));
            dx_b = DIVIDE_DISPLACEMENT(SCALE_SECONDARY_X(RetailCall_08007a60(angle_b), 11, 2));
            last_component = (s32)((u32)RetailCall_08007a4c(angle_b) << 16) >> 11;
            __asm__ volatile("" : "+r"(last_component));
            last_scaled_part = last_component * 4;
            __asm__ volatile("" : "+r"(last_scaled_part) : "r"(last_component));
            goto divide_last;
        }
        if (mode == 1) {
            dx_a = DIVIDE_DISPLACEMENT(SCALE_PRIMARY_AXIS(RetailCall_08007a60(angle_a), 10, 1, "r10"));
            dy_a = DIVIDE_DISPLACEMENT(SCALE_PRIMARY_AXIS(RetailCall_08007a4c(angle_a), 10, 1, "r8"));
            dx_b = DIVIDE_DISPLACEMENT(SCALE_SECONDARY_X(RetailCall_08007a60(angle_b), 10, 1));
            last_component = (s32)((u32)RetailCall_08007a4c(angle_b) << 16) >> 10;
            __asm__ volatile("" : "+r"(last_component));
            last_scaled_part = last_component * 2;
            __asm__ volatile("" : "+r"(last_scaled_part) : "r"(last_component));
        divide_last:
            last_component += last_scaled_part;
            __asm__ volatile("" : "+r"(last_component));
            dy_b = DIVIDE_DISPLACEMENT(last_component);
            __asm__ volatile("" : "+r"(dy_b));
        }
        {
            register struct Triangle *anchors __asm__("r0") = &triangle;
            __asm__ volatile("" : "+r"(anchors));
            x = work->center_x;
            __asm__ volatile("" : "+r"(x));
            anchors->anchor_x = x;
            y = work->center_y;
            anchors->anchor_y = y;
        }
        first_endpoints = &triangle;
        __asm__ volatile("" : "+r"(first_endpoints));
        first_endpoints->edge_a_x = x - dx_a;
        first_endpoints->edge_a_y = y - dy_a;
        triangle.edge_b_x = x - dx_b;
        triangle.edge_b_y = y - dy_b;
        RetailCall_080dad74(work->first, first_endpoints);

        {
            register struct Triangle *for_x __asm__("r1") = &triangle;
            __asm__ volatile("" : "+r"(for_x));
            x = work->center_x;
            for_x->edge_a_x = x + dx_a;
        }
        {
            register struct Triangle *for_y __asm__("r3") = &triangle;
            __asm__ volatile("" : "+r"(for_y));
            y = work->center_y;
            for_y->edge_a_y = y + dy_a;
        }
        triangle.edge_b_x = x + dx_b;
        triangle.edge_b_y = y + dy_b;
        RetailCall_080dad74(work->second, &triangle);
        RetailCall_080d9b98(work->first);
        RetailCall_080d9b98(work->second);
        if (work->angle_b >= work->angle_a) {
        advance_phase: {
            register struct WindowEvent *active_event __asm__("r5") = retained_event;
            __asm__ volatile("" : "+r"(active_event));
            ++active_event->phase;
        }
        }
        break;
    }
    case 0x102: {
        PolygonTask *second;
        if (work->first)
            RetailCall_080dadfc(work->first);
        if (work->second)
            RetailCall_080dadfc(work->second);
        work->first = RetailCall_080d9b64(work->first);
        second = RetailCall_080d9b64(work->second);
        work->second = second;
        if (work->first == 0 && second == 0) {
            /* Original complete-phase value is defined before the pointer reload. */
            register u32 complete_phase __asm__("r0") = 2;
            __asm__ volatile("" : "+r"(complete_phase));
            retained_event->phase = complete_phase;
        }
        break;
    }
    }
    return 0;
}
