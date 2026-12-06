#include "ffta/unsigned_types.h"
typedef signed short s16;
typedef signed int s32;
struct ContentRule {
    u8 definition_code;
    u8 selector;
    u8 required_low, required_high, required_value;
    u8 excluded_low, excluded_high, excluded_value;
};
struct DefinitionChoiceContext {
    u8 unknown_prefix[0x1199];
    u8 phase;
    u8 unknown_119a[0x11ab - 0x119a];
    u8 rule_count;
    u8 unknown_11ac[0x1350 - 0x11ac];
    const struct ContentRule *rules[64];
    u8 unknown_1450[8];
    const struct ContentRule *selected_rule;
};
struct DefinitionChoiceSave {
    u8 unknown_prefix[0x1f69];
    u8 scene_selector;
};
typedef char ContentRuleSize[(sizeof(struct ContentRule)==8)?1:-1];
typedef char ChoicePhaseOffset[((u32)&((struct DefinitionChoiceContext*)0)->phase==0x1199)?1:-1];
typedef char ChoiceCountOffset[((u32)&((struct DefinitionChoiceContext*)0)->rule_count==0x11ab)?1:-1];
typedef char ChoiceRulesOffset[((u32)&((struct DefinitionChoiceContext*)0)->rules==0x1350)?1:-1];
typedef char ChoiceSelectedOffset[((u32)&((struct DefinitionChoiceContext*)0)->selected_rule==0x1458)?1:-1];
extern struct DefinitionChoiceContext *gDefinitionChoiceContext;
extern struct DefinitionChoiceSave gDefinitionChoiceSave;
extern u8 gDefinitionDisplay[], gDefinitionSecondaryDisplay[];
extern void ResetDefinitionWindow(u8,u8,u8,u8);
extern void ConfigureDefinitionWindow(void*,u32,void*,s16,s16,u8);
extern u32 ResolveCurrentSceneSelector(u32);
extern u32 CollectEligibleContentRules(const struct ContentRule**,u32,u32);
extern void ResetDefinitionChooser(u8,u8);
extern void InitializeDefinitionChooser(u8);
extern void CopyDefinitionChoices(const struct ContentRule**,s32);
extern s16 PollDefinitionChooser(void);
extern u8 ReadDefinitionChoiceResult(void);
extern s16 ReadDefinitionSelectedIndex(void);
extern u32 CancelDefinitionChoice(void);
extern void OpenDefinitionDialog(void*,u8,u16,void*,void*,u16,u16,u8,u8,u16);
extern u32 PollDefinitionDialog(void);
extern void UnlockDefinitionProgressFlag(const u8*);
