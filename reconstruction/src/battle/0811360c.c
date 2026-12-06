typedef unsigned char u8;typedef unsigned short u16;typedef unsigned int u32;typedef signed short s16;typedef signed int s32;
typedef struct AuthoredLayerRampEvent {u16 phase,unknown2;void *word4;u32 opaque8[5];} AuthoredLayerRampEvent;
typedef struct AuthoredLayerCoordinateRamp {u16 value;s16 remaining,error;u16 step,period,magnitude;} AuthoredLayerCoordinateRamp;
typedef struct AuthoredLayerRampWork {u32 unknown0[2];void *opaque,*sprite,*auxiliary,*first_palette,*second_palette;AuthoredLayerCoordinateRamp ramp;void *stage;} AuthoredLayerRampWork;
void *CreateDefinitionResourceObject(const void*,u16,u16,u16,u16,u8,u8,u32) __asm__("RetailCall_080d5cc0");
void SetDefinitionObjectByte25(void*,u16) __asm__("RetailCall_08011100");
u32 GetDisplayShadowLowBitMaskA(u8) __asm__("RetailCall_080035d0");
u32 GetDisplayShadowHighBitMask(u8) __asm__("RetailCall_080035a8");
void BiosCpuSet(const void*,void*,u32) __asm__("RetailCall_0814186c");
void ConfigureDefinitionBackground(const void*,u8,u8,u8,u16,u16) __asm__("RetailCall_080d7220");
void *CreateDefinitionAuxiliaryTask(const void*,void*) __asm__("RetailCall_080d3e9c");
void *CreateDefinitionPaletteTask(const void*,void*) __asm__("RetailCall_080d4704");
void InitializeDefinitionRamp(AuthoredLayerCoordinateRamp*,s32,s32,u16) __asm__("RetailCall_080e0608");
void *CreateDefinitionStageTask(const void*,u8,u16,u16,void*) __asm__("RetailCall_080dfd8c");
void AdvanceDefinitionRamp(AuthoredLayerCoordinateRamp*) __asm__("RetailCall_080e064c");
void ApplyDefinitionBackgroundOffset(const void*,u8,u16,s32) __asm__("RetailCall_080d7468");
u32 IsDefinitionRampComplete(const AuthoredLayerCoordinateRamp*) __asm__("RetailCall_080e0690");
void *PollAndReleaseDefinitionPaletteTask(void*) __asm__("RetailCall_080d4774");
void *PollAndReleaseDefinitionTask(void*) __asm__("RetailCall_080d3f08");
void UnlinkDefinitionObject(void*) __asm__("RetailCall_08011428");
s32 StepAuthoredLayerRampAndTaskCleanup(void*,AuthoredLayerRampEvent*,AuthoredLayerRampWork*) __asm__("RemainingBand43_0011360C");

enum AuthoredLayerRampPhase {
    LAYER_RAMP_CREATE_OBJECT = 0,
    LAYER_RAMP_IDLE = 1,
    LAYER_RAMP_DONE = 2,
    LAYER_RAMP_START_TASKS = 256,
    LAYER_RAMP_POLL_PALETTES = 257,
    LAYER_RAMP_RELEASE_AUXILIARY = 258
};

extern const u8 gAuthoredRampObjectDefinition[];
extern const u8 gAuthoredRampBackgroundDefinition[];
extern const u8 gAuthoredRampAuxiliarySequence[];
extern const u8 gAuthoredRampFirstPaletteSequence[];
extern const u8 gAuthoredRampSecondPaletteSequence[];
extern const u8 gAuthoredRampStageSequence[];
extern u16 gAuthoredRampPaletteFillDestination[];

typedef char AuthoredRampValueOffset[((u32)&((AuthoredLayerRampWork *)0)->ramp.value == 28) ? 1 : -1];

extern volatile u8 AuthoredRampDisplay[];
#define CONTROL (*(volatile u16*)AuthoredRampDisplay)
/* Authored resource ramp; keep actual phase and returned cleanup snapshots. */
s32 StepAuthoredLayerRampAndTaskCleanup(void *parent,AuthoredLayerRampEvent *event,AuthoredLayerRampWork *work)
{
    u16 palette_fill;
    register u32 phase asm("r4")=event->phase;
    /* Actual captured phase remains live through phase0 calls and fill storage. */
    asm("" : "+r"(phase));
    switch((s32)phase) {
    case LAYER_RAMP_CREATE_OBJECT:
        work->opaque=event->word4;
        work->sprite=CreateDefinitionResourceObject(gAuthoredRampObjectDefinition,1,120,112,664,6,1,phase);
        SetDefinitionObjectByte25(work->sprite,2);
        AuthoredRampDisplay[68]=63&~GetDisplayShadowLowBitMaskA(2);
        AuthoredRampDisplay[69]=63;
        /* Mixed island,12 instruction bytes: exactly one volatile H0 |= 0x8000.
           Base is unchanged; scratch R0/R1/R2, flags and H0 memory are modified. */
        asm volatile("ldrh r1,[%0]\n"
                     "mov r2,#128\n"
                     "lsl r2,r2,#8\n"
                     "add r0,r2,#0\n"
                     "orr r0,r1\n"
                     "strh r0,[%0]\n"
                     : : "r"(AuthoredRampDisplay) : "r0","r1","r2","cc","memory");
        palette_fill=phase;
        BiosCpuSet(&palette_fill,gAuthoredRampPaletteFillDestination,0x01000010);
        break;
    case LAYER_RAMP_IDLE: break;
    case LAYER_RAMP_START_TASKS:
        ConfigureDefinitionBackground(gAuthoredRampBackgroundDefinition,0,2,0,0,0);
        work->auxiliary=CreateDefinitionAuxiliaryTask(gAuthoredRampAuxiliarySequence,parent);
        work->first_palette=CreateDefinitionPaletteTask(gAuthoredRampFirstPaletteSequence,parent);
        work->second_palette=CreateDefinitionPaletteTask(gAuthoredRampSecondPaletteSequence,parent);
        InitializeDefinitionRamp(&work->ramp,0,-1,5);
        work->stage=CreateDefinitionStageTask(gAuthoredRampStageSequence,1,4,0,parent);
        event->phase++;
        break;
    case LAYER_RAMP_POLL_PALETTES:
        AdvanceDefinitionRamp(&work->ramp);
        ApplyDefinitionBackgroundOffset(gAuthoredRampBackgroundDefinition,2,0,(s16)work->ramp.value);
        if((u8)IsDefinitionRampComplete(&work->ramp)!=0) {
            register s32 ramp_start asm("r1");
            /* Mixed island,4 instruction bytes: signed H28 read, original R2 index.
               Read exactly work->ramp.value; output is genuinely instruction-defined. */
            asm volatile("mov r2,#28\nldrsh %0,[%1,r2]"
                         : "=r"(ramp_start) : "r"(work),"m"(work->ramp.value) : "r2","cc");
            InitializeDefinitionRamp(&work->ramp,ramp_start,(s16)(work->ramp.value-1),5);
        }
        work->first_palette=PollAndReleaseDefinitionPaletteTask(work->first_palette);
        if(work->first_palette!=0) break;
        work->second_palette=PollAndReleaseDefinitionPaletteTask(work->second_palette);
        if(work->second_palette!=0) break;
        event->phase++;
        break;
    case LAYER_RAMP_RELEASE_AUXILIARY: {
        void *completed=PollAndReleaseDefinitionTask(work->auxiliary);
        work->auxiliary=completed;
        if(completed!=0) break;
        UnlinkDefinitionObject(work->sprite);
        work->sprite=completed;
        {
            u32 mask=GetDisplayShadowHighBitMask(2);
            u32 retained_control=CONTROL&~mask;
            register u32 final_zero asm("r3");
            /* Mixed island,2 instruction bytes: define actual zero after BIC,
               preserving the initialized control working value through this phase. */
            asm volatile("mov %0,#0" : "=r"(final_zero) : "r"(retained_control) : "cc");
            {
                register u32 final_mask asm("r0")=0x7fff;
                /* Actual full-word mask working value, consumed once after zero. */
                asm("" : "+r"(final_mask));
                CONTROL=retained_control&final_mask;
            }
            AuthoredRampDisplay[74]=final_zero;
        }
        event->phase=LAYER_RAMP_DONE;
        break;
    }
    }
    return 0;
}
