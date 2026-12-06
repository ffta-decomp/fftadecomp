/* Original080C1EB4..080C2314,1120B. Ordinary native reconstruction from full ASM. */
typedef unsigned char u8;
typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;
typedef signed int s32;
typedef struct UnitC1EB4 UnitC1EB4;
typedef struct ContextC1EB4 ContextC1EB4;
typedef struct OwnerC1EB4 {UnitC1EB4 *unit;u8 pad04[124];ContextC1EB4 *context;} OwnerC1EB4;
typedef struct EntryC1EB4 {OwnerC1EB4 *owner;u8 data04[804];} EntryC1EB4;
typedef struct GroupC1EB4 {EntryC1EB4 entries[13];u16 count;} GroupC1EB4;
typedef struct OutputC1EB4 {
    ContextC1EB4 *context;OwnerC1EB4 *owner;u16 abilities[40];u16 ability_count;
    GroupC1EB4 first;GroupC1EB4 second;u8 unknown5274;u8 candidate_count;
} OutputC1EB4;
typedef struct EffectC1EB4 {u8 unknown0;u8 selector;u8 unknown2[2];} EffectC1EB4;
typedef void (*CopyC1EB4)(void *,const void *,u32);
typedef char EntrySizeC1EB4[sizeof(EntryC1EB4)==808?1:-1];
typedef char GroupSizeC1EB4[sizeof(GroupC1EB4)==10508?1:-1];
typedef char AbilityCountOffsetC1EB4[(u32)&((OutputC1EB4 *)0)->ability_count==0x58?1:-1];
typedef char SecondCountOffsetC1EB4[(u32)&((OutputC1EB4 *)0)->second.count==0x5270?1:-1];
typedef char CandidateCountOffsetC1EB4[(u32)&((OutputC1EB4 *)0)->candidate_count==0x5275?1:-1];
extern const EffectC1EB4 data_08553E70[];
extern CopyC1EB4 data_0836D4BC;
extern u32 RetailCall_08002804(void);
extern u32 RetailCall_08099d08(ContextC1EB4 *,OwnerC1EB4 **);
extern u32 RetailCall_08099d34(ContextC1EB4 *,OwnerC1EB4 **);
extern u32 RetailCall_0809a740(ContextC1EB4 *);
extern u32 RetailCall_0809a77c(ContextC1EB4 *);
extern void RetailCall_080c1b8c(OwnerC1EB4 *,GroupC1EB4 *,OwnerC1EB4 **,s32);
extern u32 RetailCall_080c7ea4(const UnitC1EB4 *,u32);
extern u32 RetailCall_080c8240(const UnitC1EB4 *);
extern u32 RetailCall_080c8298(const UnitC1EB4 *);
extern u32 RetailCall_080ccd50(u16,u8);
extern u32 RetailCall_080cdb54(const UnitC1EB4 *);
extern u32 RetailCall_080cdb6c(const UnitC1EB4 *);
extern u32 RetailCall_080cdb9c(const UnitC1EB4 *);
extern u32 RetailCall_0812f1dc(u16);
extern u32 RetailCall_08133970(u8);
extern u32 RetailCall_08134094(u16 *,const UnitC1EB4 *);
extern u32 RetailCall_0813413c(const UnitC1EB4 *,u16);
extern void RetailCall_08142250(void *,const void *,u32,CopyC1EB4);
extern s32 RetailCall_08142950(s32,s32);
void CoreRegion30_000C1EB4(OutputC1EB4 *,OwnerC1EB4 *);

void CoreRegion30_000C1EB4(OutputC1EB4 *output, OwnerC1EB4 *arg1) {
    /* Actual output root lives across all callbacks in native R8. */
    register OutputC1EB4 *arg0 asm("r8") = output;
    register ContextC1EB4 *entryContext asm("r0");
    OwnerC1EB4 *buffer0[13];
    OwnerC1EB4 *buffer_a[13];
    OwnerC1EB4 *buffer_b[13];
    OwnerC1EB4 *sp9C;
    register OwnerC1EB4 *self asm("r6");
    register CopyC1EB4 *copy_slot0 asm("r10");
    CopyC1EB4 *copy_slot1;
    register CopyC1EB4 *copy_slot2 asm("r10");
    CopyC1EB4 *copy_slot3;
    register CopyC1EB4 *copy_slot4 asm("r10");
    s32 final_random;
    u16 *spA0;
    register u16 *var_r9 asm("r9");
    OwnerC1EB4 **var_r1_2;
    OwnerC1EB4 **var_r1_4;
    OwnerC1EB4 **var_r1_6;
    OwnerC1EB4 **var_r1_8;
    EntryC1EB4 *var_r2;
    OwnerC1EB4 **var_r3;
    OwnerC1EB4 **var_r5;
    OwnerC1EB4 **var_r5_2;
    OwnerC1EB4 **var_r5_3;
    OwnerC1EB4 **var_r5_4;
    OwnerC1EB4 *temp_r0_2;
    s16 temp_r0;
    s16 temp_r1;
    s32 temp_r0_5;
    s32 temp_r0_6;
    s32 temp_r4_11;
    register s32 temp_r4_3 asm("r4");
    register s32 temp_r4_4 asm("r4");
    register s32 temp_r4_5 asm("r4");
    register s32 temp_r4_6 asm("r4");
    s32 temp_r4_8;
    register s32 var_r1_3 asm("r1");
    register s32 var_r1_5 asm("r1");
    register s32 var_r1_7 asm("r1");
    register s32 var_r1_9 asm("r1");
    s32 var_r2_2;
    s32 var_r2_3;
    s32 var_r2_4;
    s32 var_r2_5;
    s32 var_r4_2;
    s32 var_r5_5;
    s32 var_r5_6;
    s32 var_r6;
    s32 var_r6_3;
    u16 *temp_r0_7;
    u16 *temp_r1_4;
    u16 *temp_r2;
    u16 *temp_r2_2;
    u16 *temp_r4_7;
    u16 *var_r4_3;
    u16 *var_r6_2;
    u32 temp_r0_3;
    u16 temp_r1_2;
    register u32 temp_r1_3 asm("r1");
    register s32 temp_r3 asm("r3");
    register u32 temp_r3_2 asm("r3");
    register s32 temp_r3_3 asm("r3");
    register s32 temp_r3_4 asm("r3");
    register u32 temp_r3_5 asm("r3");
    register s32 temp_r3_6 asm("r3");
    u16 temp_r3_7;
    u16 temp_r3_8;
    u16 temp_r4;
    u16 temp_r4_10;
    register u32 temp_r4_2 asm("r4");
    u32 var_r1;
    const u8 *temp_r5;
    u32 var_r0;
    u8 temp_r0_4;
    u8 temp_r4_9;
    u8 var_r4;

    asm("" : "+r"(arg0));
    sp9C = arg1;
    /* Native observes Owner+128 before forming the high-root destination. */
    entryContext = arg1->context;
    asm("" : "+r"(entryContext));
    {
        register OutputC1EB4 *headerRoot asm("r1") = arg0;
        /* One actual destination base owns both header stores. */
        asm("" : : "r"(headerRoot), "r"(entryContext));
        headerRoot->context = entryContext;
        {
            register OwnerC1EB4 *savedOwner asm("r2") = sp9C;
            asm("" : : "r"(savedOwner), "r"(headerRoot));
            headerRoot->owner = savedOwner;
            /* The same actual owner is the source of the immediately
             * following Unit load; no second owner observation is required. */
            var_r4 = (u8) RetailCall_080c8240(savedOwner->unit);
        }
    }
    if ((RetailCall_080cdb54(arg1->unit) << 0x18) != 0) {
        temp_r0 = (s16) RetailCall_08002804();
        var_r4 = (u8)(temp_r0 % 2);
    }
    if ((RetailCall_080cdb6c(({
            register OwnerC1EB4 *unit_owner asm("r2") = sp9C;
            register UnitC1EB4 *unit_value asm("r0");
            /* Owned 2B: the real Unit read has its original low address root. */
            asm("ldr %0, %1" : "=l"(unit_value) : "m"(unit_owner->unit));
            unit_value;
        })) << 0x18) != 0) {
        var_r4 ^= 1;
    }
    if ((RetailCall_080c8298(({
            register OwnerC1EB4 *predicateOwner asm("r1") = sp9C;
            asm("" : "+r"(predicateOwner));
            predicateOwner->unit;
        })) << 0x18) != 0) {
        {
            register u32 collected asm("r0") = RetailCall_08099d08(({
            register OutputC1EB4 *context_root asm("r2") = arg0;
            register ContextC1EB4 *context asm("r0");
            /* Owned 2B: read the actual typed field; the memory operand
             * declares this read and keeps its real low address base. */
            asm("ldr %0, %1" : "=l"(context)
                : "m"(context_root->context));
            context;
        }), buffer0) << 16;
            /* Native keeps the shifted word in R0, then zero-extends it
             * into the saved u16 count. */
            asm("" : "+r"(collected));
            temp_r4 = (u16)(collected >> 16);
        }
        {
            register u32 total asm("r0") = temp_r4 + RetailCall_08099d34(({
            register OutputC1EB4 *context_root asm("r1") = arg0;
            register ContextC1EB4 *context asm("r0");
            /* Owned 2B: read the actual typed field; the memory operand
             * declares this read and keeps its real low address base. */
            asm("ldr %0, %1" : "=l"(context)
                : "m"(context_root->context));
            context;
        }), buffer0+temp_r4);
            /* Keep the real full-word sum before the u16 group count. */
            asm("" : "+r"(total));
            temp_r4_2 = (u16) total;
            /* This actual narrowed total supplies both the store and loop. */
            asm("" : "+r"(temp_r4_2));
        }
        arg0->second.count = temp_r4_2;
        if (temp_r4_2 != 0) {
            register u32 entry_stride asm("r5");
            var_r3 = buffer0;
            var_r2 = arg0->second.entries;
            /* Native materializes the real 808-byte record stride before
             * copying the total into the loop's independent countdown. */
            entry_stride = sizeof(EntryC1EB4);
            asm("" : "+r"(entry_stride));
            {
                register u32 initial_count asm("r1") = temp_r4_2;
                /* Only the initial copy crosses this register boundary;
                 * the loop induction variable remains compiler owned. */
                asm("" : "+r"(initial_count));
                var_r1 = initial_count;
            }
            do {
                temp_r0_2 = *var_r3;
                var_r3++;
                var_r2->owner = temp_r0_2;
                var_r2 = (EntryC1EB4 *)((u8 *)var_r2 + entry_stride);
                var_r1 -= 1;
            } while (var_r1 != 0);
        }
        arg0->candidate_count = (u8) arg0->second.count;
        return;
    }
    if (var_r4 == 0) {
        GroupC1EB4 *side0_group;
        temp_r3 = (u16) RetailCall_08099d08(({
            register OutputC1EB4 *context_root asm("r2") = arg0;
            register ContextC1EB4 *context asm("r0");
            /* Owned 2B: read the actual typed field; the memory operand
             * declares this read and keeps its real low address base. */
            asm("ldr %0, %1" : "=l"(context)
                : "m"(context_root->context));
            context;
        }), buffer_a);
        self=arg0->owner;
        /* The real excluded owner remains live through this scan. */
        var_r2_2 = 0;
        /* The actual initialized scan ordinal is distinct from its limit. */
        side0_group=&arg0->first;
        /* Native keeps this real call-crossing base in a low register. */
        spA0 = arg0->abilities;
        var_r9=&arg0->ability_count;
        /* This actual count address survives the later callback phases. */
        /* Five genuine preheader values; ten expanded operands (the limit). */
        asm("" : "+r"(temp_r3), "+r"(self), "+r"(var_r2_2),
             "+l"(side0_group), "+r"(var_r9));
        if (var_r2_2 < temp_r3) {
            copy_slot0 = &data_0836D4BC;
            var_r1_2 = buffer_a + 1;
            {
                register OwnerC1EB4 **initial_cursor asm("r5") = buffer_a;
                /* Both are actual initialized loop-preheader values.
                 * The induction cursor itself remains compiler owned. */
                asm("" : "+r"(copy_slot0), "+r"(initial_cursor));
                var_r5 = initial_cursor;
            }
first_scan:
            if (*var_r5 == self) {
                temp_r4_3 = temp_r3 - 1;
                /* The real reduced count survives the copy callback in R4. */
                asm("" : "+r"(temp_r4_3));
                if (var_r2_2 < temp_r4_3) {
                    RetailCall_08142250(var_r5, var_r1_2,
                        (temp_r4_3 - var_r2_2) * 4, *copy_slot0);
                }
                var_r1_3 = temp_r4_3;
            } else {
                ++var_r1_2;
                ++var_r5;
                ++var_r2_2;
                if (var_r2_2 < temp_r3)
                    goto first_scan;
                goto first_not_found;
            }
        } else {
first_not_found:
            var_r1_3 = temp_r3;
        }
        {
            register u32 shifted_count asm("r0");
            /* Owned 4B: normalize the actual scan result to an unsigned
             * 16-bit working count. The instructions define both outputs. */
            asm("lsl %0, %2, #16\n\tlsr %1, %0, #16"
                : "=&l"(shifted_count), "=&l"(temp_r3_2)
                : "l"(var_r1_3) : "cc");
        }
        {
            register u32 appended_count asm("r3");
            register u32 append_index asm("r1") = temp_r3_2;
            register u32 next_count asm("r0");
            /* Owned 6B: (append_index + 1) modulo 65536, before storing
             * the owner. This is not a loop induction register binding. */
            asm("add %0, %2, #1\n\tlsl %0, %0, #16\n\tlsr %1, %0, #16"
                : "=&l"(next_count), "=&l"(appended_count)
                : "l"(append_index) : "cc");
            {
                register OwnerC1EB4 **append_slot asm("r1") = buffer_a + append_index;
                register OutputC1EB4 *owner_root asm("r2") = arg0;
                register OwnerC1EB4 *owner_value asm("r0");
                /* Owned 2B: the real owner read follows the real store-address
                 * definition; that initialized address remains live here. */
                asm("ldr %0, %1" : "=l"(owner_value)
                    : "m"(owner_root->owner), "l"(append_slot));
                *append_slot = owner_value;
            }
            asm("" : : "l"(side0_group));
            RetailCall_080c1b8c(sp9C, side0_group, buffer_a, (s32) appended_count);
        }
        temp_r3_3 = (u16) RetailCall_08099d34(({
            register OutputC1EB4 *context_root asm("r1") = arg0;
            register ContextC1EB4 *context asm("r0");
            /* Owned 2B: read the actual typed field; the memory operand
             * declares this read and keeps its real low address base. */
            asm("ldr %0, %1" : "=l"(context)
                : "m"(context_root->context));
            context;
        }), buffer_a);
        {
            register OutputC1EB4 *owner_root asm("r2") = arg0;
            /* Owned 2B: this scan's excluded owner is loaded through R2. */
            asm("ldr %0, %1" : "=l"(self) : "m"(owner_root->owner));
        }
        /* The real excluded owner remains live through this scan. */
        var_r2_3 = 0;
        asm("" : "+r"(temp_r3_3), "+r"(self), "+r"(var_r2_3));
        if (var_r2_3 < temp_r3_3) {
            copy_slot1=&data_0836D4BC;
            asm("" : "+l"(copy_slot1));
            var_r1_4 = (buffer_a+1);
            var_r5_2 = buffer_a;
loop_20:
            if (*var_r5_2 == self) {
                temp_r4_4 = temp_r3_3 - 1;
                asm("" : "+r"(temp_r4_4));
                if (var_r2_3 < temp_r4_4) {
                    RetailCall_08142250(var_r5_2, var_r1_4, (temp_r4_4 - var_r2_3) * 4, *copy_slot1);
                }
                var_r1_5 = temp_r4_4;
            } else {
                var_r1_4++;
                var_r5_2++;
                var_r2_3 += 1;
                if (var_r2_3 >= (s32) temp_r3_3) {
                    goto block_25;
                }
                goto loop_20;
            }
        } else {
block_25:
            var_r1_5 = (s32) temp_r3_3;
        }
        {
            register u32 count_shift asm("r0");
            register u32 call_count asm("r3");
            /* Owned 4B: narrow this real scan result before the group base. */
            asm("lsl %0, %2, #16\n\tlsr %1, %0, #16"
                : "=&l"(count_shift), "=&l"(call_count)
                : "l"(var_r1_5) : "cc");
            {
                register GroupC1EB4 *second_group asm("r1") = &arg0->second;
                asm("" : "+r"(second_group));
                RetailCall_080c1b8c(sp9C, second_group, buffer_a, (s32)call_count);
            }
        }
    } else {
        GroupC1EB4 *side1_group;
        temp_r3_4 = (u16) RetailCall_08099d34(({
            register OutputC1EB4 *context_root asm("r1") = arg0;
            register ContextC1EB4 *context asm("r0");
            /* Owned 2B: read the actual typed field; the memory operand
             * declares this read and keeps its real low address base. */
            asm("ldr %0, %1" : "=l"(context)
                : "m"(context_root->context));
            context;
        }), buffer_b);
        asm("" : "+r"(temp_r3_4));
        {
            register OutputC1EB4 *owner_root asm("r2") = arg0;
            /* Owned 2B: this scan's excluded owner is loaded through R2. */
            asm("ldr %0, %1" : "=l"(self) : "m"(owner_root->owner));
        }
        /* The real excluded owner remains live through this scan. */
        asm("" : "+r"(self));
        var_r2_4 = 0;
        asm("" : "+r"(var_r2_4));
        side1_group=&arg0->first;
        /* Native keeps this real call-crossing base in a low register. */
        asm("" : "+l"(side1_group));
        {
            register u16 *ability_base asm("r0") = arg0->abilities;
            /* This actual stable base is defined before the R9 count root. */
            asm("" : "+r"(ability_base));
            spA0 = ability_base;
        }
        var_r9=&arg0->ability_count;
        /* This actual count address survives the later callback phases. */
        asm("" : "+r"(var_r9));
        if (var_r2_4 < temp_r3_4) {
            copy_slot2=&data_0836D4BC;
            asm("" : "+r"(copy_slot2));
            var_r1_6 = (buffer_b+1);
            var_r5_3 = buffer_b;
loop_29:
            if (*var_r5_3 == self) {
                temp_r4_5 = temp_r3_4 - 1;
                asm("" : "+r"(temp_r4_5));
                if (var_r2_4 < temp_r4_5) {
                    RetailCall_08142250(var_r5_3, var_r1_6, (temp_r4_5 - var_r2_4) * 4, *copy_slot2);
                }
                var_r1_7 = temp_r4_5;
            } else {
                var_r1_6++;
                var_r5_3++;
                var_r2_4 += 1;
                if (var_r2_4 >= (s32) temp_r3_4) {
                    goto block_34;
                }
                goto loop_29;
            }
        } else {
block_34:
            var_r1_7 = (s32) temp_r3_4;
        }
        asm("" : "+r"(var_r1_7));
        {
            register u32 narrowed asm("r0") = (u32)var_r1_7 << 16;
            asm("" : "+r"(narrowed));
            temp_r3_5 = narrowed >> 16;
            asm("" : "+r"(temp_r3_5));
        }
        {
            u32 appended_count;
            register u32 append_index asm("r1") = temp_r3_5;
            register u32 next_count asm("r0") = (append_index + 1) << 16;
            asm("" : "+r"(next_count), "+r"(append_index));
            appended_count = next_count >> 16;
            {
                register OwnerC1EB4 **append_slot asm("r1") = buffer_b + append_index;
                register OutputC1EB4 *owner_root asm("r2") = arg0;
                register OwnerC1EB4 *owner_value asm("r0");
                /* Owned 2B: the real owner read follows the real store-address
                 * definition; that initialized address remains live here. */
                asm("ldr %0, %1" : "=l"(owner_value)
                    : "m"(owner_root->owner), "l"(append_slot));
                *append_slot = owner_value;
            }
            asm("" : : "l"(side1_group));
            RetailCall_080c1b8c(sp9C, side1_group, buffer_b, (s32)appended_count);
        }
        temp_r3_6 = (u16) RetailCall_08099d08(({
            register OutputC1EB4 *context_root asm("r1") = arg0;
            register ContextC1EB4 *context asm("r0");
            /* Owned 2B: read the actual typed field; the memory operand
             * declares this read and keeps its real low address base. */
            asm("ldr %0, %1" : "=l"(context)
                : "m"(context_root->context));
            context;
        }), buffer_b);
        asm("" : "+r"(temp_r3_6));
        {
            register OutputC1EB4 *owner_root asm("r2") = arg0;
            /* Owned 2B: this scan's excluded owner is loaded through R2. */
            asm("ldr %0, %1" : "=l"(self) : "m"(owner_root->owner));
        }
        /* The real excluded owner remains live through this scan. */
        asm("" : "+r"(self));
        var_r2_5 = 0;
        asm("" : "+r"(var_r2_5));
        if (var_r2_5 < temp_r3_6) {
            copy_slot3=&data_0836D4BC;
            asm("" : "+l"(copy_slot3));
            var_r1_8 = (buffer_b+1);
            var_r5_4 = buffer_b;
loop_37:
            if (*var_r5_4 == self) {
                temp_r4_6 = temp_r3_6 - 1;
                asm("" : "+r"(temp_r4_6));
                if (var_r2_5 < temp_r4_6) {
                    RetailCall_08142250(var_r5_4, var_r1_8, (temp_r4_6 - var_r2_5) * 4, *copy_slot3);
                }
                var_r1_9 = temp_r4_6;
            } else {
                var_r1_8++;
                var_r5_4++;
                var_r2_5 += 1;
                if (var_r2_5 >= (s32) temp_r3_6) {
                    goto block_42;
                }
                goto loop_37;
            }
        } else {
block_42:
            var_r1_9 = (s32) temp_r3_6;
        }
        {
            register u32 count_shift asm("r0");
            register u32 call_count asm("r3");
            /* Owned 4B: narrow this real scan result before the group base. */
            asm("lsl %0, %2, #16\n\tlsr %1, %0, #16"
                : "=&l"(count_shift), "=&l"(call_count)
                : "l"(var_r1_9) : "cc");
            {
                register GroupC1EB4 *second_group asm("r1") = &arg0->second;
                asm("" : "+r"(second_group));
                RetailCall_080c1b8c(sp9C, second_group, buffer_b, (s32)call_count);
            }
        }
    }
    if ((RetailCall_080c8240(({
            register OwnerC1EB4 *unit_owner asm("r1") = sp9C;
            register UnitC1EB4 *unit_value asm("r0");
            /* Owned 2B: declared read of the real typed Unit pointer. */
            asm("ldr %0, %1" : "=l"(unit_value) : "m"(unit_owner->unit));
            unit_value;
        })) << 0x18) != 0) {
        var_r0 = RetailCall_0809a740(({
            register OutputC1EB4 *context_root asm("r2") = arg0;
            register ContextC1EB4 *context asm("r0");
            /* Owned 2B: read the actual typed field; the memory operand
             * declares this read and keeps its real low address base. */
            asm("ldr %0, %1" : "=l"(context)
                : "m"(context_root->context));
            context;
        }));
    } else {
        var_r0 = RetailCall_0809a77c(({
            register OutputC1EB4 *context_root asm("r1") = arg0;
            register ContextC1EB4 *context asm("r0");
            /* Owned 2B: read the actual typed field; the memory operand
             * declares this read and keeps its real low address base. */
            asm("ldr %0, %1" : "=l"(context)
                : "m"(context_root->context));
            context;
        }));
    }
    {
        register u32 returned_count asm("r0") = var_r0;
        /* Both original context queries return this working word in R0;
         * only the final byte store narrows it. */
        asm("" : "+r"(returned_count));
        arg0->candidate_count = (u8)returned_count;
    }
    temp_r0_3 = RetailCall_08134094(spA0, ({
            register OwnerC1EB4 *unit_owner asm("r2") = sp9C;
            register UnitC1EB4 *unit_value asm("r1");
            /* Owned 2B: declared read of the real typed Unit pointer. */
            asm("ldr %0, %1" : "=l"(unit_value) : "m"(unit_owner->unit));
            unit_value;
        }));
    *var_r9 = (u16)temp_r0_3;
    {
        register s32 ability_limit asm("r2");
        {
            register s32 initial_index asm("r5") = 0;
            asm("" : "+r"(initial_index));
            var_r5_5 = initial_index;
        }
        ability_limit = (s32)temp_r0_3;
        asm("" : "+r"(ability_limit));
        if (var_r5_5 < ability_limit) {
        do {
            u32 ability_offset;
            register u16 ability_id asm("r1");
            register s32 pending_index asm("r10");
            {
                register u32 offset_definition asm("r0") = (u32)var_r5_5 * sizeof(u16);
                register u16 *early_base asm("r1") = spA0;
                register u16 *early_slot asm("r2");
                asm("" : "+r"(early_base));
                early_slot = (u16 *)((u8 *)early_base + offset_definition);
                asm("" : "+r"(early_slot));
                ability_id = *early_slot;
                /* The real offset survives the early read; the real loaded
                 * ID is input-only so its known u16 normalization survives. */
                asm("" : "+r"(offset_definition) : "r"(ability_id));
                ability_offset = offset_definition;
            }
            /* This snapshot really remains in SL until the post-callback
             * latch. It is not copied into a second saved low value. */
            pending_index = var_r5_5 + 1;
            asm("" : "+r"(pending_index));
            if (ability_id != 0) {
                temp_r5 = (const u8 *)RetailCall_080ccd50(ability_id, 9U);
                var_r6 = 0;
                var_r4_2 = 0;
                do {
                    u32 effect_offset=(u32)temp_r5[var_r4_2]*4u;
                    const EffectC1EB4 *effect=(const EffectC1EB4 *)(effect_offset+(u32)data_08553E70);
                    if ((RetailCall_08133970(effect->selector) << 0x18) != 0) {
                        var_r6 = 1;
                    }
                    var_r4_2 += 1;
                } while (var_r4_2 <= 2);
                if (var_r6 == 0) {
                    register UnitC1EB4 *unit asm("r0") = ({
            register OwnerC1EB4 *unit_owner asm("r2") = sp9C;
            register UnitC1EB4 *unit_value asm("r0");
            /* Owned 2B: declared read of the real typed Unit pointer. */
            asm("ldr %0, %1" : "=l"(unit_value) : "m"(unit_owner->unit));
            unit_value;
        });
                    register u16 *late_base asm("r1") = spA0;
                    asm("" : "+r"(unit), "+r"(late_base));
                    temp_r4_7 = (u16 *)((u8 *)late_base + ability_offset);
                    temp_r0_4 = (u8) RetailCall_0812f1dc((u16) (u8) RetailCall_0813413c(unit, *temp_r4_7));
                    if (temp_r0_4 == 0) {
                        *temp_r4_7 = (u16) temp_r0_4;
                    }
                }
            }
            asm("" : : "r"(pending_index));
            var_r5_5 = pending_index;
            {
                register u16 *limit_root asm("r2") = var_r9;
                /* Owned 2B: this is the post-callback count observation. */
                asm("ldrh %0, %1" : "=l"(ability_limit) : "m"(*limit_root));
            }
        } while (var_r5_5 < ability_limit);
        }
    }
    {
        u16 *compact_count;
        {
            register s32 initial_index asm("r5") = 0;
            asm("" : "+r"(initial_index));
            var_r5_6 = initial_index;
        }
        compact_count = var_r9;
        asm("" : "+l"(compact_count));
        if (var_r5_6 < (s32)*var_r9) {
        copy_slot4=&data_0836D4BC;
        asm("" : "+r"(copy_slot4));
        {
            register u16 *next_cursor asm("r6") = &arg0->abilities[1];
            asm("" : "+r"(next_cursor));
            var_r6_2 = next_cursor;
        }
        {
            register OutputC1EB4 *cleanupRoot asm("r4") = arg0;
            /* This moving first cursor is formed at cleanup, after its actual
             * second cursor. It is not the earlier stable ability-list base. */
            asm("" : "+r"(cleanupRoot) : "r"(var_r6_2));
            var_r4_3 = cleanupRoot->abilities;
        }
        do {
            if (*({
                register u32 slot_address asm("r0") = (u32)var_r5_6 * sizeof(u16);
                register u16 *cleanup_base asm("r2") = spA0;
                /* Owned 2B: actual address addition, preserving native operand order. */
                asm("add %0, %1, %0" : "+l"(slot_address) : "l"(cleanup_base) : "cc");
                (u16 *)slot_address;
            }) == 0) {
                temp_r1_3 = *compact_count;
                asm("" : "+r"(temp_r1_3));
                if ((s32) (temp_r1_3 - 1) > 0) {
                    register s32 next_index asm("r2") = var_r5_6 + 1;
                    /* The original size uses count - next_index, retaining
                     * the loaded count separately from the guard's count-1. */
                    asm("" : "+r"(next_index));
                    RetailCall_08142250(var_r4_3, var_r6_2, (temp_r1_3 - next_index) * 2, *copy_slot4);
                }
                var_r6_2--;
                var_r4_3--;
                var_r5_6 -= 1;
                *compact_count -= 1;
            }
            var_r6_2++;
            var_r4_3++;
            var_r5_6 += 1;
            compact_count = var_r9;
            asm("" : "+l"(compact_count));
        } while (var_r5_6 < (s32) ({
            register u16 *limit_root asm("r1") = var_r9;
            register u32 limit_value asm("r1");
            /* Owned 2B: reread after the possible count-decrement store. */
            asm("ldrh %0, %1" : "=l"(limit_value) : "m"(*limit_root));
            limit_value;
        }));
    }
    }
    {
        register u16 *shuffle_count asm("r5");
        var_r6_3 = 0;
        asm("" : "+r"(var_r6_3));
        {
            register u16 *entry_root asm("r2") = var_r9;
            register u32 entry_count asm("r2");
            /* Owned 2B: the pretest is a separate actual count observation;
             * its low base dies before the persistent RNG-phase base. */
            asm("ldrh %0, %1" : "=l"(entry_count) : "m"(*entry_root));
            if (var_r6_3 < (s32)entry_count) {
            u16 *shuffle_base;
            shuffle_count = var_r9;
            asm("" : "+r"(shuffle_count));
            shuffle_base = spA0;
            asm("" : "+l"(shuffle_base));
        do {
            temp_r4_8 = RetailCall_08142950((s32) (s16) RetailCall_08002804(), (s32) *shuffle_count);
            temp_r0_5 = RetailCall_08142950((s32) (s16) RetailCall_08002804(), (s32) *shuffle_count);
            if (temp_r4_8 != temp_r0_5) {
                temp_r2 = &shuffle_base[temp_r4_8];
                temp_r3_7 = *temp_r2;
                temp_r1_4 = &shuffle_base[temp_r0_5];
                *temp_r2 = *temp_r1_4;
                *temp_r1_4 = temp_r3_7;
            }
            var_r6_3 += 1;
        } while (var_r6_3 < (s32) *shuffle_count);
    }
    }
        }
    temp_r4_9 = (u8) RetailCall_080cdb9c(sp9C->unit);
    if ((temp_r4_9 == 0) && (RetailCall_080c7ea4(({
            register OwnerC1EB4 *unit_owner asm("r2") = sp9C;
            register UnitC1EB4 *unit_value asm("r0");
            /* Owned 2B: first property observation uses its actual R2 root. */
            asm("ldr %0, %1" : "=l"(unit_value) : "m"(unit_owner->unit));
            unit_value;
        }), 2U) != 0x3C) && (RetailCall_080c7ea4(({
            register OwnerC1EB4 *unit_owner asm("r1") = sp9C;
            register UnitC1EB4 *unit_value asm("r0");
            /* Owned 2B: the real Unit read has its original low address root. */
            asm("ldr %0, %1" : "=l"(unit_value) : "m"(unit_owner->unit));
            unit_value;
        }), 2U) != 0x3D)) {
        {
            register u16 *append_count asm("r2") = var_r9;
            /* The same real low count address spans the ability-zero store
             * and the following reload/increment. Do not cache the value. */
            asm("" : "+r"(append_count));
            *({
                register u32 slot_address asm("r0") = (u32)*append_count * sizeof(u16);
                register u16 *append_base asm("r1") = spA0;
                /* Owned 2B: address for the actual zero-ability store. */
                asm("add %0, %1, %0" : "+l"(slot_address) : "l"(append_base) : "cc");
                (u16 *)slot_address;
            }) = (u16)temp_r4_9;
            *append_count += 1;
        }
        final_random=(s16)RetailCall_08002804();
        temp_r4_10 = ({
            register u16 *after_rng_count asm("r2") = var_r9;
            asm("" : "+r"(after_rng_count));
            *after_rng_count;
        });
        temp_r0_6 = RetailCall_08142950(final_random, (s32) temp_r4_10);
        temp_r4_11 = temp_r4_10 - 1;
        if (temp_r0_6 != temp_r4_11) {
            temp_r2_2 = &spA0[temp_r0_6];
            temp_r3_8 = *temp_r2_2;
            temp_r0_7 = &spA0[temp_r4_11];
            *temp_r2_2 = *temp_r0_7;
            *temp_r0_7 = temp_r3_8;
        }
    }
}
