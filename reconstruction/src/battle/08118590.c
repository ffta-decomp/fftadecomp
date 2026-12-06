#include "abi/upstream/shubshub/headers-bad4d0d19d61/ffta.h" /* Imported from https://github.com/shubshub/fftadecomp; commit e1149cf7e771448e8d531abeded13923916237fc; src/08118590.c; SHA256 ece3e8efb27323c1e74e3a654116202b9e2d424828e560255b643a3da44d08c4; upstream contributors; original notices retained; no additional license grant inferred. */

/* Target: complete [0x08118590, 0x0811872A), 410 bytes, including two
 * literal words. */
typedef struct {
    s16 current;
    s16 remaining;
    s16 error;
    s16 step;
    s16 period;
    s16 distance;
} InterpolationState;

typedef struct { u16 phase; u16 unknown_2; const u8 *coordinate_source; } Event;
typedef struct {
    s16 x;
    s16 y;
    u16 timer;
    u16 unknown_6;
    void *object[3];
    InterpolationState motion[3];
    const void *coordinate_source;
} State;

extern const u8 gThreeObjectRiseResource[] __asm__("data_08501200");
extern void ReadRecordProjectedPosition(const u8 *, s16 *, s16 *) __asm__("func_080D8C58");
extern void *CreateDefinitionResourceObject(const void *, u16, s16, s16, u16, u8, u8, u32) __asm__("func_080D5CC0");
extern void SetDefinitionResourceFlag1Inverted(void *, u8) __asm__("func_0801115C");
extern void SetDefinitionResourceFlag8(void *, u8) __asm__("func_080111A8");
extern void InitializeDefinitionRamp(InterpolationState *, s16, s16, s16) __asm__("func_080E0608");
extern void AdvanceDefinitionRamp(InterpolationState *) __asm__("func_080E064C");
extern u8 IsDefinitionRampComplete(InterpolationState *) __asm__("func_080E0690");
extern void SetDefinitionResourceCoordinates(void *, s16, s16, s16) __asm__("func_080107D4");
extern void UnlinkAndClearDefinitionObjectArray(void **, u16) __asm__("func_080D5F74");

enum ThreeObjectRisePhase {
    THREE_OBJECT_RISE_CAPTURE_POSITION = 0,
    THREE_OBJECT_RISE_VERIFY_CLEAR = 1,
    THREE_OBJECT_RISE_CREATE = 0x100,
    THREE_OBJECT_RISE_UPDATE = 0x101,
    THREE_OBJECT_RISE_COMPLETE = 2
};

enum ThreeObjectRiseTimerEvent {
    THREE_OBJECT_RISE_FLAG1_CLEAR_TICK = 0x2C,
    THREE_OBJECT_RISE_FLAG8_CLEAR_TICK = 0x34
};

int StepThreeObjectRiseSequence(void *owner, Event *event, State *s) __asm__("func_08118590");
int StepThreeObjectRiseSequence(void *owner, Event *event, State *s)
{
    u8 i;
    u8 j;

    switch (event->phase) {
    case THREE_OBJECT_RISE_CAPTURE_POSITION:
        s->coordinate_source = event->coordinate_source;
        ReadRecordProjectedPosition(event->coordinate_source, &s->x, &s->y);
        break;
    case THREE_OBJECT_RISE_VERIFY_CLEAR:
        for (j = 0; j < 3; j++) {
            /* An object still set: the ROM spins here (b . at 0x081185E0). */
            if (s->object[j] != 0)
                for (;;)
                    ;
        }
        break;
    case THREE_OBJECT_RISE_CREATE:
        for (i = 0; i < 3; i++) {
            s->object[i] = CreateDefinitionResourceObject(gThreeObjectRiseResource, i, s->x, s->y,
                                         0x3E3, 6, 0, 0);
            SetDefinitionResourceFlag1Inverted(s->object[i], 0);
            SetDefinitionResourceFlag8(s->object[i], 1);
        }
        InitializeDefinitionRamp(&s->motion[0], 0, 0x54, 0x78);
        InitializeDefinitionRamp(&s->motion[1], 0, 0x3B, 0x78);
        InitializeDefinitionRamp(&s->motion[2], 0, 0x2A, 0x78);
        event->phase++;
        break;
    case THREE_OBJECT_RISE_UPDATE:
        for (i = 0; i < 3; i++) {
            AdvanceDefinitionRamp(&s->motion[i]);
            SetDefinitionResourceCoordinates(s->object[i], s->x, s->y - s->motion[i].current, 0);
        }
        s->timer++;
        if (s->timer == THREE_OBJECT_RISE_FLAG1_CLEAR_TICK) {
            for (i = 0; i < 3; i++)
                SetDefinitionResourceFlag1Inverted(s->object[i], 1);
        } else if (s->timer == THREE_OBJECT_RISE_FLAG8_CLEAR_TICK) {
            for (i = 0; i < 3; i++)
                SetDefinitionResourceFlag8(s->object[i], 0);
        }
        if (IsDefinitionRampComplete(&s->motion[0])) {
            UnlinkAndClearDefinitionObjectArray(s->object, 3);
            event->phase = THREE_OBJECT_RISE_COMPLETE;
        }
        break;
    }
    return 0;
}
