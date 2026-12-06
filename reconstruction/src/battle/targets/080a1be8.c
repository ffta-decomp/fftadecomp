typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;
typedef signed int s32;
enum DirectionChoiceInput {
    DIRECTION_CHOICE_CONFIRM = 1,
    DIRECTION_CHOICE_CANCEL = 2,
    DIRECTION_CHOICE_RIGHT = 0x10,
    DIRECTION_CHOICE_LEFT = 0x20,
    DIRECTION_CHOICE_UP = 0x40,
    DIRECTION_CHOICE_DOWN = 0x80
};
enum DirectionChoiceResult {
    DIRECTION_CHOICE_PENDING = -1,
    DIRECTION_CHOICE_CANCELLED = -2
};

typedef struct DirectionNode { u8 unknown_0[84]; u32 effect_target; } DirectionNode;
typedef struct DirectionChoice {
    DirectionNode *node;
    u8 direction, initial_direction, animation_offset, countdown, animation_step;
    u8 unknown_9;
    s16 x, height, y;
    u8 draw_enabled, unknown_17[3];
} DirectionChoice;
typedef char DirectionChoiceSize[(sizeof(DirectionChoice)==20)?1:-1];
typedef char DirectionChoiceCoordinates[((u32)&((DirectionChoice *)0)->x==10)?1:-1];
typedef char DirectionChoiceDraw[((u32)&((DirectionChoice *)0)->draw_enabled==16)?1:-1];
typedef char DirectionNodeTarget[((u32)&((DirectionNode *)0)->effect_target==84)?1:-1];
typedef void (*DirectionEffect)(u32 object, u32 enabled);
extern DirectionEffect DirectionEffectSlot;
extern const void *const DirectionIndicatorLists[];
extern void ProjectDirectionCoordinates(s32 x,s32 height,s32 y,s16 *screen_x,s16 *screen_y);
extern void DrawDirectionIndicator(const void *list,s32 x,s32 y,u32 attributes,u32 attribute_12,u32 attribute_13,u32 mirror_x,u32 mirror_y,s32 tile_offset,u32 priority,u32 palette);
extern void ApplyDirectionToNode(DirectionNode *node,u32 code,s32 direction,u32 value);
extern void PlayDirectionSound(u32 sound);

s32 StepBattleDirectionChoice(
    DirectionChoice *choice, u32 input) __asm__("CoreFrontier_000A1BE8");
s32 StepBattleDirectionChoice(
    DirectionChoice *choice, u32 input)
{
    unsigned pressed = (u16)input;
    s16 screen_x, screen_y;
    s32 old_direction, next_direction;
    unsigned first_mask;
    int index;
    int countdown;
    void *node;

    ProjectDirectionCoordinates((s16)choice->x,
        (s16)choice->height, (s16)choice->y,
        &screen_x, &screen_y);
    screen_x = (s16)(screen_x - 4);
    screen_y = (s16)(screen_y - 8);
    if (choice->draw_enabled != 0) {
        for (index = 0; index < 4; ++index) {
            const void *list = DirectionIndicatorLists[index];
            DrawDirectionIndicator(list, screen_x, screen_y, 0,
                0, 0, 0, 0, index == (s8)choice->direction ? (s8)choice->animation_offset : 0, 0, 0);
        }
    }
    next_direction = (s8)choice->direction;
    first_mask = pressed & DIRECTION_CHOICE_DOWN;
    /* This first directional condition precedes the preserved old snapshot. */
    asm ("" : : "r" (first_mask));
    old_direction = next_direction;
    if (first_mask) next_direction = 0;
    if (pressed & DIRECTION_CHOICE_LEFT) next_direction = 1;
    if (pressed & DIRECTION_CHOICE_UP) next_direction = 2;
    if (pressed & DIRECTION_CHOICE_RIGHT) next_direction = 3;

    /* Confirmation precedes both cancellation and a pending direction write.
     * The final direction load is after the observable helper calls. */
    if (pressed & DIRECTION_CHOICE_CONFIRM) {
        PlayDirectionSound(100);
        DirectionEffectSlot(choice->node->effect_target, 0);
        return (s8)choice->direction;
    }
    if (pressed & DIRECTION_CHOICE_CANCEL) {
        node = choice->node;
        if (node != 0) {
            ApplyDirectionToNode(node, 0, (s8)choice->initial_direction, 0);
            choice->direction = choice->initial_direction;
        }
        PlayDirectionSound(104);
        DirectionEffectSlot(choice->node->effect_target, 0);
        return DIRECTION_CHOICE_CANCELLED;
    }
    if (next_direction != old_direction) {
        PlayDirectionSound(109);
        choice->direction = (u8)next_direction;
        node = choice->node;
        if (node != 0)
            ApplyDirectionToNode(node, 0, (s8)choice->direction, 0);
    }
    countdown = choice->countdown - 1;
    choice->countdown = countdown;
    if ((s8)countdown < 0) {
        unsigned step = choice->animation_step;
        int offset;
        register unsigned previous_offset asm ("r7");
        /* Current step is the actual fullword input of the reversal. */
        asm ("" : "+r" (step));
        previous_offset = choice->animation_offset;
        /* Original R7 snapshot is live only from the byte load to this sum. */
        asm ("" : "+r" (previous_offset));
        offset = step + previous_offset;
        choice->animation_offset = offset;
        if ((s8)step > 0) {
            if ((s8)offset > 3) {
                unsigned reversal;
                choice->animation_offset = 2;
                reversal = step | 255;
                /* Fullword reversal is the actual byte-store source. */
                asm ("" : "+r" (reversal));
                choice->animation_step = reversal;
            }
        } else if ((s8)offset < 0) {
            choice->animation_offset = 0;
            choice->animation_step = 1;
        }
        choice->countdown = 4;
    }
    return DIRECTION_CHOICE_PENDING;
}
