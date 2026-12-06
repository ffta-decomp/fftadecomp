#ifndef TARGET_EFFECT_RULE_INTERFACES_H
#define TARGET_EFFECT_RULE_INTERFACES_H
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;

typedef struct BattleUnit {
    u8 unknown_000[214];
    u16 field_d6;
    u8 unknown_0d8[30];
    u8 x;
    u8 y;
    u8 height;
} BattleUnit;
typedef struct EffectDescriptor {
    u8 field_00;
    u8 effect;
    u8 parameter_02;
    u8 parameter_03;
} EffectDescriptor;
typedef struct RuleWorkspace {
    u8 unknown_000[96];
    BattleUnit *actor;
    BattleUnit *target;
    u8 unknown_068[28];
    u8 mode;
    u8 unknown_085[11];
    EffectDescriptor *descriptor;
} RuleWorkspace;
typedef struct SaveStorage {
    u8 unknown_0000[0x3c33];
    u8 effect92_enabled;
} SaveStorage;
extern RuleWorkspace gRuleWorkspace;
extern SaveStorage gRuleSaveStorage;
typedef char UnitCoordinateOffset[((u32)&((BattleUnit *)0)->x == 246) ? 1 : -1];
typedef char DescriptorPointerOffset[((u32)&((RuleWorkspace *)0)->descriptor == 144) ? 1 : -1];

extern u32 RetailCall_0812f0d8(BattleUnit *,u16 *);
extern void RetailCall_0812f2a4(u32,u32,u32);
extern u32 RetailCall_0812ee98(BattleUnit *,u32);
extern u32 RetailCall_080ccd50(u32,u32);
extern u32 RetailCall_0812f0e4(BattleUnit *,s32,s32);
extern u32 RetailCall_0812e6a4(BattleUnit *);
extern void RetailCall_0812f34c(void *);
extern void RetailCall_0812f328(u32);
extern u32 RetailCall_08130fbc(void);
extern u32 RetailCall_0812f2cc(BattleUnit *,BattleUnit *,u32);
extern u32 RetailCall_08133a58(BattleUnit *,u32);
extern u32 RetailCall_0812f124(BattleUnit *);
extern u32 RetailCall_080cd8fc(BattleUnit *);
extern u32 RetailCall_08131474(void);
extern s32 RetailCall_0812dab8(BattleUnit *,BattleUnit *);
extern s32 RetailCall_0812d398(BattleUnit *,BattleUnit *,u32);
extern s32 RetailCall_0812daec(BattleUnit *,BattleUnit *,u32);
extern u32 RetailCall_0812c960(BattleUnit *);
extern u32 RetailCall_08130868(BattleUnit *,BattleUnit *);
extern s32 RetailCall_0812c8dc(BattleUnit *,BattleUnit *,u32,u32);
extern u32 RetailCall_0812f0cc(BattleUnit *,u16 *);
extern s32 RetailCall_0812d388(BattleUnit *,BattleUnit *);
extern s32 RetailCall_0812d5f4(BattleUnit *,BattleUnit *,u32,u32);
extern s32 RetailCall_0812da0c(BattleUnit *,BattleUnit *,u32);
extern s32 RetailCall_0812d99c(BattleUnit *,u32);
extern s32 RetailCall_0812d1dc(BattleUnit *,BattleUnit *,s32,s32,s32,s32,s32,u32);
extern s32 RetailCall_0812d358(BattleUnit *,BattleUnit *,u32);
extern s32 RetailCall_0812d2f0(BattleUnit *,BattleUnit *,u32);
extern s32 RetailCall_0812d7fc(BattleUnit *,BattleUnit *,u32,u32);
extern s32 RetailCall_0812d660(BattleUnit *,BattleUnit *,u32,u32);
extern s32 RetailCall_0812db5c(BattleUnit *,BattleUnit *,u32);
/* Address-only declarations; no emitted instructions. */
#endif
