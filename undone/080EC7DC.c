typedef unsigned char u8;
typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;
struct SceneBandEvent { u16 state; u8 unknown02[18]; u16 x,y; };
struct SceneBandCounter { int value; u8 unknown04[40]; };
struct SceneBandWork {
    u8 trigger,band,ordinal,layer_a,layer_b,unknown05;
    u16 cached_x;
    s16 band_y[11];
    s16 x,y,tile_x,tile_y,scroll_a,scroll_b;
    u16 unknown42;
    struct SceneBandCounter counter;
    u16 map_a[1024],map_b[1024];
    u8 tick,toggle,unknown4186[2];
    void *extra;
};
struct SceneBandDescription { u8 start,end,unknown02[2]; };
struct SceneBandTransition { u8 band,shift,duration,unknown03; };
struct SceneLayerControlTable { u16 values[4]; };
extern volatile u8 SceneDisplayShadow[];
extern const struct SceneBandDescription SceneBands[];
extern const struct SceneBandTransition SceneBandTransitions[];
extern const u8 SceneBandExtraFlags[],SceneBandExtraTemplate[];
extern const struct SceneLayerControlTable SceneBandLayerControls;
extern void *CopySceneBandTable(void *,const void *,u32);
extern void GetSceneBandLayers(u8 *,u8 *);
extern void GetSceneBandControlIndices(u8 *,u8 *);
extern u32 GetSceneLayerEnableMask(u32);
extern u32 GetSceneLayerWindowMask(u32);
extern void ConstructSceneBandMaps(int,int,u32,u16 *,u16 *);
extern void *GetSceneTransferQueue(void);
extern void QueueSceneBandTransfer(void *,u16 *,void *,u32);
extern void ConfigureSceneBandWindow(int,int,u32,u32);
extern u32 GetSceneTilemapControl(const void *);
extern u32 GetSceneTileBankControl(const void *);
extern void SetSceneBandLayerControl(u16,u32);
extern void SetSceneBandLayerHorizontal(int,u32);
extern void SetSceneBandLayerVertical(int,u32);
extern void InitSceneBandCounter(struct SceneBandCounter *,int,u32,int,u32);
extern void AdvanceSceneBandCounter(struct SceneBandCounter *);
extern u32 IsSceneBandCounterDone(struct SceneBandCounter *);
extern void *CreateSceneBandExtra(const void *,u32,u32,u32,void *);

int RemainingBand43_000EC7DC(void *parent,struct SceneBandEvent *event,
                           struct SceneBandWork *work)
{
    struct SceneLayerControlTable controls;
    u8 control_a,control_b;

    switch(event->state) {
    case 0: {
        u8 index=0;
        work->cached_x=event->x;
        do {
            work->band_y[index]=80;
            index=(u8)(index+1);
        } while(index<=10);
        work->x=event->x;
        work->y=event->y;
        work->tile_x=(s16)event->x>>3;
        work->tile_y=((s16)event->y>>3)-10;
        GetSceneBandLayers(&work->layer_a,&work->layer_b);
        work->tick=1;
        break;
    }
    case 1: {
        u32 mask=GetSceneLayerEnableMask(2);
        *(volatile u16 *)SceneDisplayShadow &=~mask;
        mask=GetSceneLayerEnableMask(3);
        *(volatile u16 *)SceneDisplayShadow &=~mask&0xdfff;
        break;
    }
    case 256:
        ConstructSceneBandMaps(work->tile_x,work->tile_y,0,work->map_a,0);
        QueueSceneBandTransfer(GetSceneTransferQueue(),work->map_a,
                               (void *)0x06005800,1024);
        ++event->state;
        break;
    case 257:
        ConstructSceneBandMaps(work->tile_x,work->tile_y,0,0,work->map_b);
        QueueSceneBandTransfer(GetSceneTransferQueue(),work->map_b,
                               (void *)0x06005000,1024);
        ++event->state;
        break;
    case 258: {
        u32 mask,control;
        CopySceneBandTable(&controls,&SceneBandLayerControls,8);
        ConfigureSceneBandWindow(work->x,work->y,136,80);
        mask=GetSceneLayerWindowMask(2);
        mask|=GetSceneLayerWindowMask(3);

        SceneDisplayShadow[66]=63&~mask;
        mask=GetSceneLayerWindowMask(work->layer_a);
        mask|=GetSceneLayerWindowMask(work->layer_b);

        SceneDisplayShadow[68]=63&~mask;

        SceneDisplayShadow[59]=0;

        SceneDisplayShadow[58]=0;

        SceneDisplayShadow[63]=0;

        SceneDisplayShadow[62]=255;
        *(volatile u16 *)SceneDisplayShadow |=0x2000;
        GetSceneBandControlIndices(&control_a,&control_b);
        control=GetSceneTilemapControl((void *)0x06005800);
        control|=GetSceneTileBankControl((void *)0x06000000);
        control|=controls.values[control_a];
        SetSceneBandLayerControl((u16)control,2);
        SetSceneBandLayerHorizontal(0,2);
        SetSceneBandLayerVertical(80,2);
        control=GetSceneTilemapControl((void *)0x06005000);
        control|=GetSceneTileBankControl((void *)0x06000000);
        control|=controls.values[control_b];
        SetSceneBandLayerControl((u16)control,3);
        SetSceneBandLayerHorizontal(0,3);
        SetSceneBandLayerVertical(80,3);
        mask=GetSceneLayerEnableMask(2);
        *(volatile u16 *)SceneDisplayShadow |=mask;
        mask=GetSceneLayerEnableMask(3);
        *(volatile u16 *)SceneDisplayShadow |=mask;
        work->scroll_a=80;
        work->scroll_b=80;
        ++event->state;
        break;
    }
    case 259:
        if(work->trigger) {
            const struct SceneBandTransition *transition;
            const struct SceneBandDescription *description;
            int start;
            work->trigger=0;
            transition=&SceneBandTransitions[work->ordinal];
            work->band=transition->band;
            description=&SceneBands[work->band];

            SceneDisplayShadow[59]=description->start;

            SceneDisplayShadow[58]=description->end;
            start=work->band_y[work->band];
            InitSceneBandCounter(&work->counter,start,0,
                                 start-transition->shift,transition->duration);
            work->scroll_b=work->band_y[work->band];
            if(SceneBandExtraFlags[work->ordinal])
                work->extra=CreateSceneBandExtra(SceneBandExtraTemplate,1,4,0,parent);
            ++event->state;
        }
        break;
    case 260:
        AdvanceSceneBandCounter(&work->counter);
        work->scroll_b=work->counter.value;
        if(IsSceneBandCounterDone(&work->counter)) {
            work->band_y[work->band]=work->counter.value;
            ++event->state;
        }
        break;
    case 261: {
        const struct SceneBandDescription *description=&SceneBands[work->band];
        u32 end=description->end>>3;
        u32 shift=SceneBandTransitions[work->ordinal].shift>>3;
        u32 column=description->start>>3;
        u16 *map=work->map_a;
        if(column<end) do {
            u8 row=31;
            if(row>=shift) {
                u32 column_bytes=column<<1;
                do {
                    *(u16 *)((u8 *)map+(column_bytes+((u32)row<<6)))=
                        *(u16 *)((u8 *)map+(column_bytes+(((u32)row-shift)<<6)));
                    row=(u8)(row-1);
                } while(row>=shift);
            }
            column=(u8)(column+1);
        } while(column<end);
        QueueSceneBandTransfer(GetSceneTransferQueue(),map,(void *)0x06005800,1024);
        ++event->state;
        break;
    }
    case 262: {
        const struct SceneBandDescription *description=&SceneBands[work->band];
        u32 end=description->end>>3;
        u32 shift=SceneBandTransitions[work->ordinal].shift>>3;
        u32 column=description->start>>3;
        if(column<end) do {
            u8 row=31;
            if(row>=shift) {
                u32 column_bytes=column<<1;
                u16 *map=work->map_b;
                do {
                    *(u16 *)((u8 *)map+(column_bytes+((u32)row<<6)))=
                        *(u16 *)((u8 *)map+(column_bytes+(((u32)row-shift)<<6)));
                    row=(u8)(row-1);
                } while(row>=shift);
            }
            column=(u8)(column+1);
        } while(column<end);
        QueueSceneBandTransfer(GetSceneTransferQueue(),work->map_b,
                               (void *)0x06005000,1024);

        SceneDisplayShadow[59]=0;

        SceneDisplayShadow[58]=0;
        event->state=259;
        break;
    }
    }
    if(event->state>258) {
        s16 delta=-3;
        work->tick=(u8)(work->tick-1);
        if(!work->tick) {
            work->tick=2;
            work->toggle=!work->toggle;
        }
        if(work->toggle) delta=3;
        SetSceneBandLayerVertical((s16)(delta+(u16)work->scroll_a),2);
        SetSceneBandLayerVertical((s16)(delta+(u16)work->scroll_a),3);
        SetSceneBandLayerVertical((s16)(delta+(u16)work->scroll_b),work->layer_a);
        SetSceneBandLayerVertical((s16)(delta+(u16)work->scroll_b),work->layer_b);
    }
    return 0;
}
