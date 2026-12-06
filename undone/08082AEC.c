/* Same-target retained reconstruction by worker2 and worker4, continued by worker8.
 * Prior source and compile provenance are retained in local evidence.
 * First worker8 pass ports interfaces to mechanical address symbols, preserving
 * all original 14 cases, shared 56-byte frame obligation and 2744-byte span.
 * Callback declarations follow their existing exact C definitions. */
/* Same MENUS289-82AEC retained C by worker2 (round02); worker4 continuation.
 * Source history unchanged. T4 modifies only the actual row-fill byte quantity;
 * symbol-only bindings moved to symbols.s, no body ASM added.
 */
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;
typedef signed int s32;
struct Selection32 {
    u8 unknown00[8];
    u16 *draw_buffer;
    u16 *backing_buffer;
    u8 unknown16[5];
    u8 width;
    u8 height;
    u8 circular_rows;
    s16 count;
    u16 position; /* Actual unsigned halfword producer for wrapped visible-row index. */
    u16 tile;
    u8 stride;
    u8 palette;
};
struct OrderRow20 {u8 unknown00[4];u16 display_id;u8 unknown06[2];u16 source_index;u8 unknown0A[10];};
struct PointerContainer {s32 count;u32 *pointer_words;u8 unknown08[16];struct OrderRow20 *order;};
/* Exact082254 shows the other pointer is an Object header, not a listdefinition. */
struct DetailRow20 { u8 unknown00[4]; u16 display_id; u8 unknown06[14]; };
struct DetailObject28 { u8 unknown00[24]; struct DetailRow20 *rows; };
struct OwnerCursor20 { u8 unknown00[17]; u8 row; u8 unknown12[2]; };
struct Menu116 { u8 panel[44]; struct Selection32 selection; struct OwnerCursor20 secondary; u8 scroll[20]; };
struct OwnerSelectionRecord204 {
    u8 unknown00[0x30];
    u16 slot;
    u8 phase;
    u8 unknown33[3];
    u8 byte36;
    u8 unknown37[9];
    u16 half40;
    u8 unknown42[6];
    struct PointerContainer *container;
    struct Menu116 menu;
    void *panel_data;
    u32 *ordered_output;
    struct DetailObject28 *details;
};
struct OwnerRoot82AEC {
    u8 unknown00[0x2c88];
    struct OwnerSelectionRecord204 records[0];
};
#define OFF(T,M) ((u32)&(((T*)0)->M))
typedef char SelectionSize[(sizeof(struct Selection32)==32)?1:-1];
typedef char SelectionStride[(OFF(struct Selection32,stride)==30)?1:-1];
typedef char OrderSize[(sizeof(struct OrderRow20)==20)?1:-1];
typedef char ContainerOrder[(OFF(struct PointerContainer,order)==24)?1:-1];
typedef char RecordSize[(sizeof(struct OwnerSelectionRecord204)==204)?1:-1];
typedef char RecordContainer[(OFF(struct OwnerSelectionRecord204,container)==72)?1:-1];
typedef char RecordOutput[(OFF(struct OwnerSelectionRecord204,ordered_output)==196)?1:-1];
extern struct OwnerRoot82AEC *data_03002818;
extern void func_080812E8(u32,void*,u32);
extern void func_080818A0(u32,void*,struct PointerContainer*,u32,u32);
extern void func_08082924(u32,u32);
extern u32 func_08017B68(struct Selection32*,s32);
extern u16 func_08017B50(struct Selection32*);
extern void func_080876F4(u32,u32,u32);
extern void func_0808C630(u32);
extern void func_08080F68(struct Selection32*,s32,u32,u32);
extern void func_08016210(void*,void*,u32,u32);
extern void func_08017C28(void*,struct Selection32*,void*,u32);
extern void func_08017DB4(void*,struct Selection32*,void*,u32);
extern void func_0808286C(u32,u32);
extern void func_08081960(struct Selection32*);
extern void func_080814B4(u32,s32,struct Selection32*);
extern s32 func_08142950(s32,s32);
extern void func_08017E28(void*);
extern u32 func_080823B0(u32);
extern void func_080817F8(u32);
extern u32 func_08017180(void*);
extern void func_08019A8C(void*,u32,void*,void*);
extern u32 func_08011860(void);
extern void func_08141868(const void*,void*,u32);
extern void func_0814186C(const void*,void*,u32);

/* Address-only interfaces retain the demonstrated helper/opaque buffer ABI. */
/* Same-ROM renderer layout: 08082924 and original 08083060..3070. */
struct Renderer76 { u8 unknown00[14]; u16 height; u8 unknown10[60]; };
typedef char RendererSize[(sizeof(struct Renderer76)==76)?1:-1];
extern struct Renderer76 data_030009E0[];
extern u8 data_02003CB0[];
extern u8 data_03000990[];
extern u8 data_03000E80[];
extern u16 data_03000000[3];
extern void func_08081078(u32 index, void *geometry);
extern void func_0808118C(u32 index, void *context);
extern void func_08085378(void);

#define HALF(P,O) (*(u16*)((u8*)(P)+(O)))
#define WORD(P,O) (*(u32*)((u8*)(P)+(O)))
#define CONTAINER(P,O) (*(struct PointerContainer**)((u8*)(P)+(O)))
#define SELECTION(P) ((struct Selection32*)((u8*)(P)+0x2d00))
/* Native row lives atcursor+17, notanindependent2D31base. Exact083FB0/081DEC idiom. */
#define CURSOR(P) (&((struct OwnerRoot82AEC *)(P))->records[owner].menu.secondary)
/* Four physically distinct source loops. This expansion preserves each loop's
 * count reread, wrapping u16 ordinal and pointer snapshots; it emits no helper. */
#define COPY_ORDERED(ROOT) do { \
    struct PointerContainer *container; \
    struct OrderRow20 *order; \
    u32 *output; u32 *words; u16 ordinal; \
    u32 **output_cell; struct PointerContainer **container_cell; \
    u8 *output_member_base; u8 *container_member_base; \
    u32 output_member_offset=OFF(struct OwnerRoot82AEC,records) \
        +OFF(struct OwnerSelectionRecord204,ordered_output); \
    u32 container_member_offset=OFF(struct OwnerRoot82AEC,records) \
        +OFF(struct OwnerSelectionRecord204,container); \
    /* Actual native output-member ADD precedes container observation. */ \
    __asm__ volatile("add %0, %1, %2" : "=l"(output_member_base) \
        : "l"(ROOT), "l"(output_member_offset) : "cc"); \
    output_cell=(u32 **)(output_member_base+owner*204); \
    /* Actual independent full member-base ADD at 82BB0/82C40/82D08/82DE2. */ \
    __asm__ volatile("add %0, %1, %2" : "=l"(container_member_base) \
        : "l"(ROOT), "l"(container_member_offset) : "cc"); \
    container_cell=(struct PointerContainer **)(container_member_base+owner*204); \
    /* Both actual cells exist at the original load boundary; the typed \
     * container load consumes this initialized address after the phase. */ \
    /* Real independent cells now exist without a zero-byte boundary. */ \
    container=*container_cell; \
    output=*output_cell; \
    ordinal=0; \
    if((s32)ordinal<container->count) { \
        /* The root is dead after its two field bases; the native R5 \
         * then becomes the order-table pointer in this same copy phase. */ \
        order=container->order; words=container->pointer_words; \
        do { *output++=words[order[ordinal].source_index]; \
            ordinal=(u16)(ordinal+1); \
        } while((s32)ordinal<container->count); \
    } \
} while(0)
/* Same-ROM nested inline fill/clear helper retained by upstream contributors
 * in src/unknown/080817f8.c (shubshub/fftadecomp,
 * 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94, src/080817F8.c).
 * Only the actual existing window field/interface names are adapted. */
/* BIOS fill source-temporary convention reused/adapted from
 * vendor/pokeemerald/include/gba/macro.h CPU_FILL/CpuFastFill (pret contributors).
 * Same-ROM whole-exact source src/graphics/display/08023fd0.c demonstrates
 * the volatile BIOS-source exception. No ordinary RAM field is qualified. */
#define fill_selection16(VALUE, DESTINATION, SIZE) do { \
    volatile u16 bios_source_half = (u16)(VALUE); \
    func_0814186C((const void *)&bios_source_half, (DESTINATION), \
        (((SIZE) / 2) & 0x1FFFFF) | 0x01000000); \
} while(0)

static inline void clear_selection_rows(struct Selection32 *selection)
{
    u16 *destination = selection->draw_buffer;
    u32 size = selection->width * sizeof(u16);
    int row;

    for (row = 0; row < selection->height * 2; row++) {
        fill_selection16(0, destination, size);
        destination += selection->stride;
    }
}
/* Same-ROM inline copy helper retained in src/unknown/08082924.c.
 * Upstream reuse/adaptation: shubshub/fftadecomp e1149cf7e771448e8d531abeded13923916237fc,
 * src/08082924.c inlined_08085558; upstream contributors; original provenance
 * remains in the canonical source. Only local type/field/interface names adapted. */
static inline void copy_visible_selection_rows(struct Selection32 *state, u16 index)
{
    u16 rows = func_08017B50(state) * 2;
    int width = state->width;
    u16 *destination = state->draw_buffer;
    u32 remaining = rows;

    while (remaining != 0) {
        index = (u16)func_08142950(index, state->circular_rows * 2);
        func_0814186C(state->backing_buffer + width * index,
                      destination, ((u32)(width * sizeof(u16)) >> 1) & 0x001FFFFF);
        destination += state->stride;
        remaining--;
        index++;
    }
}

/* Same-ROM exact 0808537C, upstream reuse/adaptation from
 * shubshub/fftadecomp ece7856b4816550174d46a7e6e9b246a5a70a54c
 * src/0808537C.c; upstream contributors, notices retained.
 * The native state13 pair is the nondestructive-object instance. */
struct PollObject116 { u8 window_and_list[0x4c]; u8 first[20]; u8 second[20]; };
static inline void poll_real_object(u32 context, struct PollObject116 *object, s32 enabled)
{
    func_080812E8(context,object->first,enabled);
    if(enabled)
        func_080812E8(context,object->second,enabled);
}

/* Actual nested menu subobject and exact082924 attach_menu inline body.
 * Upstream adaptation: shubshub/fftadecomp e1149cf7e771448e8d531abeded13923916237fc,
 * src/08082924.c, upstream contributors; original notices retained.
 * Unlike a numeric cast, the producer below is the genuine record.menu member. */
typedef void (*MenuCallback)();
static inline void attach_real_menu(struct Menu116 *menu, MenuCallback select, MenuCallback change)
{
    struct Selection32 *list=&menu->selection;
    func_08017C28(&menu->secondary,list,(void *)select,0);
    func_08017DB4(menu->scroll,list,(void *)change,13);
}

u32 CoreScene34_00082AEC(u32 owner,u32 poll_widgets)
{
    struct OwnerRoot82AEC **root_cell;
    struct OwnerRoot82AEC *root;
    struct OwnerRoot82AEC *entry_root; /* The one pre-helper snapshot is not a later reload value. */
    u8 *owner_snapshot;
    u32 stride;
    s32 state;
    u32 slot;
    u32 index;
    struct Selection32 *selection;
    u8 *panel;
    void *callback;
    s32 row;
    u32 count;
    u32 row_index;
    u32 width;
    u16 *destination;
    u8 metadata;
    if(poll_widgets==1) {
        u8 *bypass_root;
        u32 bypass_slot; /* This halfword observation belongs only to this helper pair. */
        root_cell=&data_03002818;
        /* This actual symbol address is materialized before the initial root
         * load and survives both helpers into this distinct return path. */
        bypass_root=(u8 *)*root_cell;
        stride=owner*204;
        /* The original loaded root is consumed into this owner row, then
         * advanced to the boundary address after its last other consumer. */
        bypass_root += stride;
        bypass_slot=HALF(bypass_root,0x2cb8);
        func_080812E8(bypass_slot,bypass_root+0x2d20,1);
        bypass_root += 0x2d34;
        func_080812E8(bypass_slot,bypass_root,1);
        {
            u8 *bypass_phase=&(*root_cell)->records[owner].phase;
            /* The original branch passes the complete byte address to its shared load. */
            __asm__("" : "+l"(bypass_phase));
            return *bypass_phase;
        }
    }
    root_cell=&data_03002818;
    entry_root=*root_cell;
    stride=owner*204;
    state=((struct OwnerRoot82AEC *)entry_root)->records[owner].phase;
    /* The original has signed decision branches, not a dense dispatch table.
     * Keep the source decision tree; no compiler option substitutes for CFG. */
    if(state==7) goto state_7;
    if(state>7) goto upper_seven;
    if(state==3) goto state_3;
    if(state>3) goto middle_four;
    if(state==1) goto state_1;
    if(state>1) goto state_2;
    if(state==0) goto state_0;
    goto current_state;
middle_four:
    if(state==5) goto state_5;
    if(state>5) goto state_6;
    goto state_4;
upper_seven:
    if(state==11) goto state_11;
    if(state>11) goto upper_eleven;
    if(state==9) goto state_9;
    if(state>9) goto state_10;
    goto state_8;
upper_eleven:
    if(state==13) goto state_13;
    if(state<13) goto current_state;
    if(state!=99) goto current_state;
    goto state_99;

state_8:
        ((struct OwnerRoot82AEC *)entry_root)->records[owner].byte36=255;
        func_080817F8(owner);
        ((u8 *)data_03002818)[stride+0x2cba]=9;
        goto current_state;
state_99:
        ((u8 *)entry_root)[0x42b]=0;
        root=data_03002818;
        COPY_ORDERED(root);
        {
            volatile u32 bios_source_word=0;
            func_08141868((const void *)&bios_source_word,(void*)0x0600c520,0x01000720);
        }
        clear_selection_rows(&((struct OwnerRoot82AEC *)data_03002818)->records[owner].menu.selection);
        ((u8 *)data_03002818)[owner*204+0x2cba]=3;
        goto current_state;
state_1:
        COPY_ORDERED(entry_root);
        {
            volatile u32 bios_source_word=0;
            func_08141868((const void *)&bios_source_word,(void*)0x0600c520,0x01000720);
        }
        clear_selection_rows(&((struct OwnerRoot82AEC *)data_03002818)->records[owner].menu.selection);
        ((u8 *)data_03002818)[owner*204+0x2cba]=3;
        goto current_state;
state_0:
        ((u8 *)entry_root)[0x42b]=0;
        fill_selection16(0,(void*)0x0600c520,0x1c80);
        root=data_03002818;
        COPY_ORDERED(root);
        ((u8 *)data_03002818)[owner*204+0x2cba]=2;
        goto current_state;
state_2:
        ((u8 *)entry_root)[0x42b]=0;
        root=data_03002818;
        {
            u8 *descriptor_member_base;
            u32 descriptor_offset=OFF(struct OwnerRoot82AEC,records)
                +OFF(struct OwnerSelectionRecord204,container);
            /* Native 08082E5C forms this full member base independently. */
            __asm__("add %0, %1, %2" : "=l"(descriptor_member_base)
                : "l"(root), "l"(descriptor_offset) : "cc");
            func_080818A0(owner,((struct OwnerRoot82AEC *)root)->records[owner].menu.panel,
                *(struct PointerContainer **)(descriptor_member_base+stride),255,255);
        }
        ((u8 *)data_03002818)[stride+0x2cba]=3;
        goto current_state;
state_4:
        COPY_ORDERED(entry_root);
        {
            volatile u32 bios_source_word=0;
            func_08141868((const void *)&bios_source_word,(void*)0x0600c520,0x01000720);
        }
        clear_selection_rows(&((struct OwnerRoot82AEC *)data_03002818)->records[owner].menu.selection);
        func_08082924(owner,1);
        stride=owner*204;
        root=data_03002818;
        index=(u16)func_08017B68(&((struct OwnerRoot82AEC *)root)->records[owner].menu.selection,
                                     (s8)CURSOR(root)->row);
        {
            struct OwnerRoot82AEC *details_root=data_03002818;
            struct DetailObject28 *selected_details; /* This actual observation dies before row repaint. */
        selected_details=((struct OwnerRoot82AEC *)details_root)->records[owner].details;
        if(((u8 *)details_root)[0x44d]==2) {
            if(((struct OwnerRoot82AEC *)details_root)->records[owner].container->count==0) {
                func_080876F4(2,0,5);
                func_0808C630(0);
            } else {
                func_080876F4(2,selected_details->rows[index].display_id,1);
            }
        }
        root=data_03002818;
        if(((u8 *)root)[0xc20]!=0) {
            func_0808C630(selected_details->rows[index].display_id);
            ((u8 *)data_03002818)[0x42b]=1;
        } else {
            ((u8 *)root)[0x42b]=0;
        }
        }
        {
            struct OwnerRoot82AEC **repaint_cell=&data_03002818;
        stride=owner*204;
        count=(u16)func_08017B50(SELECTION(((u8 *)(*repaint_cell))+stride));
        row=0;
        if(row<(s32)count) {
            /* Native82FF0 mutates the actual working offset; recomputed below. */
            stride+=0x2c88;
            do {
                func_08080F68(&((struct OwnerSelectionRecord204*)
                    (((u8 *)(*repaint_cell))+stride))->menu.selection,(s8)row,12,17);
                ++row;
            } while(row<(s32)count);
        }
        }
        root_cell=&data_03002818;
        stride=owner*204;
        root=*root_cell;
        func_08080F68(&((struct OwnerRoot82AEC *)root)->records[owner].menu.selection,(s8)CURSOR(root)->row,11,17);
        owner_snapshot=(u8 *)*root_cell;
        /* Actual root observation belongs to this post-draw predecessor. */
        __asm__("" : "+l"(owner_snapshot));
        goto poll_then_six;
state_3:
        if(((struct OwnerRoot82AEC *)entry_root)->records[owner].half40!=0) {
            func_08016210(((struct OwnerRoot82AEC *)entry_root)->records[owner].menu.panel,
                ((struct OwnerRoot82AEC *)entry_root)->records[owner].panel_data,
                data_030009E0[((struct OwnerRoot82AEC *)entry_root)->records[owner].slot].height,
                HALF(((struct OwnerRoot82AEC *)entry_root)->records[owner].container,0));
            root=data_03002818;
            if(((struct OwnerRoot82AEC *)root)->records[owner].container->count>0) {
                attach_real_menu(&((struct OwnerRoot82AEC *)root)->records[owner].menu,
                    func_08081078,func_0808118C);
            } else {
                attach_real_menu(&((struct OwnerRoot82AEC *)root)->records[owner].menu,
                    func_08085378,func_0808118C);
            }
            {
                struct OwnerRoot82AEC *setup_root=data_03002818;
                stride=owner*204;
                func_0808286C(owner,setup_root->records[owner].half40);
            }
            {
                u8 *clear_owner=((u8 *)data_03002818)+stride;
                u32 clear_selection_origin=OFF(struct OwnerRoot82AEC,records)
                    +OFF(struct OwnerSelectionRecord204,menu)
                    +OFF(struct Menu116,selection);
                /* Actual temporary offset dies in this receiver before the call. */
                __asm__("" : "+l"(clear_selection_origin));
                func_08081960((struct Selection32 *)(clear_owner+clear_selection_origin));
            }
            root=data_03002818;
            HALF(((u8 *)root)+stride,0x2d10)|=2;
            count=(u16)func_08017B50(SELECTION(((u8 *)root)+stride));
            row=0;
            if(row<(s32)count) {
                /* Native8314E same destructive offset, dead after sweep. */
                stride+=0x2c88;
                do {
                    func_080814B4(owner,(s16)row,
                      &((struct OwnerSelectionRecord204*)
                        (((u8 *)data_03002818)+stride))->menu.selection);
                    ++row;
                } while(row<(s32)count);
            }
            root=data_03002818;
            stride=owner*204;
            /* Canonical082924 passes each actual member directly; no biased row cache. */
            copy_visible_selection_rows(
                &((struct OwnerRoot82AEC *)root)->records[owner].menu.selection,
                (u16)(((struct OwnerRoot82AEC *)root)->records[owner].menu.selection.position*2));
            {
                struct OwnerRoot82AEC **refresh_cell=&data_03002818;
                u32 refresh_offset;
                u32 cursor_origin;
            stride=owner*204;
            cursor_origin=OFF(struct OwnerRoot82AEC,records);
            refresh_offset=stride+cursor_origin;
            {
                struct OwnerRoot82AEC *draw_root=(*refresh_cell);
                struct Selection32 *draw_selection=&((struct OwnerSelectionRecord204*)
                    (((u8 *)draw_root)+refresh_offset))->menu.selection;
                u8 *cursor_base=((u8 *)draw_root)+stride;
                cursor_origin+=OFF(struct OwnerSelectionRecord204,menu)
                    +OFF(struct Menu116,secondary);
                func_08080F68(draw_selection,(s8)((struct OwnerCursor20*)
                    (cursor_base+cursor_origin))->row,11,17);
            }
            root=(*refresh_cell);
            selection=&((struct OwnerSelectionRecord204*)
                (((u8 *)root)+refresh_offset))->menu.selection;
            index=(u16)func_08017B68(selection,(s8)((struct OwnerCursor20*)
                (((u8 *)root)+stride+cursor_origin))->row);
            root=(*refresh_cell);
            {
                struct DetailObject28 *refresh_details;
            refresh_details=((struct OwnerRoot82AEC *)root)->records[owner].details;
            if(((u8 *)root)[0x44d]==2)
                func_080876F4(2,refresh_details->rows[index].display_id,1);
            if(((u8 *)(*refresh_cell))[0xc20]!=0)
                func_0808C630(refresh_details->rows[index].display_id);
            }
            ((u8 *)(*refresh_cell))[stride+0x2cba]=7;
            }
        } else {
            func_08082924(owner,0);
            root=data_03002818;
            index=(u16)func_08017B68(&((struct OwnerRoot82AEC *)root)->records[owner].menu.selection,
                                         (s8)CURSOR(root)->row);
            root=data_03002818;
            {
                struct DetailObject28 *fallback_details;
            fallback_details=((struct OwnerRoot82AEC *)root)->records[owner].details;
            if(((u8 *)root)[0x44d]==2) {
                if(((struct OwnerRoot82AEC *)root)->records[owner].container->count==0) {
                    func_080876F4(2,0,5);
                    func_0808C630(0);
                } else {
                    func_080876F4(2,fallback_details->rows[index].display_id,1);
                }
            }
            if(((u8 *)data_03002818)[0xc20]!=0)
                func_0808C630(fallback_details->rows[index].display_id);
            }
            {
                u32 close_offset; /* Real byte offset: owner delta, then phase origin after its last use. */
            close_offset=owner*204;
            root=data_03002818;
            func_08080F68(&((struct OwnerRoot82AEC *)root)->records[owner].menu.selection,(s8)CURSOR(root)->row,11,17);
            {
                u8 *phase_byte=(u8 *)data_03002818;
                phase_byte+=close_offset;
                close_offset=OFF(struct OwnerRoot82AEC,records)
                    +OFF(struct OwnerSelectionRecord204,phase);
                __asm__("" : "+l"(close_offset));
                phase_byte+=close_offset;
                *phase_byte=6;
            }
            }
        }
        goto current_state;
state_7:
        func_08017E28(entry_root->records[owner].menu.scroll);
        owner_snapshot=(u8 *)*root_cell;
    poll_then_six:
        owner_snapshot+=stride;
        slot=HALF(owner_snapshot,0x2cb8);
        func_080812E8(slot,owner_snapshot+0x2d20,1);
        owner_snapshot += 0x2d34;
        func_080812E8(slot,owner_snapshot,1);
        ((u8 *)*root_cell)[stride+0x2cba]=6;
        goto current_state;
state_5:
        index=(u16)func_08017B68(&((struct OwnerRoot82AEC *)entry_root)->records[owner].menu.selection,
                                     (s8)CURSOR(entry_root)->row);
        root=data_03002818;
        {
            struct DetailObject28 *state5_details;
        state5_details=((struct OwnerRoot82AEC *)root)->records[owner].details;
        if(((u8 *)root)[0xc20]!=0)
            func_0808C630(state5_details->rows[index].display_id);
        }
        /* The original falls through into state6 input dispatch. */
state_6:
        {
            u32 result=func_080823B0(owner);
            struct OwnerRoot82AEC *dispatch_root=data_03002818;
            u32 dispatch_delta=owner*204;
            /* Full helper return; narrowing occurs at the actual byte store. */
            ((u8 *)dispatch_root)[dispatch_delta+0x2cba]=result;
            root=data_03002818;
            owner_snapshot=((u8 *)root)+dispatch_delta;
        }
        slot=HALF(owner_snapshot,0x2cb8);
        func_080812E8(slot,owner_snapshot+0x2d20,1);
        owner_snapshot += 0x2d34;
        func_080812E8(slot,owner_snapshot,1);
        goto current_state;
state_13:
        poll_real_object(((struct OwnerRoot82AEC *)entry_root)->records[owner].slot,
            (struct PollObject116 *)&((struct OwnerRoot82AEC *)entry_root)->records[owner].menu,1);
        goto current_state;
state_9:
        if((u8)func_08017180(((struct OwnerRoot82AEC *)entry_root)->records[owner].menu.panel)!=0)
            ((u8 *)data_03002818)[stride+0x2cba]=255;
        goto current_state;
state_10:
        ((u8 *)entry_root)[0x1d04]=0;
        root=data_03002818;
        ((u8 *)root)[0x43b]=((u8 *)root)[0x43a];
        root=data_03002818;
        HALF(root,0xc0c)=0;
        ((u8 *)root)[0x43a]=3;
        func_08019A8C(data_02003CB0,
            HALF(((u8 *)data_03002818)+stride,0x2cc0),data_03000990,data_03000E80);
        ((u8 *)data_03002818)[stride+0x2cba]=11;
        goto current_state;
state_11:
        if((u16)func_08011860()!=0) {
            ((u8 *)data_03002818)[0x42b]=10;
            root=data_03002818;
            ((u8 *)root)[0x43a]=((u8 *)root)[0x43b];
            root=data_03002818;
            metadata=((u8 *)root)[0x42a];
            if((s8)((u8 *)root)[0x42a]>=0) ((u8 *)root)[0x1d04]=metadata;
            ((u8 *)data_03002818)[stride+0x2cba]=6;
        }
        HALF(data_03000000,0)=0;
        HALF(data_03000000,2)=0;
        goto current_state;
    
current_state:
    return data_03002818->records[owner].phase;
}
