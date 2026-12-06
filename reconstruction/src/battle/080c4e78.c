/* Complete original 080C4E78..080C50EC,628B. ASM-derived C baseline.
 * ABI/layout comparison: neighboring matched080C4B20 source, upstream
 * shubshub/fftadecomp ece7856b4816550174d46a7e6e9b246a5a70a54c.
 * Currentbody is reconstructed from thisoriginalASM, not thatneighbor'sbody.
 */
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;
typedef signed int s32;
struct PositionChoiceUnit {
    u8 unknown00[246];
    u8 x,y,direction;
};
struct PositionChoiceActor {
    struct PositionChoiceUnit *unit;
    u8 unknown04[124];
    void *scene;
};
struct DistantPositionChoice {
    struct PositionChoiceActor *actor;
    u8 unknown04[20];
    u8 x,y,direction,flags;
};
struct PositionCandidate {
    u8 x,y;
    u8 unused02[2];
};
typedef char PointStride[sizeof(struct PositionCandidate)==4?1:-1];
extern s32 CollectBattleUnitRecordAddresses(void *,struct PositionChoiceActor **) __asm__("CollectBattleActors");
extern s32 UnitFlagHalfwordHasBit12(const struct PositionChoiceUnit *) __asm__("HasUnitStatus12");
extern void *AllocateGlobalPoolBytes(u32) __asm__("AllocateGridCandidates");
extern void ReleaseGlobalPoolAllocation(void *) __asm__("ReleaseGridCandidates");
extern u32 ReadMovementValue(const struct PositionChoiceUnit *);
extern u16 NextRandom15(void);
extern s32 CanActorStopAtBattleTile(struct PositionChoiceActor *,s32,s32) __asm__("IsGridPositionAvailable");
extern s32 ChooseBattleDisplacementDirection(s8,s8) __asm__("ClassifyFacing");
/* Mode 5 of AdvanceBattleChoiceMode. Bit12 retains its physical meaning;
 * the original center denominator is total actor_count minus one. */
enum {
    BATTLE_POSITION_GRID_MAX = 15,
    BATTLE_CLUSTER_CLEARANCE = 3
};
s32 ChooseBattlePositionAwayFromUnitCluster(struct DistantPositionChoice *)
    __asm__("CoreRegion30_000C4E78");
s32 ChooseBattlePositionAwayFromUnitCluster(struct DistantPositionChoice *choice)
{
    /* NativeSP0..51 is thirteen32-bit recordaddressslots. The collector
     * has no bound argument; originalcaller capacity remains a precondition. */
    struct PositionChoiceActor *actor_records[13];
    s32 i,candidate_rejected;
    /* Original spill sequence follows these real scalar lifetimes: Y, center
     * pair, center_distance, radius, best_center_distance, actor actor_count, candidate actor_count. */
    u16 y,cluster_center_x,cluster_center_y,center_distance,search_radius,best_center_distance;
    s32 actor_count,candidate_count;
    register u32 x asm("r9");
    s32 radius_random_value;
    struct PositionCandidate *candidates;
    actor_count=CollectBattleUnitRecordAddresses(choice->actor->scene,actor_records);
    x=0;
    /* Original reuses this real LOW16 value for sumX and gridX in R9. */
    asm("" : : "r" (x));
    {
        register s32 initial_y asm("r1")=0;
        y=initial_y;
        /* The same real initialized word is published as Y before serving
         * the entry comparison; its short working phase ends at that test. */
        asm("" : "+l" (initial_y));
        if(initial_y<actor_count) {
            register struct PositionChoiceActor **actor_cursor asm("r5")=actor_records;
            register s32 remaining asm("r4");
            asm("" : : "r" (actor_cursor));
            remaining=actor_count;
            asm("" : : "r" (remaining));
            do {
                s32 has_flag12=UnitFlagHalfwordHasBit12((*actor_cursor)->unit);
                if((u8)has_flag12) {
                    struct PositionChoiceActor *actor=*actor_cursor;
                    choice->x=actor->unit->x;
                    choice->y=actor->unit->y;
                    choice->direction=actor->unit->direction;
                } else {
                    struct PositionChoiceUnit *unit=(*actor_cursor)->unit;
                    x=(u16)(x+unit->x);
                    {
                        u32 y_field=unit->y;
                        u32 prior_y=y;
                        /* Native reloads the old sum after observing the byte;
                         * retain that real independent working-value phase. */
                        asm("" : "+r" (prior_y) : "r" (y_field));
                        y=y_field+prior_y;
                    }
                }
                actor_cursor++;
                remaining--;
            } while(remaining!=0);
        }
    }
    if(actor_count>1) {
        candidate_count=0;
        candidates=AllocateGlobalPoolBytes(1024);
        cluster_center_x=(s16)x/(actor_count-1);
        cluster_center_y=(s16)y/(actor_count-1);
        search_radius=ReadMovementValue(choice->actor->unit)/10;
        radius_random_value=(s16)NextRandom15();
        {
            register s32 signed_limit asm("r4")=(s16)search_radius;
            /* Retail retains the signed radius through division and modulo,
             * then narrows only the final subtraction back to LOW16. */
            asm("" : : "r" (signed_limit));
            search_radius=signed_limit-radius_random_value%((s16)(signed_limit/3)+1);
        }
        best_center_distance=0;
        for(y=0;(s16)y<=BATTLE_POSITION_GRID_MAX;) {
            register s32 yWord asm("r8");
            x=0;
            yWord=(s32)((u32)y<<16);
            /* Retail enters with the defined X=0, then tests at the backedge. */
            asm("" : : "r" (yWord));
            do {
                s32 available;
                register s32 xWord asm("r6");
                available=CanActorStopAtBattleTile(choice->actor,(s8)x,(s8)y);
                xWord=(s32)((u32)x<<16);
                /* Native defines this real X word after the availability call
                 * and uses it through center_distance scans and the backedge. */
                asm("" : : "r" (xWord));
                if(available) {
                    s32 distance_word;
                    s32 limit_word;
                    register s32 signed_distance asm("r2");
                    distance_word=(s32)((u32)(__builtin_abs((xWord>>16)-(s16)cluster_center_x)
                            +__builtin_abs((yWord>>16)-(s16)cluster_center_y))<<16);
                    center_distance=(u32)distance_word>>16;
                    limit_word=(s32)((u32)search_radius<<16);
                    signed_distance=distance_word>>16;
                    /* The original signed center_distance is observed before the
                     * highword radius predicate and the lower-bound test. */
                    asm("" : "+l" (signed_distance));
                    if(distance_word<=limit_word) {
                        register s32 best_working_word asm("r0")=(s32)((u32)best_center_distance<<16);
                        register s32 signed_best asm("r1")=best_working_word>>16;
                        register s32 bestWord asm("r10");
                        /* Original derives the signed low comparand before
                         * retaining the same full word across the unit scan. */
                        asm("" : : "l" (signed_best));
                        bestWord=best_working_word;
                        asm("" : : "r" (bestWord));
                        if(signed_distance>=signed_best) {
                        candidate_rejected=0;
                        for(i=0;i<actor_count;i++) {
                            s32 has_flag12=UnitFlagHalfwordHasBit12(actor_records[i]->unit);
                            /* These initialized coordinate words are the real
                             * preserved operands at this callback's consumers;
                             * do not keep separate signed projection caches. */
                            asm("" : "+r" (xWord), "+r" (yWord));
                            if(!(u8)has_flag12
                               && __builtin_abs(actor_records[i]->unit->x-(xWord>>16))
                                 +__builtin_abs(actor_records[i]->unit->y-(yWord>>16))<=BATTLE_CLUSTER_CLEARANCE) {
                                goto next_grid_x;
                            }
                        }
                        /* Native rejected scans branch directly to the next
                         * grid coordinate. This initialized completion flag
                         * is observed only after all actor callbacks. */
                        asm("" : "+r" (candidate_rejected));
                        if(!candidate_rejected) {
                            register s32 tie_distance_word asm("r1")=(s32)((u32)center_distance<<16);
                            /* This postscan working word survives the two point
                             * stores and is then narrowed into the new best_center_distance. */
                            asm("" : : "l" (tie_distance_word));
                            if(tie_distance_word>bestWord)
                                candidate_count=0;
                            candidates[candidate_count].x=x;
                            candidates[candidate_count].y=y;
                            best_center_distance=(u32)tie_distance_word>>16;
                            candidate_count++;
                        }
                                            }
                    }
                }
next_grid_x:
                /* The same signed16 working word feeds all consumers and
                 * the next-coordinate update, as in the native loop. */
                {
                    register s32 next_x_word asm("r0")=xWord+0x10000;
                    /* Retail's next word independently feeds LOW16 X and its
                     * signed backedge test; it does not redefine current R6. */
                    asm("" : : "l" (next_x_word));
                    x=(u32)next_x_word>>16;
                }
            } while((s16)x<=BATTLE_POSITION_GRID_MAX);
            {
                register s32 next_y_word asm("r0")=yWord+0x10000;
                /* Same original next-word phase as X, now for the row. */
                asm("" : : "l" (next_y_word));
                y=(u32)next_y_word>>16;
            }
        }
        if(candidate_count) {
            s16 selected_candidate;
            selected_candidate=(s16)NextRandom15()%candidate_count;
            {
                u32 selected_x=candidates[selected_candidate].x;
                u32 selected_y;
                register struct DistantPositionChoice *destination asm("r3")=choice;
                /* Retail keeps this actual destination across both byte
                 * publications, independently of the selected_candidate point's R0. */
                asm("" : : "l" (destination), "r" (selected_x));
                destination->x=selected_x;
                selected_y=candidates[selected_candidate].y;
                destination->y=selected_y;
                /* Original consumes the two observed bytes, not fresh reads
                 * through the destination after publishing the pair. */
                {
                    s32 direction_x=(s8)(cluster_center_x-selected_x);
                    /* R3 still holds the actual destination while native X
                     * delta is formed; its next phase begins at cluster_center_y. */
                    asm("" : : "l" (destination), "r" (direction_x));
                    choice->direction=ChooseBattleDisplacementDirection((s8)direction_x,
                                                      (s8)(cluster_center_y-selected_y));
                }
            }
            {
                register u32 prior_flags asm("r1")=choice->flags;
                /* The real pre-update flag byte is held in R1 while the
                 * independent literal mask and OR result occupy R0. */
                asm("" : : "l" (prior_flags));
                {
                    register u32 updated_flags asm("r0")=prior_flags|2;
                    /* Retail retains the OR result in R0 across the actual
                     * destination-pointer reload immediately before store. */
                    asm("" : : "l" (updated_flags));
                    choice->flags=updated_flags;
                }
            }
        }
        ReleaseGlobalPoolAllocation(candidates);
    }
    return 0;
}
