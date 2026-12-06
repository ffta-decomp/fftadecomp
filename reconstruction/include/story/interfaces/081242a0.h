typedef unsigned char u8;typedef signed char s8;typedef unsigned short u16;typedef unsigned int u32;
struct Template {u8 id,job,prefix[3],x,y,z,rest[34];u16 flags;u8 tail[4];};
struct Unit {u8 prefix[40];u16 flags;u8 middle[204],x,y,z,previous_x,previous_y,tail[13];};
struct Actor {struct Unit *unit;u8 prefix[44];u32 flags;};
struct SpecialRef {u32 unknown;struct Unit *unit;};
extern const u8 *gTemplateTables[];extern const struct Template gDefaultTemplate;extern struct Unit gUnitPool[24];
extern void (*gCopyTemplate)(void*,const void*,u32);
extern struct Unit *NFindSpecial(u8),*NFindUnit(u8),*NFindEmpty(u8);
extern struct SpecialRef *NSpecialRef(u8);
extern void NConstruct(struct Unit*,const struct Template*,u8),NFinishActor(struct Actor*,u8,u8);
extern void *NActorSystem(void);extern struct Actor *NFindActor(void*,struct Unit*),*NCreateActor(void*,struct Unit*);













#define OFFSET(t,m) ((u32)&((t*)0)->m)
typedef char template_size[(sizeof(struct Template)==48)?1:-1];
typedef char template_flags[(OFFSET(struct Template,flags)==42)?1:-1];
typedef char unit_size[(sizeof(struct Unit)==264)?1:-1];
typedef char unit_position[(OFFSET(struct Unit,x)==246)?1:-1];
