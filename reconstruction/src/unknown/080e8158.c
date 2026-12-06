typedef unsigned char u8;
typedef unsigned short u16;
typedef signed short s16;
typedef struct Node Node;
typedef struct Event {u16 state,unknown2;void *record;unsigned unknown8[3];u16 selector,mode;} Event;
typedef struct Work {u8 selector,mode;s16 x,y;u16 unknown6;void *record,*actor;Node *graphic;unsigned parameters[3];Node *effect,*script,*delayed,*definition,*unpolled;} Work;
extern void *ResolveRecord(void *,s16 *,s16 *,s16 *);
extern unsigned ActorPredicate(void *);
extern void PositionGraphic(unsigned,unsigned,unsigned,int,int);
extern Node *CreateGraphic(unsigned,const void *,u16,unsigned);
extern unsigned LayerMask(u8);
extern u16 DisplayShadow;
extern Node *CreateEffect(int,int,unsigned,unsigned,unsigned,void *,const void *,void *);
extern Node *CreateScript(const void *,void *);
extern Node *CreateDelayedScript(const void *,void *,u16);
extern Node *CreateDefinition(void *,const void *,u8,u16,u16,void *,u16);
extern Node *CreateContinuation(const void *,unsigned,unsigned,unsigned,void *);
extern Node *PollGraphic(Node *,unsigned);
extern Node *PollEffect(Node *);
extern Node *PollScript(Node *);
extern Node *PollDelayedScript(Node *);
extern Node *PollDefinition(Node *);
extern const u16 GraphicYOffset[],GraphicTiles[];
extern const void *const GraphicAssets[];
extern const void *const EffectSequences[];
extern const void *const ScriptSequences[];
extern const void *const DelayedSequences[];
extern const void *const ContinuationSequences[];
extern const u8 EffectModes[],DelayedTimes[],DefinitionTimes[],DefinitionSequence[];
unsigned ProcessIndexedEffectSequence(void *parent,Event *event,Work *work)
{
    switch(event->state) {
    case 0:
        work->selector=event->selector;
        work->mode=event->mode;
        work->record=event->record;
        work->actor=ResolveRecord(work->record,&work->x,&work->y,0);
        if((u8)ActorPredicate(work->actor)!=0) work->y-=8;
        break;
    case 256:
        {
            unsigned mask,flags,channels;
            PositionGraphic(0,2,0,work->x,(s16)(work->y+GraphicYOffset[work->selector]));
            work->graphic=CreateGraphic(0,GraphicAssets[work->selector],GraphicTiles[work->selector],6);
            mask=LayerMask(2);
            {
                register unsigned shadow asm("r1")=DisplayShadow|mask;
                asm("" : "+r" (shadow));
                DisplayShadow=shadow;
            }
            work->effect=CreateEffect(work->x,work->y,0,1,EffectModes[work->selector],work->parameters,EffectSequences[work->selector],parent);
            work->script=CreateScript(ScriptSequences[work->selector],parent);
            work->delayed=CreateDelayedScript(DelayedSequences[work->selector],parent,DelayedTimes[work->selector]);
            flags=(work->mode&1)?4:2;
            work->definition=CreateDefinition(work->record,DefinitionSequence,12,DefinitionTimes[work->selector],flags,parent,DefinitionTimes[work->selector]);
            channels=(work->mode&1)?16:8;
            work->unpolled=CreateContinuation(ContinuationSequences[work->selector],1,channels|4,0,parent);
            event->state++;
        }
        break;
    case 257:
        {
            unsigned done=1;
            unsigned old_handle=(unsigned)work->graphic;
            unsigned was_nonnull=((0u-old_handle)|old_handle)>>31;
            work->graphic=PollGraphic((Node *)old_handle,0);
            if(work->graphic!=0) done=0;
            if(was_nonnull && work->graphic==0) {
                unsigned mask=LayerMask(2);
                DisplayShadow&=~mask;
            }
            work->effect=PollEffect(work->effect);
            if(work->effect!=0) done=0;
            work->script=PollScript(work->script);
            if(work->script!=0) done=0;
            work->delayed=PollDelayedScript(work->delayed);
            if(work->delayed!=0) done=0;
            if(done!=0) event->state++;
        }
        break;
    case 258:
        work->definition=PollDefinition(work->definition);
        if(work->definition==0) event->state=2;
        break;
    case 1:
    default:break;
    }
    return 0;
}
