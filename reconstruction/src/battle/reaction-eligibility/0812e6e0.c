typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;
typedef struct {u16 actor[2];u16 target[2];} EquipmentOutputs;
u32 GetEquipmentItemsForUnit(void *,u16 *) __asm__("ReactionPolicyCall_0812E55C");
u32 IsUnitStateEABit5Set(void *) __asm__("RetailCall_080cdaac");
u32 IsUnitStateE8Bit7Set(void *) __asm__("RetailCall_080cd944");
u32 UnitStateE8HasBit1(void *) __asm__("RetailCall_080cd8b4");
u32 IsUnitStateE8Bit3Set(void *) __asm__("RetailCall_080cd8e4");
u32 IsUnitStateE8Bit2Set(void *) __asm__("RetailCall_080cd8cc");
u32 GetAbilityProperty(u32,u32) __asm__("BattleRecordProperty_080CCD50");
u32 TestActionSimulationFeasible(void *,void *,u32) __asm__("ReactionPolicyCall_081306E0");
s32 EvaluateBattleActionEffectValue(void *,void *,u32,u32,u32,u32) __asm__("RetailCall_08130200");
u32 UnitField27HasBit15(void *) __asm__("RetailCall_080c8240");
u32 GetItemProperty(u32,u32) __asm__("RetailCall_080ca7a4");
s32 EvaluateBattleTargetGeometry(void *,u8,u8,u8,u8,u16,u8) __asm__("ReactionPolicyCall_0812E1A8");
u32 ReadUnitField(void *,u32) __asm__("RetailCall_080c7ea4");


u32 CanApplyBattleReaction(void *actor, void *target, u16 action, u16 reaction)
{
 /* These adjacent four-byte OUT objects preserve the original frame domain.
  * More than two qualifying items per collector is not proved safe. */
 EquipmentOutputs equipment;
 u32 accepted_value;
 u32 blocked_value;
 if (actor == target)
  goto rejected;
 __asm__("" : "+r" (actor));
 GetEquipmentItemsForUnit(actor, equipment.actor);
 {
  register void *equipment_unit __asm__("r0") = target;
  __asm__("" : "+r" (equipment_unit));
  GetEquipmentItemsForUnit(equipment_unit, equipment.target);
 }
 if (action == 0x109)
  goto rejected;
 switch (reaction) {
 case 1:
 case 2:
 case 3:
  if ((u8)IsUnitStateEABit5Set(target) != 0 && reaction == 2)
   goto rejected;
  if ((u8)IsUnitStateE8Bit7Set(target) != 0 && reaction == 3)
   goto rejected;
  if ((u8)UnitStateE8HasBit1(target) != 0 && reaction == 1)
   goto rejected;
  if (action != 0 && GetAbilityProperty(action, 17) != 0)
   goto rejected;
  if ((u8)TestActionSimulationFeasible(actor, target, action) == 0)
   goto rejected;
  if (action == 0x120)
   goto accepted;
  if (EvaluateBattleActionEffectValue(actor, target, action, equipment.actor[0], 0, 2) <= 0)
   goto rejected;
  goto accepted;
 case 4:
  {
   u32 actor_status_bit15;
   u32 target_status_bit15;
   if (action == 0)
    goto rejected;
   actor_status_bit15 = UnitField27HasBit15(actor);
   target_status_bit15 = UnitField27HasBit15(target);
   if ((u8)actor_status_bit15 == (u8)target_status_bit15)
    goto rejected;
   accepted_value = GetAbilityProperty(action, 27);
   goto nonzero_result;
  }
 case 5:
  if (action != 0)
   goto rejected;
accepted:
  return 1;
 case 6:
  {
   u8 category;
  if (equipment.actor[0] == 0)
   goto rejected;
  category = (u8)GetItemProperty(equipment.actor[0], 3);
  if ((u8)(category - 13) > 1)
   goto rejected;
  if (action == 0)
   goto accepted;
  if (GetAbilityProperty(action, 3) == 0)
   goto rejected;
  blocked_value = GetAbilityProperty(action, 17);
  __asm__("" : "+r" (blocked_value));
  if (blocked_value == 0) {
   __asm__ __volatile__(".L_reaction_case6_accept:");
   goto accepted;
  }
  goto rejected;
  }
 case 7:
  if (action != 0)
   goto rejected;
  {
   u32 target_x, target_y, actor_x;
   target_x = ((u8 *)target)[246];
   __asm__ __volatile__("" : : "r" (target_x));
   target_y = ((u8 *)target)[247];
   __asm__ __volatile__("" : : "r" (target_y));
   actor_x = ((u8 *)actor)[246];
   __asm__ __volatile__("" : : "r" (actor_x));
   accepted_value = EvaluateBattleTargetGeometry(target, target_x, target_y, actor_x,
                                 ((u8 *)actor)[247],
                                 ({ u16 *target_items = equipment.target;
                                    __asm__("" : "+l" (target_items));
                                    target_items[0]; }), 1);
   __asm__("" : "+r" (accepted_value));
  }
  goto nonzero_result;
 case 8:
 case 10:
  if (action != 0) {
   if (GetAbilityProperty(action, 29) == 0)
    goto rejected;
   if (GetAbilityProperty(action, 17) != 0)
    goto rejected;
  }
  if (actor == target)
   goto rejected;
  {
   u32 target_x, target_y, actor_x;
   target_x = ((u8 *)target)[246];
   __asm__ __volatile__("" : : "r" (target_x));
   target_y = ((u8 *)target)[247];
   __asm__ __volatile__("" : : "r" (target_y));
   actor_x = ((u8 *)actor)[246];
   __asm__ __volatile__("" : : "r" (actor_x));
   accepted_value = EvaluateBattleTargetGeometry(target, target_x, target_y, actor_x,
                                 ((u8 *)actor)[247],
                                 ({ u16 *target_items = equipment.target;
                                    __asm__("" : "+l" (target_items));
                                    target_items[0]; }), 1);
   __asm__("" : "+r" (accepted_value));
  }
  goto nonzero_result;
 case 9:
  if (action != 0)
   goto rejected;
  if (GetItemProperty(equipment.actor[0], 3) - 13 > 1)
   goto rejected;
  {
   u32 target_x, target_y, actor_x;
   target_x = ((u8 *)target)[246];
   __asm__ __volatile__("" : : "r" (target_x));
   target_y = ((u8 *)target)[247];
   __asm__ __volatile__("" : : "r" (target_y));
   actor_x = ((u8 *)actor)[246];
   __asm__ __volatile__("" : : "r" (actor_x));
   accepted_value = EvaluateBattleTargetGeometry(target, target_x, target_y, actor_x,
                                 ((u8 *)actor)[247], equipment.actor[0], 1);
   __asm__("" : "+r" (accepted_value));
  }
  goto nonzero_result;
 case 11:
  if (action == 0)
   goto rejected;
  if (GetAbilityProperty(action, 17) != 0)
   goto rejected;
  accepted_value = GetAbilityProperty(action, 26);
  goto nonzero_result;
 case 12:
  if (action != 0) {
   if (GetAbilityProperty(action, 29) == 0)
    goto rejected;
   if (GetAbilityProperty(action, 17) != 0)
    goto rejected;
  }
  if ((u8)TestActionSimulationFeasible(actor, target, action) == 0)
   goto rejected;
  if (EvaluateBattleActionEffectValue(actor, target, action, equipment.actor[0], 0, 2) <= 0)
   goto rejected;
  blocked_value = IsUnitStateE8Bit2Set(target) << 24;
  goto zero_result;
 case 13:
  if (ReadUnitField(target, 21) == 0)
   goto rejected;
  if (EvaluateBattleActionEffectValue(actor, target, action, equipment.actor[0], 0, 2) <= 0)
   goto rejected;
  if (action == 0)
   goto accepted;
  if (GetAbilityProperty(action, 17) != 0)
   goto rejected;
  if ((u8)TestActionSimulationFeasible(actor, target, action) == 0)
   goto rejected;
  goto accepted;
nonzero_result:
  if (accepted_value == 0)
   goto rejected;
  goto accepted;
 case 14:
  {
   u32 rejected_state = (u8)IsUnitStateE8Bit3Set(target);
   if (rejected_state != 0)
    goto rejected;
   if ((u8)TestActionSimulationFeasible(actor, target, action) == 0)
    goto rejected;
   if (EvaluateBattleActionEffectValue(actor, target, action, equipment.actor[0], rejected_state, 2) <= 0)
    goto rejected;
   if (action == 0)
    goto accepted;
   if (GetAbilityProperty(action, 17) != 0)
    goto rejected;
   goto accepted;
  }
 case 15:
  if (action == 0)
   goto rejected;
  if (GetAbilityProperty(action, 28) == 0)
   goto rejected;
  blocked_value = GetAbilityProperty(action, 17);
  __asm__("" : "+r" (blocked_value));
zero_result:
  if (blocked_value != 0)
   goto rejected;
  goto accepted;
 default:
  goto rejected;
 }
rejected:
 return 0;
}
