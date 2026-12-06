typedef unsigned char u8;
typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;
struct VisualTrajectoryRecord {
    int x,y,start_x,start_y,timer,limit,duration;
    const void *descriptor;
    u16 field32,field34;
    u8 unknown36[3],active;
};
extern void ProjectVisualTrajectory(int,int,int,s16 *,s16 *);
extern u32 NextVisualTrajectoryRandom(void);
extern int VisualTrajectoryRemainder(int,int);
extern const u8 VisualTrajectoryDescriptor[];

struct VisualTrajectoryRecord *InitializeVisualTrajectoryRecord(
    struct VisualTrajectoryRecord *,int,s16,s16,s16,u8)
    __asm__("CoreDependency29_000A97EC");
struct VisualTrajectoryRecord *InitializeVisualTrajectoryRecord(
    struct VisualTrajectoryRecord *records,int count,s16 x,s16 y,s16 z,u8 mode)
{
    s16 projected_x,projected_y;
    struct VisualTrajectoryRecord *cursor,*record;
    int index;

    ProjectVisualTrajectory(x,y,z,&projected_x,&projected_y);
    cursor=records;
    index=0;
    while(index<count) {
        if(!cursor->descriptor) {
            record=cursor;
            goto initialize;
        }
        ++index;
        ++cursor;
    }
    record=0;
initialize:
    record->x=(int)((u32)(int)projected_x<<8);
    record->y=(int)((u32)(int)projected_y<<8);
    record->timer=0;
    record->limit=100;
    if(mode) record->duration=2048;
    else record->duration=(int)(((u32)(int)(s16)VisualTrajectoryRemainder(
                                 (s16)NextVisualTrajectoryRandom(),3)<<8)+1280);
    record->descriptor=VisualTrajectoryDescriptor;
    record->field32=128;
    record->field34=256;
    records->active=1;
    if(mode) {
        record->start_x=record->x;
        record->start_y=0;
    } else {
        s16 edge=(s16)((s16)NextVisualTrajectoryRandom()%4);
        switch(edge) {
        case 0:
            record->start_x=65536;
            record->start_y=(int)((u32)(int)(s16)VisualTrajectoryRemainder(
                                    (s16)NextVisualTrajectoryRandom(),161)<<8);
            break;
        case 1:
            record->start_x=-4096;
            record->start_y=(int)((u32)(int)(s16)VisualTrajectoryRemainder(
                                    (s16)NextVisualTrajectoryRandom(),161)<<8);
            break;
        case 2:
            record->start_x=(int)((u32)(int)(s16)VisualTrajectoryRemainder(
                                    (s16)NextVisualTrajectoryRandom(),241)<<8);
            record->start_y=45056;
            break;
        case 3:
            record->start_x=(int)((u32)(int)(s16)VisualTrajectoryRemainder(
                                    (s16)NextVisualTrajectoryRandom(),241)<<8);
            record->start_y=-4096;
            break;
        }
    }
    return record;
}
