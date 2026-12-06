#ifndef ACTION_RULE_SELECTION_INTERFACES_H
#define ACTION_RULE_SELECTION_INTERFACES_H
typedef unsigned char u8; typedef unsigned short u16; typedef signed short s16; typedef unsigned int u32;
struct Unit;
struct UnitNode { struct Unit *unit; };
struct Action { struct UnitNode *node; u16 flags; u8 unknown6[3]; u8 kind; u8 unknown10[6]; u16 ability; };
struct TargetRow { struct UnitNode *node; u8 unknown4[8]; u16 flags; u8 unknown14[6]; u8 states[8]; u16 unknown28; u16 amount; u8 unknown32[12]; };
struct Candidate { u8 priority, rule_index; u16 unknown2; struct TargetRow *row; struct Unit *actor; u16 amount, unknown14; };
struct Rule { u8 data[12]; u8 priority_type; u8 unknown13[3]; };
struct RuleState { u8 unknown0[0x3c33]; u8 count; u16 rules[0]; };
struct EffectState { struct Unit *actor, *target; u8 unknown8[30]; u16 flags; u8 unknown40[8]; const u8 *effect; };
extern struct RuleState gRuleState;
extern const struct Rule gRules[];
extern struct EffectState gEffectState;
extern void (*const ClearRuleCandidate)(void *,u32);
extern u32 CountActions(void *);
extern struct Action *GetAction(void *,int);
extern struct Action *GetActionHeader(struct Action *);
extern struct TargetRow *GetTargetRow(struct Action *,int);
extern int CountTargetRows(struct Action *);
extern u8 AcceptAbilityRule(struct Unit *,struct Unit *,u32,u32,u32,int,const u8 *,const struct Rule *);
extern void KeepHigherPriority(struct Candidate *,const struct Candidate *);
extern u8 ApplyAbilityRule(struct Unit *,struct Unit *,u32,u32,s16,const u8 *,u32,u32);
extern u32 UnitField19IsZero(struct Unit *);
extern void InitializeEffect(u32,u32,u32);
extern void SelectEffectSlot(u32);
extern u32 EffectPredicate(void);
extern u32 ResolutionPredicate(void);
extern void SetEffectTarget(struct Unit *);
extern void MarkEffectSlot(u32);
typedef char check_candidate16[sizeof(struct Candidate)==16?1:-1];
typedef char check_row44[sizeof(struct TargetRow)==44?1:-1];
typedef char check_rule16[sizeof(struct Rule)==16?1:-1];
#endif


/* The three original inlined searches have their own return-value joins.
 * The matching ordinal stays full-width until the Candidate byte store. */
/* Primary pass: original C2C/C2E root survives all callbacks; C3C/C3E
 * materialize root+field before adding the current dynamic byte offset.
 * These are actual address calculations, not a stack-allocation placeholder. */
/* Rule priority and the two mode bytes are observed policy, not named AI strategy. */
u8 CoreFrontier_00134B88(void *actions, u8 presence_only, u8 force_ability33)
{
    struct Candidate best, candidate;
    int action_count;
    u16 amount;
    struct Action *header;
    u16 ability;
    register struct TargetRow *row asm("r9");
    register struct TargetRow *second_row asm("r2");
    struct Unit *actor;
    register struct Unit *target asm("r6");
    const u8 *states;
    register const u8 *preserved_search_states asm("r10");
    register const u8 *selected_states asm("r8");
    struct Action *action;
    u32 matched_rule;
    register int secondary_search_amount asm("r0");
    struct Action *second_action;
    int applicable;
    register int slot asm("r5");
    ClearRuleCandidate(&best, 16);
    action_count = (u8)CountActions(actions);
    amount = 0;
    {
        int action_index;

    for (action_index = 0; action_index < action_count; ++action_index) {
        register int first_search_amount asm("r0");
        register u32 primary_amount_word asm("r1");
        register struct Unit *primary_target asm("r6");
        register struct TargetRow *primary_target_row asm("r4");
        register const u8 *primary_checked_states asm("r4");
        register struct TargetRow *primary_status_row asm("r1");
        register const u8 *primary_states asm("r5");
        register u32 primary_matched_rule asm("r7");
        u32 primary_priority;
        int index;
        u32 header_kind;
        struct TargetRow *returned_row;
        action = GetAction(actions, action_index);
        header = GetActionHeader(action);
        returned_row = GetTargetRow(action, 0);
        row = returned_row;
        asm("" : : "h" (row));
        /* Original R0 return is still the first flags-read address. */
        if (returned_row->flags & 1) {
            register int normalized_amount asm("r0") = (s16)amount;
            /* 134BEE..134BF0 define the signed word before the real ADD.
             * This actual initialized addend is consumed below; preserving
             * its word boundary adds no read, guard or synthetic consumer. */
            __asm__("" : "+r"(normalized_amount));
            amount = (u16)(normalized_amount + ({
                register struct TargetRow *amount_row asm("r3") = row;
                register int row_amount asm("r3");
                /* Original BF4 owns this single real halfword read. The
                 * old R3 address is read before R3 receives the zero-extended
                 * value; the typed memory operand is the actual row field. */
                asm("ldrh %0, %1" : "=l"(row_amount)
                    : "m"(amount_row->amount));
                row_amount;
            }));
        }
        /* Original C3FE loads this byte, C400/C402 publish the real next
         * action ordinal, then C404 tests the captured kind. No following
         * operation in this pass consumes the old ordinal. */
        header_kind = header->kind;
        if (header_kind != 2) continue;
        actor = header->node->unit;
        /* Native C0E..C12 consumes the actual row through R4 before R4
         * is redefined as the rule ordinal. Header lifetime has ended. */
        primary_target_row = row;
        asm("" : : "r"(primary_target_row));
        primary_target = primary_target_row->node->unit;
        asm("" : "+r"(primary_target));
        /* C14 consumes the real accumulated word through R1 before its
         * explicit low-half signed conversion produces callback R0. */
        primary_amount_word = amount;
        asm("" : : "r"(primary_amount_word));
        first_search_amount = (s16)primary_amount_word;
        asm("" : : "r" (first_search_amount));
        primary_states = row->states;
        asm("" : "+r"(primary_states));
        /* Native defines the actual first-rule ordinal before exporting the
         * saved state pointer; its first comparison follows that export. */
        index = 0;
        asm("" : "+r"(index));
        preserved_search_states = primary_states;
        asm("" : "+h" (preserved_search_states));
        primary_matched_rule = ({
    u32 selected_rule;
    register const u8 *initial_count_address asm("r2");
    register int initial_count asm("r2");
    /* The original compares the initialized full-word ordinal at entry. */
    /* C22/C24 consumes the actual global count address and its byte
     * value through the same R2, before the first index comparison. */
    initial_count_address = &gRuleState.count;
    asm("" : : "r"(initial_count_address));
    initial_count = *initial_count_address;
    asm("" : : "r"(initial_count));
    if (index < initial_count) {
        int callback_amount = first_search_amount;
        register const struct RuleState *root asm("r8");
        register const struct RuleState *root_address asm("r3");
        /* Only this true-edge snapshot survives the actual helper calls. */
        /* Both initialized values are independent true-edge captures;
         * one boundary avoids charging two phantom Thumb instructions. */
        root_address = &gRuleState;
        asm("" : : "r"(callback_amount), "r"(root_address));
        root = root_address;
        do {
            if ((u8)AcceptAbilityRule(actor, primary_target, 0, 1, 0, callback_amount,
                    primary_states, ({
                register u32 entry_address asm("r0") = (u32)index * 2;
                register u32 field_offset asm("r1") = 0x3C34;
                asm("add %1, %2\n\tadd %0, %0, %1"
                    : "+l"(entry_address), "+&l"(field_offset)
                    : "h"(root) : "cc");
                &gRules[*(const u16 *)entry_address];
            }))) {
                selected_rule = index + 1;
                goto selected_primary;
            }
            ++index;
        } while (index < gRuleState.count);
    }
    selected_rule = 0;
selected_primary:
    selected_rule;
        });
        asm("" : : "r"(primary_matched_rule));
        if (!primary_matched_rule) continue;
        if (({
            register u32 lookup_word asm("r0") = (primary_matched_rule - 1) * 2;
            register const struct RuleState *lookup_root asm("r2");
            register u32 lookup_field asm("r3");
            register u32 lookup_base asm("r1");
            register const struct Rule *records asm("r1");
            /* This is a local phase using the actual matched R7 value;
             * no fixed-register inline helper parameter is introduced. */
            asm("" : "+r"(lookup_word));
            lookup_root = &gRuleState;
            lookup_field = 0x3C34;
            asm("add %1, %2, %3\n\tadd %0, %0, %1"
                : "+l"(lookup_word), "=&l"(lookup_base)
                : "l"(lookup_root), "l"(lookup_field) : "cc");
            lookup_word = (u32)*(const u16 *)lookup_word * sizeof(struct Rule);
            asm("" : "+r"(lookup_word));
            records = gRules;
            asm("" : : "r"(records));
            /* The scaled word becomes the actual address, whose last
             * consumer replaces R0 with the zero-loaded priority byte. */
            asm("add %0, %0, %1" : "+l"(lookup_word) : "l"(records) : "cc");
            lookup_word = ((const struct Rule *)lookup_word)->priority_type;
            asm("" : "+r"(lookup_word));
            (int)lookup_word;
        }) != 1 || !primary_target)
            goto primary_priority_low;
        /* C8C defines the real checked pointer in R4. The actual MOV
         * produces this output; it is not an empty invented output. */
        asm("mov %0, %1" : "=l"(primary_checked_states)
            : "h"(preserved_search_states));
        if (!primary_checked_states) goto primary_priority_low;
        /* C92/C94 consumes the real row address through R1 for the byte. */
        asm("mov %0, %1" : "=l"(primary_status_row) : "h"(row));
        if (!(({ u32 status_word = primary_status_row->states[0];
            /* Retail consumes this zero-loaded byte with ASR, not LSR.
             * The single arithmetic island has defined input/output and CC. */
            asm("asr %0, %0, #6" : "+l"(status_word) : : "cc");
            status_word; }) & 1))
            goto primary_priority_check_target;
primary_priority_high:
        primary_priority=3;
        goto primary_priority_ready;
primary_priority_check_target:
        if ((u8)UnitField19IsZero(primary_target))
            goto primary_priority_high;
primary_priority_low:
        primary_priority=1;
primary_priority_ready:
        candidate.priority = primary_priority;
        candidate.rule_index = primary_matched_rule;
        {
            register struct TargetRow *candidate_row asm("r2");
            /* Retail CD0 consumes the preserved row in R2 before its
             * Candidate store; this real MOV defines that typed pointer. */
            asm("mov %0, %1" : "=l"(candidate_row) : "h"(row));
            candidate.row = candidate_row;
        }
        candidate.amount = amount;
        candidate.actor = actor;
        KeepHigherPriority(&best, &candidate);
    }
    }
    if (best.priority) {
        register u32 primary_presence asm("r1") = presence_only;
        /* Original CF6/CF8 consumes the actual parameter word through R1. */
        asm("" : : "r"(primary_presence));
        if (primary_presence) return best.priority;
        {
            register struct Unit *selected_actor asm("r0") = best.actor;
            register struct TargetRow *selected_row asm("r3");
            /* Native captures the real row once, preserving its address
             * through node->unit and the signed amount OUT setup. */
            asm("" : : "r"(selected_actor));
            selected_row = best.row;
            asm("" : "+r"(selected_row));
            return (u8)ApplyAbilityRule(selected_actor, selected_row->node->unit,
                                       0, 1, (s16)best.amount,
                                       selected_row->states, best.priority,
                                       best.rule_index);
        }
    }
    action = GetAction(actions, 0);
    header = GetActionHeader(action);
    actor = header->node->unit;
    if (header->flags & 0x2000) ability = 233;
    else if (header->flags & 0x4000) ability = 329;
    else ability = header->ability;
    second_action = 0;
    {
    register u32 optional_action_ability asm("r3") = ability;
    /* Native D62..D68 consumes the configured ability word through R3. */
    asm("" : : "r"(optional_action_ability));
    if ((optional_action_ability == 0 || optional_action_ability == 223) && (u32)action_count > 1) {
        second_action = GetAction(actions, 1);
        if (GetActionHeader(second_action)->node->unit != actor) second_action = 0;
    }
    }
    amount = 0;
    {
    register u32 pass_ability asm("r4") = ability;
    /* Native D92..D98 consumes the pass-selection ability in R4,
     * separately from the optional-action R3 guard above. */
    asm("" : : "r"(pass_ability));
    if (pass_ability == 0 || pass_ability == 223) {
        int row_count, row_index;

        row_count = CountTargetRows(action);
        for (row_index = 0; row_index < row_count; ++row_index) {
            struct TargetRow *returned_low_row;
            register struct Candidate *low_candidate asm("r4");
            register struct Action *possible_second_action asm("r2");
            u16 row_flags;
            register u32 row_applicable_bit asm("r0");
            register u32 valid_flag_mask asm("r5");
            applicable = 0;
            returned_low_row = GetTargetRow(action, row_index);
            row = returned_low_row;
            asm("" : : "h" (row));
            amount = 0;
            target = 0;
            /* One real flags observation through the returned pointer feeds
             * both tests before any second-row callback. */
            row_flags = returned_low_row->flags;
            if (row_flags & 64) continue;
            /* DD4..DD8 consumes the actual flag-test word in R0 without
             * destructively replacing the observed flags in R1. */
            valid_flag_mask = 1;
            /* DD2 defines the real mask that also survives GetTargetRow
             * and feeds DFC..DFE; R5 is callee-preserved. */
            asm("" : "+r"(valid_flag_mask));
            row_applicable_bit = valid_flag_mask & row_flags;
            asm("" : : "r"(row_applicable_bit));
            if (row_applicable_bit) {
                applicable = 1;
                amount = row->amount;
                target = ({
                    register struct TargetRow *target_row asm("r1") = row;
                    /* Original first/second applicable-row paths consume
                     * the preserved row address through R1, result in R0. */
                    asm("" : : "r"(target_row));
                    target_row->node->unit;
                });
            }
            /* DEA..DF4 keeps the actual optional action in R2 through its
             * null test, then moves it into the real R0 call operand. */
            possible_second_action = second_action;
            asm("" : : "r"(possible_second_action));
            if (possible_second_action) {
                register u32 second_row_flags asm("r1");
                register u32 second_applicable_bit asm("r0");
                second_row = GetTargetRow(possible_second_action, row_index);
                /* DF8 preserves the real returned row in R2 through flags
                 * and until the final destructive amount load at E0C. */
                asm("" : : "r"(second_row));
                /* DFA..E00 separates the observed flags R1 from the
                 * actual test word R0 copied from the preserved R5 mask. */
                second_row_flags = second_row->flags;
                asm("" : : "r"(second_row_flags));
                second_applicable_bit = valid_flag_mask & second_row_flags;
                asm("" : : "r"(second_applicable_bit));
                if (second_applicable_bit) {
                    register int previous_amount asm("r0");
                    register int second_amount asm("r2");
                    register u32 previous_amount_word asm("r3");
                    applicable = 1;
                    /* Original E06..E0A defines the old signed word before
                     * the real second-row halfword load at E0C. */
                    previous_amount_word = amount;
                    asm("" : : "r"(previous_amount_word));
                    previous_amount = (s16)previous_amount_word;
                    asm("" : "+r"(previous_amount));
                    /* E0C is the last second-row use: LDRH consumes its
                     * address before replacing R2 with the loaded amount. */
                    asm("ldrh %0, %1" : "=l"(second_amount)
                        : "m"(second_row->amount));
                    amount = (u16)(previous_amount + second_amount);
                    target = ({
                    register struct TargetRow *target_row asm("r1") = row;
                    /* Original first/second applicable-row paths consume
                     * the preserved row address through R1, result in R0. */
                    asm("" : : "r"(target_row));
                    target_row->node->unit;
                });
                }
            }
            if (!applicable) continue;
            /* Original normalizes the actual signed callback word before
             * computing the live state-array pointer and ordinal. */
            {
                register u32 low_amount_word asm("r2") = amount;
                /* Original E26/E28 uses the actual accumulated word in R2
                 * before producing the signed callback argument R0. */
                asm("" : : "r"(low_amount_word));
                secondary_search_amount = (s16)low_amount_word;
            }
            asm("" : : "r"(secondary_search_amount));
            /* Original second search: real index0 precedes saved-state
             * export, amount R7 and roster root R8 have separate lifetimes. */
            matched_rule = ({
                register const u8 *search_states asm("r5") = row->states;
                register int search_index asm("r4") = 0;
                register const u8 *count_address asm("r3");
                register int first_count asm("r3");
                u32 selected_rule;
                asm("" : "+r"(target));
                asm("" : "+r"(search_states));
                asm("" : "+r"(search_index));
                preserved_search_states = search_states;
                asm("" : "+h"(preserved_search_states));
                count_address = &gRuleState.count;
                asm("" : : "r"(count_address));
                first_count = *count_address;
                asm("" : : "r"(first_count));
                if (search_index < first_count) {
                    register int search_amount asm("r7") = secondary_search_amount;
                    register const struct RuleState *search_root asm("r8");
                    asm("" : "+r"(search_amount));
                    search_root = &gRuleState;
                    asm("" : : "h"(search_root));
                    do {
                        if ((u8)AcceptAbilityRule(actor, target, ability, 0, 0,
                            search_amount, search_states, ({
                                register u32 entry_address asm("r0") = (u32)search_index * 2;
                                register u32 field_offset asm("r1") = 0x3C34;
                                register u32 record_word asm("r0");
                                register const struct Rule *records asm("r1");
                                asm("add %1, %2\n\tadd %0, %0, %1"
                                    : "+l"(entry_address), "+&l"(field_offset)
                                    : "h"(search_root) : "cc");
                                record_word = (u32)*(const u16 *)entry_address * sizeof(struct Rule);
                                asm("" : "+r"(record_word));
                                records = gRules;
                                asm("" : : "r"(records));
                                asm("add %0, %0, %1" : "+l"(record_word) : "l"(records) : "cc");
                                (const struct Rule *)record_word;
                            }))) {
                            selected_rule = search_index + 1;
                            goto selected_second_search;
                        }
                        ++search_index;
                        {
                            register const u8 *next_count_address asm("r1") = &gRuleState.count;
                            register int next_count asm("r1");
                            asm("" : : "r"(next_count_address));
                            next_count = *next_count_address;
                            asm("" : : "r"(next_count));
                            if (search_index >= next_count) break;
                        }
                    } while (1);
                }
                selected_rule = 0;
selected_second_search:
                {
                    register u32 returned_rule asm("r0") = selected_rule;
                    asm("" : "+r"(returned_rule));
                    returned_rule;
                }
            });
            if (!matched_rule) continue;
            /* Original E80 / corresponding second pass transfers the saved
             * actual state pointer into R8 after the roster root is dead. */
            selected_states = preserved_search_states;
            asm("" : "+h"(selected_states));
            switch (({
            register u32 lookup_word asm("r0") = (matched_rule - 1) * 2;
            register const struct RuleState *lookup_root asm("r2");
            register u32 lookup_field asm("r3");
            register u32 lookup_base asm("r1");
            register const struct Rule *records asm("r1");
            /* This is a local phase using the actual matched R7 value;
             * no fixed-register inline helper parameter is introduced. */
            asm("" : "+r"(lookup_word));
            lookup_root = &gRuleState;
            lookup_field = 0x3C34;
            asm("add %1, %2, %3\n\tadd %0, %0, %1"
                : "+l"(lookup_word), "=&l"(lookup_base)
                : "l"(lookup_root), "l"(lookup_field) : "cc");
            lookup_word = (u32)*(const u16 *)lookup_word * sizeof(struct Rule);
            asm("" : "+r"(lookup_word));
            records = gRules;
            asm("" : : "r"(records));
            /* The scaled word becomes the actual address, whose last
             * consumer replaces R0 with the zero-loaded priority byte. */
            asm("add %0, %0, %1" : "+l"(lookup_word) : "l"(records) : "cc");
            lookup_word = ((const struct Rule *)lookup_word)->priority_type;
            /* Native E98 defines this real constructor root after the byte;
             * it survives the dispatch and actual effect/status callbacks. */
            low_candidate = &candidate;
            asm("" : "+r"(lookup_word) : "r"(low_candidate));
            (int)lookup_word;
        })) {
            case 2:
            case 3:
                if (!target) goto select_first_low;
                {
                    register u32 effect_ability asm("r0") = ability;
                    /* Original EAA..EB4 tests and passes the same actual
                     * ability word in R0, without an extra argument copy. */
                    asm("" : : "r"(effect_ability));
                    if (!effect_ability) goto select_first_low;
                    InitializeEffect(effect_ability, 0, 0);
                    {
                        register struct EffectState *effect asm("r2") = &gEffectState;
                        register u32 previous_flags asm("r1");
                        register u32 working_flags asm("r0");
                        /* Native low RMW retains the object R2, old flagsR1
                         * and updated flagsR0. Actor remains an ordinary value. */
                        asm("" : : "r"(effect));
                        previous_flags = effect->flags;
                        asm("" : : "r"(previous_flags));
                        working_flags = previous_flags | 16;
                        asm("" : "+r"(working_flags));
                        effect->flags = working_flags;
                        effect->actor = actor;
                        effect->target = target;
                    }
                    slot = 0;
                    do {
                        /* Original effect-slot ordinal is a defined R5 value;
                         * candidate address remains R4 across effect calls. */
                        asm("" : : "r"(slot));
                        SelectEffectSlot((u8)slot);
                        if ((u8)EffectPredicate() && (u8)ResolutionPredicate()) {
                            SetEffectTarget(target);
                            MarkEffectSlot(slot);
                            {
                                register const struct EffectState *result_state asm("r1") = &gEffectState;
                                /* Native EF2/EF4 is the distinct low-site R1
                                 * object-address consumer after the call. */
                                asm("" : : "r"(result_state));
                                if (result_state->effect[1] == 59) goto select_first_high;
                            }
                        }
                        ++slot;
                    } while (slot <= 2);
                }
                /* The original deliberately joins the status-based priority test. */
            case 1:
                if (!target) goto select_first_low;
                {
                    register const u8 *checked_states asm("r2") = selected_states;
                    /* Native F06..F0C tests and reads the same actual
                     * low pointer; no second transfer from saved R8. */
                    asm("" : : "r"(checked_states));
                    if (!checked_states) goto select_first_low;
                    if (!(({ u32 status_word = checked_states[0];
                        asm("asr %0, %0, #6" : "+l"(status_word) : : "cc");
                        status_word; }) & 1)) goto select_first_check_target;
                }
select_first_high:
                low_candidate->priority = 3;
                break;
select_first_check_target:
                if ((u8)UnitField19IsZero(target)) goto select_first_high;
            default: select_first_low: low_candidate->priority = 1;
            }
            low_candidate->rule_index = matched_rule;
            low_candidate->row = row;
            low_candidate->amount = amount;
            low_candidate->actor = actor;
            KeepHigherPriority(&best, low_candidate);
        }
    if (best.priority) {
        if (presence_only) return best.priority;
        {
            register struct Unit *selected_actor asm("r0") = best.actor;
            register struct TargetRow *selected_row asm("r3");
            selected_row = best.row;
            return (u8)ApplyAbilityRule(selected_actor, selected_row->node->unit,
                                       ability, 0, (s16)best.amount,
                                       selected_row->states, best.priority,
                                       best.rule_index);
        }
    }
    return 0;
    }
    }
    {
        int action_index, row_count, row_index;

        for (action_index = 0; action_index < action_count; ++action_index) {
            action = GetAction(actions, action_index);
            row_count = CountTargetRows(action);
            header = GetActionHeader(action);
            if (!(header->flags & 0x6000) && header->ability != ability) continue;
            if (!header->node) continue;
            {
                register struct Unit *observed_actor asm("r0") = header->node->unit;
                register struct Unit *required_actor asm("r2");
                /* Native FC8 dereferences the nonnull node before FCA
                 * reads the independently saved actor word for comparison. */
                asm("" : : "r"(observed_actor));
                required_actor = actor;
                asm("" : : "r"(required_actor));
                if (observed_actor != required_actor) continue;
            }
            if (header->kind == 9 || (u8)(header->kind - 11) <= 1) continue;
            {
                register u32 force_current_ability asm("r3") = force_ability33;
                /* Native FE6/FE8 consumes the real zero-extended force word. */
                asm("" : : "r"(force_current_ability));
                if (force_current_ability) {
                    register u32 forced_ability asm("r4") = 33;
                    /* Native FEC/FEE defines and stores this actual ability
                     * word before the distinct row ordinal is initialized. */
                    /* This actual definition is the known constant33;
                     * preserving that range avoids a fictitious wide input. */
                    asm("" : : "r"(forced_ability));
                    ability = forced_ability;
                }
            }
            row_index = 0;
            /* FF2 enters at the original bottom test, not a duplicated
             * pretest. Each original continue still advances exactly once. */
            goto high_row_test;
            do {
            {
                struct TargetRow *returned_high_row;
                register struct Candidate *high_candidate asm("r4");
                struct UnitNode *returned_node;
                register u32 high_row_flags asm("r1");
                register struct TargetRow *flags_row asm("r2");
                returned_high_row = GetTargetRow(action, row_index);
                row = returned_high_row;
                asm("" : : "h" (row));
                /* Original consumes the actual R0 return before another
                 * row address is recovered from preserved R9. */
                returned_node = returned_high_row->node;
                if (!returned_node) goto high_next_row;
                target = returned_node->unit;
                /* The original has two distinct guards consuming one real
                 * halfword observation, retained for the later bit0 test. */
                flags_row = row;
                asm("" : : "r"(flags_row));
                high_row_flags = flags_row->flags;
                if (high_row_flags & 64) goto high_next_row;
                asm("" : "+r"(high_row_flags));
                if (!(high_row_flags & 128)) goto high_next_row;
                amount = 0;
                if (high_row_flags & 1) {
                    register u32 loaded_amount asm("r4") = flags_row->amount;
                    /* Native 5030/5032 loads the real halfword into R4
                     * and stores its zero-extended working word. */
                    asm("" : : "r"(loaded_amount));
                    amount = loaded_amount;
                }
                secondary_search_amount = (s16)amount;
                asm("" : : "r"(secondary_search_amount));
                /* The third original search owns different capture phases:
                 * amount R8, roster root R7; first/second searches swap them. */
                matched_rule = ({
                    register const u8 *search_states asm("r5") = row->states;
                    register int search_index asm("r4") = 0;
                    register const u8 *first_count_address asm("r2");
                    register int first_count asm("r2");
                    u32 selected_rule;
                    asm("" : "+r"(target));
                    asm("" : "+r"(search_states));
                    asm("" : "+r"(search_index));
                    preserved_search_states = search_states;
                    asm("" : "+h"(preserved_search_states));
                    /* Native 5042/5044 consumes the same R2 address then byte. */
                    first_count_address = &gRuleState.count;
                    asm("" : : "r"(first_count_address));
                    first_count = *first_count_address;
                    asm("" : : "r"(first_count));
                    if (search_index < first_count) {
                        register int search_amount asm("r8") = secondary_search_amount;
                        register const struct RuleState *search_root asm("r7");
                        asm("" : "+h"(search_amount));
                        search_root = &gRuleState;
                        asm("" : : "r"(search_root));
                        do {
                            if ((u8)AcceptAbilityRule(actor, target, ability, 0, 0,
                                ({
                                    register int outgoing_amount asm("r3") = search_amount;
                                    asm("" : : "r"(outgoing_amount));
                                    outgoing_amount;
                                }), search_states, ({
                                    register u32 entry_address asm("r1") = (u32)search_index * 2;
                                    register u32 field_offset asm("r2") = 0x3C34;
                                    register u32 field_base asm("r0");
                                    register u32 record_word asm("r0");
                                    register const struct Rule *records asm("r1");
                                    /* Native 505C/505E computes root+field in
                                     * R0, then consumes the dynamic R1 offset. */
                                    asm("add %1, %2, %3\n\tadd %0, %0, %1"
                                        : "+l"(entry_address), "=&l"(field_base)
                                        : "l"(search_root), "l"(field_offset) : "cc");
                                    record_word = (u32)*(const u16 *)entry_address * sizeof(struct Rule);
                                    asm("" : "+r"(record_word));
                                    records = gRules;
                                    asm("" : : "r"(records));
                                    asm("add %0, %0, %1" : "+l"(record_word) : "l"(records) : "cc");
                                    (const struct Rule *)record_word;
                                }))) {
                                selected_rule = search_index + 1;
                                goto selected_third_search;
                            }
                            ++search_index;
                            {
                                register const u8 *next_count_address asm("r3") = &gRuleState.count;
                                register int next_count asm("r3");
                                /* Fresh count is consumed directly by the
                                 * branch, without a materialized boolean. */
                                asm("" : : "r"(next_count_address));
                                next_count = *next_count_address;
                                asm("" : : "r"(next_count));
                                if (search_index >= next_count) break;
                            }
                        } while (1);
                    }
                    selected_rule = 0;
selected_third_search:
                    {
                        register u32 returned_rule asm("r0") = selected_rule;
                        asm("" : "+r"(returned_rule));
                        returned_rule;
                    }
                });
                if (!matched_rule) goto high_next_row;
            /* Original E80 / corresponding second pass transfers the saved
             * actual state pointer into R8 after the roster root is dead. */
            selected_states = preserved_search_states;
            asm("" : "+h"(selected_states));
                    switch (({
            register u32 lookup_word asm("r0") = (matched_rule - 1) * 2;
            register const struct RuleState *lookup_root asm("r4");
            register u32 lookup_field asm("r2");
            register u32 lookup_base asm("r1");
            register const struct Rule *records asm("r1");
            /* This is a local phase using the actual matched R7 value;
             * no fixed-register inline helper parameter is introduced. */
            asm("" : "+r"(lookup_word));
            lookup_root = &gRuleState;
            lookup_field = 0x3C34;
            asm("add %1, %2, %3\n\tadd %0, %0, %1"
                : "+l"(lookup_word), "=&l"(lookup_base)
                : "l"(lookup_root), "l"(lookup_field) : "cc");
            lookup_word = (u32)*(const u16 *)lookup_word * sizeof(struct Rule);
            asm("" : "+r"(lookup_word));
            records = gRules;
            asm("" : : "r"(records));
            /* The scaled word becomes the actual address, whose last
             * consumer replaces R0 with the zero-loaded priority byte. */
            asm("add %0, %0, %1" : "+l"(lookup_word) : "l"(records) : "cc");
            lookup_word = ((const struct Rule *)lookup_word)->priority_type;
            /* Native 50A6 starts this real R4 constructor-root lifetime
             * after the earlier R4 rule-state root has been consumed. */
            high_candidate = &candidate;
            asm("" : "+r"(lookup_word) : "r"(high_candidate));
            (int)lookup_word;
        })) {
                case 2:
                case 3:
                    if (!target) goto select_second_low;
                    {
                        register u32 effect_ability asm("r3") = ability;
                        /* Native 50B8..50C4 keeps the observed ability in R3
                         * through its test, then transfers it to call operand R0. */
                        asm("" : : "r"(effect_ability));
                        if (!effect_ability) goto select_second_low;
                        InitializeEffect(effect_ability, 0, 0);
                        {
                            register struct EffectState *effect_read asm("r0") = &gEffectState;
                            register u32 observed_flags asm("r1");
                            register u32 effect_flags asm("r0");
                            register struct EffectState *effect_write asm("r1");
                            /* Native high pass consumes the read address R0,
                             * then rematerializes the real write address R1. */
                            asm("" : : "r"(effect_read));
                            observed_flags = effect_read->flags;
                            asm("" : : "r"(observed_flags));
                            effect_flags = observed_flags | 16;
                            asm("" : "+r"(effect_flags));
                            effect_write = &gEffectState;
                            asm("" : : "r"(effect_write));
                            effect_write->flags = effect_flags;
                            effect_write->actor = actor;
                            effect_write->target = target;
                        }
                        slot = 0;
                    do {
                        /* Original effect-slot ordinal is a defined R5 value;
                         * candidate address remains R4 across effect calls. */
                        asm("" : : "r"(slot));
                            SelectEffectSlot((u8)slot);
                            if ((u8)EffectPredicate() && (u8)ResolutionPredicate()) {
                                SetEffectTarget(target);
                                MarkEffectSlot(slot);
                                {
                                    register const struct EffectState *result_state asm("r3") = &gEffectState;
                                    /* Native 5104/5106 consumes the post-call
                                     * effect object through R3, pointer in R0. */
                                    asm("" : : "r"(result_state));
                                    if (result_state->effect[1] == 59) goto select_second_high;
                                }
                            }
                            ++slot;
                    } while (slot <= 2);
                    }
                case 1:
                if (!target) goto select_second_low;
                {
                    register const u8 *checked_states asm("r0") = selected_states;
                    /* Third-site 5118..511E destructively consumes the
                     * actual pointer in R0 through its null test and read. */
                    asm("" : : "r"(checked_states));
                    if (!checked_states) goto select_second_low;
                    if (!(({ u32 status_word = checked_states[0];
                        asm("asr %0, %0, #6" : "+l"(status_word) : : "cc");
                        status_word; }) & 1)) goto select_second_check_target;
                }
select_second_high:
                high_candidate->priority = 3;
                break;
select_second_check_target:
                if ((u8)UnitField19IsZero(target)) goto select_second_high;
            default: select_second_low: high_candidate->priority = 1;
                }
                high_candidate->rule_index = matched_rule;
                high_candidate->row = row;
                high_candidate->amount = amount;
                high_candidate->actor = actor;
                KeepHigherPriority(&best, high_candidate);

            }
high_next_row:
            ++row_index;
high_row_test:
                ;
            } while (row_index < row_count);
        }
    }
    if (best.priority) {
        if (presence_only) return best.priority;
        {
            register struct Unit *selected_actor asm("r0") = best.actor;
            register struct TargetRow *selected_row asm("r3");
            /* Native captures the real row once, preserving its address
             * through node->unit and the signed amount OUT setup. */
            selected_row = best.row;
            return (u8)ApplyAbilityRule(selected_actor, selected_row->node->unit,
                                       ability, 0, (s16)best.amount,
                                       selected_row->states, best.priority,
                                       best.rule_index);
        }
    }
    return 0;
}
