#include "story/interfaces/081242a0.h"
/* Script-selected unit creation/reuse; recruitment meaning is not established. */
struct Actor *SceneActionDependency_001242A0(u8 id,u8 x,u8 y,u8 z,u8 flag_selector,u8 job,u8 mode)
{
    struct Template definition;
    struct Actor *actor=0;
    struct Unit *unit;
    int signed_id;
    register u32 shifted_producer asm("r0");
    register int signed_id_word asm("r5");
    register int actor_group asm("r6");
    switch(mode) {
    case 0: break;
    case 1:
    case 2: {
    if ((u8)(id-20)<=3) {
        register const u8 **tables asm("r1")=gTemplateTables;
        asm("" : "+r"(tables));
        gCopyTemplate(&definition,tables[1]+(id*48-960),48);
    }
    else gCopyTemplate(&definition,&gDefaultTemplate,48);
    shifted_producer=(u32)id<<24;
    asm("" : "+r"(shifted_producer));
    signed_id=(int)shifted_producer>>24;
    signed_id_word=(int)shifted_producer;
    asm("" : "+r"(signed_id_word) : "r"(signed_id));
    if (signed_id>=0) definition.id=id;
    if (job>1) definition.job=job;
    definition.x=x; definition.y=y; definition.z=z;
    {
        register struct Template *store_base asm("r2")=&definition;
        u32 flags;
        asm("" : "+r"(store_base));
        flags=definition.flags;
        if (flag_selector==1) flags|=0x8000;
        store_base->flags=flags;
    }
    {
        register struct Template *store_base asm("r2")=&definition;
        u32 flags;
        asm("" : "+r"(store_base));
        flags=definition.flags;
        if (flag_selector==2) flags|=0x2000;
        store_base->flags=flags;
    }
    {
        register struct Template *store_base asm("r2")=&definition;
        u32 flags;
        asm("" : "+r"(store_base));
        flags=definition.flags;
        if (flag_selector==3) flags|=0x1000;
        store_base->flags=flags;
    }
    if (id==255) {
        register struct Unit *cursor asm("r2")=gUnitPool;
        int slot;
        asm("" : "+r"(cursor));
        slot=0;
        actor_group=178;
        asm("" : "+r"(actor_group) : "r"(slot));
        for(;slot<24;) {
            if (cursor->flags&0x400) {unit=cursor;goto unit_selected;}
            ++slot;
            {
                register u32 displacement asm("r0")=sizeof(struct Unit);
                asm("" : "+r"(displacement));
                cursor=(struct Unit *)((u8 *)cursor+displacement);
            }
        }
        goto allocate;
    } else {
        if (signed_id<0) unit=NFindSpecial(id);
        else unit=NFindUnit(id);
        actor_group=id-77;
        asm("" : "+r"(actor_group));
    }
unit_selected:
    if (!unit) {
allocate:
        unit=NFindEmpty(0);
        NConstruct(unit,&definition,0);
        if (signed_id_word<0) NSpecialRef(id)->unit=unit;
    } else {
existing:
        actor=NFindActor(NActorSystem(),unit);
        if (actor) goto finish;
        {
            register u8 *position asm("r0")=&unit->x;
            asm("" : "+r"(position));
            {
                register u32 store_x asm("r1")=x;
                asm("" : "+r"(store_x) : "r"(position));
                *position=store_x;
            }
            ++position;
            asm("" : "+r"(position));
            {
                register u32 store_y asm("r2")=y;
                asm("" : "+r"(store_y) : "r"(position));
                *position=store_y;
            }
            ++position;
            asm("" : "+r"(position));
            *position=z;
        }
        {
            register const struct Template *template_flags asm("r1")=&definition;
            register u32 flags asm("r0");
            register u32 additions asm("r1");

            asm("" : "+l"(template_flags));
            flags=unit->flags;
            asm("" : "+l"(flags));
            additions=template_flags->flags;
            asm("" : "+l"(additions));
            flags|=additions;
            asm("" : "+l"(flags));
            unit->flags=flags;
        }
    }
    actor=NCreateActor(NActorSystem(),unit);
    actor->unit->previous_x=actor->unit->x;
    actor->unit->previous_y=actor->unit->y;
finish:
    {
        register u32 group_view asm("r0")=(u8)actor_group;
        asm("" : "+r"(group_view));
        if (group_view<=3) actor->flags|=4;
    }
    NFinishActor(actor,0,0);
    break;
    }
    }
    return actor;
}

/* Existing selected CompilerCallViaR3 at142250; declaration-only binding. */
