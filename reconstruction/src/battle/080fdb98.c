typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef signed short s16;
typedef struct Node Node;
typedef struct Actor Actor;
typedef struct Record Record;
typedef struct Event {u16 state,unknown2;Record *record;u8 *result;unsigned unknown12[2];u16 value,camera;} Event;
typedef struct Work {s16 x,y;u16 timer;u8 value,camera,completion,unknown9[3];u8 *result;u16 palette[16];Actor *actor,*target;Node *script,*scripts[2],*initial;Record *record;Node *actor_task,*unpolled;} Work;
typedef struct Pair {s16 x,y;} Pair;
typedef struct Offsets {Pair pair[4];} Offsets;
extern u16 PaletteHalfwordsView[] __asm__("Import_080FDB98_PaletteHalfwords");
extern const Offsets ActorOffsets;
extern void CpuSet(const void *,void *,unsigned);
extern Node *CreateInitial(Record *,const void *,u8,u8,const s16 *,void *);
extern Node *PollInitial(Node *);
/* Raw R2/SP12 words: unchanged native callee captures LOW16 before use. */
extern Node *CreateActorEffect(Record *,Actor **,unsigned,u8,u8 *,const void *,u16,unsigned,void *);
extern void ProjectActor(Actor *,s16 *,s16 *);
extern int ActorDirection(Actor *);
extern void PlaceResource(const void *,unsigned,unsigned,int,int,unsigned);
extern Node *CreateScript(const void *,void *);
extern void ConfigureScript(Node *,u8,u8);
extern Node *CreateChildScript(const void *,void *);
extern Node *CreateContinuation(const void *,unsigned,unsigned,unsigned,void *);
extern unsigned PollScripts(Node **,unsigned);
extern Node *PollScript(Node *);
extern unsigned LayerMask(u8);
extern u16 DisplayShadow;
extern void SetActorFlag(Actor *,u8);
extern void CancelActorTask(Node *);
extern Node *CreateActorContinuation(Actor *,u8,u8 *,const void *,u16,u16,void *);
extern Record *SelectTarget(Record *,u8);
extern Actor *ResolveRecord(Record *,s16 *,s16 *,s16 *);
extern unsigned RequestCamera(Actor *,u8);
extern unsigned CameraBusy(void);
extern unsigned ApplyEffectGate(Record *,u16);
extern unsigned ActorReady(Actor *);
extern const u8 InitialSequence[],FirstActorSequence[],SecondActorSequence[],ScreenResource[],ScreenScript[],ScriptA[],ScriptB[],ScriptC[],ScriptD[],FirstContinuation[],SecondContinuation[];
unsigned RemainingBand43_000FDB98(void *parent,Event *event,Work *work)
{
    switch(event->state) {
    case 0:
        work->record=event->record;
        work->result=event->result;
        work->value=event->value;
        work->camera=event->camera;
        CpuSet((void *)PaletteHalfwordsView,work->palette,16);
        work->initial=CreateInitial(work->record,InitialSequence,2,7,0,parent);
        *work->result=0;
        break;
    case 256:
        {
            register Node *completed asm("r3")=PollInitial(work->initial);
            asm("" : "+r" (completed));
            work->initial=completed;
            if(completed==0) {
                register unsigned value asm("r4")=52;
                if(work->value==6) value=84;
                asm("" : "+r" (value));
                work->actor_task=CreateActorEffect(work->record,&work->actor,value,1,&work->completion,FirstActorSequence,5,(unsigned)completed,parent);
                event->state++;
            }
        }
        break;
    case 257:
        {
            Offsets offsets=ActorOffsets;
            s16 x,y;
            Pair *offset;
            int direction;
            int pair_byte_displacement;
            register unsigned offset_x asm("r3");
            register unsigned out_x_word asm("r4");
            register unsigned out_y_word asm("r5");
            unsigned table_y_word;
            register const void *resource asm("r1");
            if(work->completion==0) break;
            ProjectActor(work->actor,&x,&y);
            direction=ActorDirection(work->actor);
            resource=ScreenResource;
            asm("" : "+r" (resource));
            pair_byte_displacement=(s8)direction * (int)sizeof(Pair);
            offset=(Pair *)((unsigned)pair_byte_displacement+(unsigned)&offsets);
            offset_x=(u16)offset->x;
            asm("" : "+r" (offset_x));
            out_x_word=(u16)x;
            asm("" : "+r" (out_x_word));
            offset_x=(unsigned)(int)(s16)(offset_x+out_x_word);
            table_y_word=(u16)offset->y;
            out_y_word=(u16)y;
            asm("" : "+r" (out_y_word) : "r" (table_y_word), "r" (offset_x));
            table_y_word+=out_y_word;
            asm("" : "+r" (table_y_word));
            PlaceResource(resource,1,3,(int)offset_x,(s16)table_y_word,0);
            work->script=CreateScript(ScreenScript,parent);
            ConfigureScript(work->script,8,255);
            if(work->value!=6) {
                work->scripts[0]=CreateChildScript(ScriptA,parent);
                work->scripts[1]=CreateChildScript(ScriptB,parent);
            } else {
                work->scripts[0]=CreateChildScript(ScriptC,parent);
                work->scripts[1]=CreateChildScript(ScriptD,parent);
            }
            work->unpolled=CreateContinuation(FirstContinuation,1,4,0,parent);
            event->state++;
        }
        break;
    case 258:
        if((u8)PollScripts(work->scripts,2)!=0) {
            work->script=PollScript(work->script);
            if(work->script==0) {
                unsigned mask=LayerMask(3);
                DisplayShadow&=~mask;
                CpuSet(work->palette,(void *)PaletteHalfwordsView,16);
                SetActorFlag(work->actor,0);
                CancelActorTask(work->actor_task);
                work->actor_task=CreateActorContinuation(work->actor,1,&work->completion,SecondActorSequence,0,0,parent);
                event->state++;
            }
        }
        break;
    case 259:
        if(work->completion==0) break;
        work->unpolled=CreateContinuation(SecondContinuation,1,4,0,parent);
        work->target=ResolveRecord(SelectTarget(work->record,0),&work->x,&work->y,0);
        RequestCamera(work->target,work->camera);
        work->timer=30;
        event->state++;
    case 260:
        if(work->timer!=0) {
            work->timer--;
            if(work->timer!=0) break;
        }
        if((u8)CameraBusy()!=0) break;
        if((u8)ApplyEffectGate(work->record,0)==0) *work->result=2;
        else *work->result=1;
        event->state++;
        break;
    case 261:
        if((u8)ActorReady(work->actor)!=0) event->state=2;
        break;
    case 1:
    default:break;
    }
    return 0;
}
