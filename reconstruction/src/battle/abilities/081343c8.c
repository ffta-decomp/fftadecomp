/* Retained native reconstruction from the original O2-REFILL51-017;
 * declarations preserve the checked unit-rule ABI. */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed short s16;
typedef signed int s32;

/* Definition records are 16 bytes at the observed caller. Only these fields
 * participate in this predicate; the remaining fields keep neutral names. */
typedef struct AbilityRule {
    u8 field_00[4];
    u8 kind;
    u8 parameters[7];
    u8 field_0c[4];
} AbilityRule;
typedef struct BattleActionMemory {
    u8 field_0000[0x3c24];
    u32 flags;
    u8 field_3c28[6];
    u16 ability;
} BattleActionMemory;
extern BattleActionMemory gBattleActionMemory;
extern const u8 gSimulatedStatusIds[21];
extern const AbilityRule gSpecialTargetClassRule;
typedef void (*UnitCopy)(void *, const void *, u32);
extern UnitCopy gCopyBytes;
extern int UnitField19IsZero(const u8 *);
extern u8 UnitStateE8HasBit6(const u8 *);
extern u32 ReadUnitField(const u8 *, u8);
extern u32 GetUnitProperty(const u8 *, u8);
extern u32 FindSelectedAbilityGroupValue(const u8 *, u16);
extern u32 GetAbilityProperty(u16, u8);
extern u32 GetItemProperty(u16, u8);
extern u32 GetEquipmentItemsForUnit(const u8 *, u16 *);
extern u8 UnitField03InRange6To18(const u8 *);
extern u8 *AllocateBattleMemory(u32);
extern void FreeBattleMemory(void *);
extern u8 EvaluateCopiedUnitStatus(u8 *, u8 *, u16, u16, s32, u8);
typedef char AbilityRuleSize[(sizeof(AbilityRule)==16)?1:-1];
typedef char ActionFlagsOffset[((u32)&((BattleActionMemory *)0)->flags==0x3c24)?1:-1];
typedef char ActionAbilityOffset[((u32)&((BattleActionMemory *)0)->ability==0x3c2e)?1:-1];

/* Same byte bit-set ABI as the exact adjacent 081342CC consumer. */
static inline u8 TestRuleStatusBit(const u8 *bits, s32 bit)
{
    s32 byte_index = bit >> 3;
    s32 bit_index = bit & 7;

    return (bits[byte_index] >> bit_index) & 1;
}

/* Original kind3 shares one direct property-query BL among four prepared
 * argument arms. Model that real call as a bounded 4-byte primitive: the
 * pinned compiler otherwise inserts a non-emitting USE(0) at only the first
 * ordinary CALL_INSN block end, preventing the native tail sharing.
 * All input values, returned value and call-clobbered state are explicit. */
static inline u32 QueryRuleAbilityProperty(u16 ability, u8 property)
{
    register u32 result asm("r0") = ability;
    register u32 selector asm("r1") = property;
    asm("bl GetAbilityProperty"
        : "+r"(result), "+r"(selector)
        :
        : "r2", "r3", "r12", "lr", "cc", "memory");
    return result;
}

/* Seven alternatives share the rule kind. Most kinds accept on the first
 * matching parameter; kind 20 instead rejects a match and accepts exhaustion.
 * Simulated effects run on fresh copies, retaining the original copy/free order. */
u8 CoreFrontier_001343C8(const u8 *actor, const u8 *target, u16 ability,
                         u8 action_flag, u8 phase, u16 signed_amount,
                         const u8 *status_mask, const AbilityRule *rule)
{
    u16 equipment[2];
    u16 effect_equipment[2];
    u16 scanned_equipment[2];
    u8 alternative;
    u32 group;
    u32 threshold;
    u32 condition;
    register u32 flag_condition asm("r1");
    register u32 threshold_phase asm("r2");
    register u8 *threshold_base asm("r0");
    register u32 threshold_alternative asm("r6");
    u8 *threshold_parameter;
    s32 equipment_count, index;
    u32 status_index;
    u8 status_found, target_class;

    if ((u8)UnitField19IsZero(actor))
        goto reject;
    if (UnitStateE8HasBit6(actor))
        goto reject;
    for (alternative = 0; alternative <= 6; ++alternative) {
        switch (rule->kind) {
        case 1:
        case 20:
            if (phase)
                goto reject;
            if (!ability) {
                group = 65535;
            } else {
                if (!rule->parameters[alternative])
                    break;
                ReadUnitField(actor, 4);
                GetUnitProperty(actor, 12);
                group = (u16)FindSelectedAbilityGroupValue(actor, ability);
                if (!group)
                    group = 65535;
            }
            if (group != rule->parameters[alternative])
                break;
            if (rule->kind == 1)
                return 1;
reject:
            return 0;
        case 2:
            if (phase)
                goto reject;
            if (!ability)
                break;
            if (!rule->parameters[alternative])
                break;
            if (GetAbilityProperty(ability, 1) == rule->parameters[alternative])
                return 1;
            break;
        case 3: {
            if (phase)
                goto reject;
            if (!ability)
                break;
            switch (rule->parameters[alternative]) {
            case 1:
                condition = QueryRuleAbilityProperty(ability, 12);
test_condition:
                if (condition)
                    return 1;
                continue;
            case 2:
                condition = QueryRuleAbilityProperty(ability, 13);
                goto test_condition;
            case 3:
                condition = QueryRuleAbilityProperty(ability, 14);
                goto test_condition;
            case 4:
                condition = QueryRuleAbilityProperty(ability, 15);
                goto test_condition;
            default: continue;
            }
        }
        case 4:
            if (phase)
                goto reject;
            flag_condition = action_flag;
flag_test:
            /* Exact observed two-input R1 predicate, always defined. */
            /* The shared numeric flag is only read at this boundary; the
             * actual AND/argument load already defined its full word. */
            asm("" : : "r"(flag_condition));
            /* This shared numeric flag test has a direct edge to the
             * common success block; it has no local result definition. */
            if (flag_condition != 0)
                goto flag_accept;
            goto reject;
        case 5:
            /* The real R2 phase word dies at this comparison, before the
             * parameter address and all subsequent helper calls. */
            threshold_phase = phase;
            asm("" : "+r"(threshold_phase));
            if (!threshold_phase)
                goto reject;
            /* Native forms the field base in R0 before loading the actual
             * ordinal in R6; only the resulting pointer survives the call. */
            threshold_base = (u8 *)rule->parameters;
            asm("" : "+r"(threshold_base));
            threshold_alternative = alternative;
            asm("" : "+r"(threshold_alternative));
            threshold_parameter = threshold_base + threshold_alternative;
            if (!*threshold_parameter)
                break;
            threshold = ReadUnitField(actor, 20) * *threshold_parameter / 100;
            { if (ReadUnitField(actor, 19) >= threshold) goto flag_accept; goto reject; }
        case 6: {
            register u32 action_phase asm("r0") = phase;
            /* The real phase copy ends at this terminal-arm comparison. */
            asm("" : : "r"(action_phase));
            if (action_phase)
                goto reject;
            if (action_flag != ((gBattleActionMemory.flags >> 1) & 1))
                goto reject;
            { if (ability == gBattleActionMemory.ability) goto flag_accept; goto reject; }
        }
        case 7:
            if (phase || action_flag)
                goto reject;
            if (ability == 0)
                goto flag_accept;
            goto reject;
        case 8:
            if (phase || !ability)
                goto reject;
            { if ((GetAbilityProperty(ability, 7) & ~64u) > 1) goto flag_accept; goto reject; }
        case 9:
            if (phase || !ability)
                goto reject;
            flag_condition = GetAbilityProperty(ability, 7) & 64;
            goto flag_test;
        case 10: {
            const u8 *parameter_address;
            const u8 *parameter_base;
            if (phase)
                goto reject;
            parameter_base = rule->parameters;
            /* Native base+5 precedes the outer ordinal load. */
            asm("" : "+l"(parameter_base));
            parameter_address = parameter_base + alternative;
            /* This real byte address survives the equipment/property calls. */
            asm("" : "+l"(parameter_address));
            if (!*parameter_address)
                break;
            if (ability && !GetAbilityProperty(ability, 3))
                break;
            equipment_count = GetEquipmentItemsForUnit(actor, equipment);
            if (!equipment_count)
                goto reject;
            for (index = 0; index < equipment_count; ++index)
                if (GetItemProperty(equipment[index], 3) == *parameter_address)
                    return 1;
            break;
        }
        case 11:
            if (phase || (s16)signed_amount <= 0)
                goto reject;
            { if (rule->parameters[alternative] > (s16)signed_amount) goto flag_accept; goto reject; }
        case 12:
            if (phase || (s16)signed_amount <= 0)
                goto reject;
            { if (rule->parameters[alternative] < (s16)signed_amount) goto flag_accept; goto reject; }
        case 13:
            if (phase || (s16)signed_amount >= 0)
                goto reject;
            { if (rule->parameters[alternative] > -(s16)signed_amount) goto flag_accept; goto reject; }
        case 14:
            if (phase || (s16)signed_amount >= 0)
                goto reject;
            { if (rule->parameters[alternative] < -(s16)signed_amount) goto flag_accept; goto reject; }
        case 15: {
            u8 result;
            u8 *actor_copy, *target_copy;

            if (phase || !ability)
                goto reject;
            if (!rule->parameters[alternative])
                break;
            status_found = 0;
            for (status_index = 0; status_index <= 20; ++status_index)
                status_found |= gSimulatedStatusIds[status_index] == rule->parameters[alternative];
            if (status_found && actor == target)
                break;
            if (status_mask) {
                s32 bit = rule->parameters[alternative];
                s32 byte_index = bit >> 3;
                s32 bit_index = bit & 7;
                s32 shifted = status_mask[byte_index] >> bit_index;
                {
                    /* Native kind15 defines its one in R1 only after the
                     * byte-address is dead; kind16 uses a separate R3 mask. */
                    register u32 one asm("r1") = 1;
                    asm("" : "+r" (one));
                    condition = shifted & one;
                }
                goto test_condition;
            }
            if (!GetEquipmentItemsForUnit(actor, effect_equipment))
                effect_equipment[0] = (u16)(u32)status_mask;
            actor_copy = AllocateBattleMemory(264);
            target_copy = AllocateBattleMemory(264);
            gCopyBytes(actor_copy, actor, 264);
            gCopyBytes(target_copy, target, 264);
            result = EvaluateCopiedUnitStatus(actor_copy, target_copy, ability,
                        effect_equipment[0], rule->parameters[alternative], (u8)(u32)status_mask);
            FreeBattleMemory(target_copy);
            FreeBattleMemory(actor_copy);
            if (result)
                return 1;
            break;
        }
        case 16: {
            u8 result;
            u32 simulation_index;
            /* Native kind16 keeps this actual 264B quantity in R4 through
             * both allocations and each pair of copy callbacks. */
            register u32 copy_byte_count asm("r4");
            UnitCopy *copy_cell;
            u8 *actor_copy, *target_copy;

            if (phase || !ability)
                goto reject;
            if (status_mask) {
                for (status_index = 0; status_index <= 20; ++status_index) {
                    if (TestRuleStatusBit(status_mask, gSimulatedStatusIds[status_index]))
                        return 1;
                }
                goto reject;
            }
            if (!GetEquipmentItemsForUnit(actor, scanned_equipment))
                scanned_equipment[0] = phase;
            /* Same actual 264B word feeds allocation and both copies. */
            copy_byte_count = 264;
            asm("" : "+l"(copy_byte_count));
            actor_copy = AllocateBattleMemory(copy_byte_count);
            target_copy = AllocateBattleMemory(copy_byte_count);
            simulation_index = 0;
            copy_cell = &gCopyBytes;
            /* Original saves the cell address; its contents are reloaded
             * independently for each callback, preserving mutation visibility. */
            asm("" : "+r"(copy_cell));
simulate_status:
            (*copy_cell)(actor_copy, actor, copy_byte_count);
            (*copy_cell)(target_copy, target, copy_byte_count);
            {
                register u32 normalized_result asm("r0") = EvaluateCopiedUnitStatus(
                    actor_copy, target_copy, ability, scanned_equipment[0],
                    gSimulatedStatusIds[simulation_index], 0);
                /* Original promotes the byte-return in R0 before its genuine
                 * saved-result copy; input-only preserves the 0..255 fact. */
                asm("" : : "r"(normalized_result));
                result = normalized_result;
            }
            if (result)
                goto simulation_done;
            ++simulation_index;
            if (simulation_index <= 20)
                goto simulate_status;
simulation_done:;
            FreeBattleMemory(target_copy);
            FreeBattleMemory(actor_copy);
            { if (result != 0) goto flag_accept; goto reject; }
        }
        case 17:
            if (phase || actor == target || (s16)signed_amount < 0)
                goto reject;
            if (ability && !GetAbilityProperty(ability, 16))
                goto reject;
            if (rule == &gSpecialTargetClassRule)
                { if (UnitField03InRange6To18(target) != 0) goto flag_accept; goto reject; }
            if (!rule->parameters[alternative])
                break;
            target_class = ReadUnitField(target, 3);
            switch (ReadUnitField(target, 1)) {
            case 3: case 4: case 13: target_class = 1; break;
            case 8: case 11: target_class = 5; break;
            case 9: case 10: target_class = 3; break;
            case 12: target_class = 4; break;
            }
            if (target_class == rule->parameters[alternative])
                return 1;
            break;
        case 19:
            if (phase)
                goto reject;
            break;
        }
    }
    { if (rule->kind == 20) return 1; goto reject; }

flag_accept:
    return 1;
}
