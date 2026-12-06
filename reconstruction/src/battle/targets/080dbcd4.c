typedef unsigned char u8;
typedef signed char s8;
typedef signed short s16;
typedef unsigned int u32;
extern void ProjectDirectionRecord(const void *, s16 *, s16 *, s16 *);
/* The caller passes SIGN8 full registers; the verified callee consumes LOW8. */
extern int DirectionFromWrappedDelta(int, int);
u32 ChooseProjectedObjectDirection(const void *first, const void *second)
    __asm__("RemainingBand43_000DBCD4");
u32 ChooseProjectedObjectDirection(const void *first, const void *second)
{
    s16 first_x, first_y, first_z;
    s16 second_x, second_y, second_z;
    int dx, dz;
    ProjectDirectionRecord(first, &first_x, &first_y, &first_z);
    ProjectDirectionRecord(second, &second_x, &second_y, &second_z);
    dx = (s8)(*(u8 *)&first_x - *(u8 *)&second_x);
    dz = (s8)(*(u8 *)&first_z - *(u8 *)&second_z);
    return (u8)DirectionFromWrappedDelta(dx, dz);
}
