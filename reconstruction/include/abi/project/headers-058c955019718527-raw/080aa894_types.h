typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;
typedef signed int s32;

/* Local physical views, not a complete actor or action-state definition. */
typedef struct {
    u8 unknown_00[8];
    u16 x, height, y;
    u8 unknown_0e[0x1f - 0x0e];
    s8 direction;
    u8 unknown_20[0x30 - 0x20];
    u32 flags;
} MotionActor;

typedef struct {
    s32 speed;
    s32 height;
    s32 target;
} VerticalMotion;

typedef struct {
    MotionActor *actor;
    VerticalMotion motion;
    u8 unknown_10[0x22 - 0x10];
    u16 delay;
    u8 unknown_24[0x36 - 0x24];
    u16 animation_frames[0];
    u8 frame_storage[6];
    u8 frame_index;
    u8 frame_count;
    s8 direction;
    u8 unknown_3f;
    u8 flags;
    u8 unknown_41[0xf4 - 0x41];
    s16 effect_x, effect_height, effect_y;
    u8 unknown_fa[2];
    u8 effect_kind, effect_parameter;
    u8 unknown_fe[0x132 - 0xfe];
    s8 step_x, step_y;
    u8 unknown_134[2];
    u16 target_x, target_y;
    u8 unknown_13a[2];
    u16 state;
    u8 unknown_13e[0x188 - 0x13e];
    u8 special_mode;
} MotionAction;

#define OFFSET(T, F) ((u32)&(((T *)0)->F))
typedef char ActorDirectionOffset[(OFFSET(MotionActor,direction)==31)?1:-1];
typedef char ActorFlagsOffset[(OFFSET(MotionActor,flags)==48)?1:-1];
typedef char MotionSize[(sizeof(VerticalMotion)==12)?1:-1];
typedef char CounterOffset[(OFFSET(MotionAction,delay)==34)?1:-1];
typedef char FrameBaseOffset[(OFFSET(MotionAction,animation_frames)==54)?1:-1];
typedef char FrameIndexOffset[(OFFSET(MotionAction,frame_index)==60)?1:-1];
typedef char DirectionOffset[(OFFSET(MotionAction,direction)==62)?1:-1];
typedef char FlagsOffset[(OFFSET(MotionAction,flags)==64)?1:-1];
typedef char EffectOffset[(OFFSET(MotionAction,effect_x)==244)?1:-1];
typedef char EffectKindOffset[(OFFSET(MotionAction,effect_kind)==252)?1:-1];
typedef char StepOffset[(OFFSET(MotionAction,step_x)==306)?1:-1];
typedef char TargetOffset[(OFFSET(MotionAction,target_x)==310)?1:-1];
typedef char StateOffset[(OFFSET(MotionAction,state)==316)?1:-1];
typedef char SpecialModeOffset[(OFFSET(MotionAction,special_mode)==392)?1:-1];

void WriteDirectionStep(s8 direction,s8 *x,s8 *y) __asm__("RetailCall_0809d66c");
void SetActionAnimation(MotionActor *actor,u16 action,s8 direction,u16 item) __asm__("RetailCall_0809836c");
s32 AdvanceMotionXY(MotionAction *action,s32 step) __asm__("RetailCall_080a9e6c");
void AdmitProjectedEffect(void *owner,s16 x,s16 height,s16 y,u8 kind,u8 parameter) __asm__("RetailCall_080e2c00");
void PlayActionSound(u32 sound) __asm__("RetailCall_08141520");
void EmitCoordinateEffect(u32 kind,s16 x,s16 height,s16 y,u32 effect) __asm__("RetailCall_080a92e4");
void PlayActionCue(u32 first,u32 second) __asm__("RetailCall_08141570");
void SelectActionFrame(u16 frame) __asm__("RetailCall_080a7ec4");
void SetActorDisplayFlags(MotionActor *actor,u32 clear,u32 set) __asm__("RetailCall_0809a570");
void CompareActorDirections(s32 first,s32 second,s8 *first_output,s8 *second_output) __asm__("RetailCall_080a8390");
u32 ActionRandom(void) __asm__("RetailCall_08002804");
s32 SignedRemainder(s32 value,s32 divisor) __asm__("RetailCall_08142950");
s32 QueryActionFrame(MotionActor *actor) __asm__("RetailCall_08099c34");
u32 ActionAnimationFinished(MotionActor *actor) __asm__("RetailCall_08099c64");
