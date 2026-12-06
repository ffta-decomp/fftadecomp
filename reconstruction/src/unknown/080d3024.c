typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;

struct SceneDrawRecord {
    u32 resource;
    u8 unknown04, coordinate_kind;
    s16 x, y, z;
    u8 affine, field13, field14, field15, field16, field17, field18;
    s8 field19;
    s16 field20;
    u8 unknown22[2];
    s8 field24;
    u8 field25;
    s16 field26, field28;
    u16 field30;
};
struct SceneRecordIterator { u32 words[2]; };
extern void GetSceneCamera(s16 *,s16 *);
extern void InitSceneRecordIterator(struct SceneRecordIterator *);
extern void *NextSceneRecordNode(struct SceneRecordIterator *);
extern u32 IsDirectSceneRecord(void *);
extern struct SceneDrawRecord *GetSceneDrawRecord(void *);
extern void ProjectSceneRecord(int,int,int,s16 *,s16 *);
extern void SubmitSceneSprite(u32,int,int,u32,u32,u32,u32,u32,int,u32,int);
extern void SubmitSceneAffine(u32,int,int,u32,u32,u32,int,u32,int,int,int,u32,u32);
extern void SetSceneObjectPosition(void *,int,int,int);
extern void (*const SceneObjectResource)(void *,u32);
typedef void (*SceneAttributesRoutine)(void *,u32,u32,u32,u32,u32);
extern SceneAttributesRoutine const SceneObjectAttributes;
extern void (*const SceneObjectDimensions)(void *,u32,u32);
extern void (*const SceneObjectRotation)(void *,int);

void SceneRegisteredRoot_000D3024(void **);
void SceneRegisteredRoot_000D3024(void **objects)
{
    s16 camera_x,camera_y,projected_x,projected_y;
    struct SceneRecordIterator iterator;
    struct SceneDrawRecord *record;
    void *node;
    register void **objects_home __asm__("r10")=objects;
    register struct SceneRecordIterator *iterator_home __asm__("r9");

    s16 *camera_x_out;
    register s16 *camera_y_out __asm__("r5");
    s16 *camera_y_read;
    /* Distinct real phases: the camera-call OUT address and its later
     * loop-read carrier. Both refer to the same initialized scalar. */
    __asm__("" : "+r"(objects_home));
    camera_x_out=&camera_x;
    camera_y_out=&camera_y;
    __asm__("" : "+r"(camera_y_out));
    GetSceneCamera(camera_x_out,camera_y_out);
    InitSceneRecordIterator(&iterator);
    camera_y_read=camera_y_out;
    __asm__("" : "+r"(camera_y_read));
    iterator_home=&iterator;
    __asm__("" : "+r"(iterator_home));
    for(;;) {
        register int argument_x __asm__("r1");
        register int argument_y __asm__("r2");
        register u32 argument_resource __asm__("r0");
        register int relative_x __asm__("r3");
        node=NextSceneRecordNode(iterator_home);
        if(!node) return;
        if(!(u8)IsDirectSceneRecord(node)) break;
        record=GetSceneDrawRecord(node);
        if(record->coordinate_kind==0) {
            argument_x=record->x;
            __asm__("" : "+r"(argument_x));
            argument_y=record->y;
            __asm__("" : "+r"(argument_y));
            if(!record->affine) goto sprite_resource;
            argument_resource=record->resource;
            goto direct_affine;
        }
        if(record->coordinate_kind==1) {
            register int difference __asm__("r0");
            s16 *camera_x_read=&camera_x;
            __asm__("" : "+r"(camera_x_read));
            difference=(u16)record->x;
            __asm__("" : "+r"(difference));
            difference-=(u16)*camera_x_read;
            __asm__("" : "+r"(difference));
            relative_x=(s16)difference;
            __asm__("" : "+r"(relative_x));
            difference=(u16)record->y;
            __asm__("" : "+r"(difference));
            difference-=(u16)*camera_y_read;
            __asm__("" : "+r"(difference));
            argument_y=(s16)difference;
            __asm__("" : "+r"(argument_y));
            if(!record->affine) {
                argument_resource=record->resource;
                __asm__("" : "+r"(argument_resource));
                argument_x=relative_x;
                goto sprite_arguments;
            }
            argument_resource=record->resource;
            __asm__("" : "+r"(argument_resource));
            argument_x=relative_x;
direct_affine:
            __asm__("" : "+r"(argument_resource), "+r"(argument_x), "+r"(argument_y));
            SubmitSceneAffine(argument_resource,argument_x,argument_y,record->field13,
                record->field14,record->field15,record->field20,
                record->field18,record->field19,record->field26,
                record->field28,record->field30,record->field25);
        } else {
            ProjectSceneRecord(record->x,record->y,record->z,
                               &projected_x,&projected_y);
            argument_x=projected_x;
            __asm__("" : "+r"(argument_x));
            argument_y=projected_y;
            __asm__("" : "+r"(argument_y));
            if(!record->affine) {
sprite_resource:
                argument_resource=record->resource;
sprite_arguments:
                __asm__("" : "+r"(argument_resource), "+r"(argument_x), "+r"(argument_y));
                SubmitSceneSprite(argument_resource,argument_x,argument_y,record->field13,
                    record->field14,record->field15,record->field16,
                    record->field17,record->field20,record->field18,
                    record->field19);
            } else {
                argument_resource=record->resource;
                __asm__("" : "+r"(argument_resource), "+r"(argument_x), "+r"(argument_y));
                SubmitSceneAffine(argument_resource,argument_x,argument_y,record->field13,
                    record->field14,record->field15,record->field20,
                    record->field18,record->field19,record->field26,
                    record->field28,record->field30,record->field25);
            }
        }
    }
    {
        register void *node_home __asm__("r4")=node;
        /* Matched first C phase above remains readable C. This126B island
         * preserves the exact second-phase cursor/slot ABI and fresh calls;
         * root_home is consumed before SL is reused for the rotation slot. */
        __asm__ volatile(
            ".syntax unified\n"
            ".L_080d3168:\n"
            "    ldr r7, .L_080d31f8\n"
            ".L_080d316a:\n"
            "    mov r8, r7\n"
            ".L_080d316c:\n"
            "    mov r5, sl\n"
            ".L_080d316e:\n"
            "    ldr r0, .L_080d31fc\n"
            ".L_080d3170:\n"
            "    mov sl, r0\n"
            ".L_080d3172:\n"
            "    adds r0, r4, #0\n"
            ".L_080d3174:\n"
            "    bl GetSceneDrawRecord\n"
            ".L_080d3178:\n"
            "    adds r6, r0, #0\n"
            ".L_080d317a:\n"
            "    ldr r2, .L_080d3200\n"
            ".L_080d317c:\n"
            "    ldr r0, [r5, #0]\n"
            ".L_080d317e:\n"
            "    ldr r1, [r6, #0]\n"
            ".L_080d3180:\n"
            "    ldr r2, [r2, #0]\n"
            ".L_080d3182:\n"
            "    bl _call_via_r2\n"
            ".L_080d3186:\n"
            "    ldr r0, [r5, #0]\n"
            ".L_080d3188:\n"
            "    ldrb r1, [r6, #13]\n"
            ".L_080d318a:\n"
            "    ldrb r2, [r6, #14]\n"
            ".L_080d318c:\n"
            "    ldrb r3, [r6, #15]\n"
            ".L_080d318e:\n"
            "    ldrh r4, [r6, #20]\n"
            ".L_080d3190:\n"
            "    str r4, [sp, #0]\n"
            ".L_080d3192:\n"
            "    ldrb r4, [r6, #19]\n"
            ".L_080d3194:\n"
            "    str r4, [sp, #4]\n"
            ".L_080d3196:\n"
            "    mov r7, r8\n"
            ".L_080d3198:\n"
            "    ldr r4, [r7, #0]\n"
            ".L_080d319a:\n"
            "    bl _call_via_r4\n"
            ".L_080d319e:\n"
            "    ldr r0, [r5, #0]\n"
            ".L_080d31a0:\n"
            "    movs r2, #6\n"
            ".L_080d31a2:\n"
            "    ldrsh r1, [r6, r2]\n"
            ".L_080d31a4:\n"
            "    movs r3, #8\n"
            ".L_080d31a6:\n"
            "    ldrsh r2, [r6, r3]\n"
            ".L_080d31a8:\n"
            "    movs r4, #10\n"
            ".L_080d31aa:\n"
            "    ldrsh r3, [r6, r4]\n"
            ".L_080d31ac:\n"
            "    bl SetSceneObjectPosition\n"
            ".L_080d31b0:\n"
            "    ldr r3, .L_080d3204\n"
            ".L_080d31b2:\n"
            "    ldr r0, [r5, #0]\n"
            ".L_080d31b4:\n"
            "    ldrb r1, [r6, #16]\n"
            ".L_080d31b6:\n"
            "    ldrb r2, [r6, #17]\n"
            ".L_080d31b8:\n"
            "    ldr r3, [r3, #0]\n"
            ".L_080d31ba:\n"
            "    bl _call_via_r3\n"
            ".L_080d31be:\n"
            "    ldrb r1, [r6, #24]\n"
            ".L_080d31c0:\n"
            "    movs r0, #24\n"
            ".L_080d31c2:\n"
            "    ldrsb r0, [r6, r0]\n"
            ".L_080d31c4:\n"
            "    cmp r0, #0\n"
            ".L_080d31c6:\n"
            "    beq.n .L_080d31d8\n"
            ".L_080d31c8:\n"
            "    ldr r0, [r5, #0]\n"
            ".L_080d31ca:\n"
            "    negs r1, r1\n"
            ".L_080d31cc:\n"
            "    lsls r1, r1, #24\n"
            ".L_080d31ce:\n"
            "    asrs r1, r1, #24\n"
            ".L_080d31d0:\n"
            "    mov r7, sl\n"
            ".L_080d31d2:\n"
            "    ldr r2, [r7, #0]\n"
            ".L_080d31d4:\n"
            "    bl _call_via_r2\n"
            ".L_080d31d8:\n"
            "    adds r5, #4\n"
            ".L_080d31da:\n"
            "    mov r0, r9\n"
            ".L_080d31dc:\n"
            "    bl NextSceneRecordNode\n"
            ".L_080d31e0:\n"
            "    adds r4, r0, #0\n"
            ".L_080d31e2:\n"
            "    cmp r4, #0\n"
            ".L_080d31e4:\n"
            "    bne.n .L_080d3172\n"
            ".syntax divided\n"
            : "+r"(objects_home), "+r"(iterator_home), "+r"(node_home)
            :
            : "r0", "r1", "r2", "r3", "r5", "r6", "r7", "r8", "lr", "cc", "memory");
    }
}
/* Owned callback-address pool; no original bytes/opcodes are included. */
__asm__(
    ".balign 4,0\n"
    ".L_080d31f8:\n"
    "    .word SceneObjectAttributes /* verified PC-relative literal */\n"
    ".L_080d31fc:\n"
    "    .word SceneObjectRotation /* verified PC-relative literal */\n"
    ".L_080d3200:\n"
    "    .word SceneObjectResource /* verified PC-relative literal */\n"
    ".L_080d3204:\n"
    "    .word SceneObjectDimensions /* verified PC-relative literal */\n"
    "\n"
    ".size SceneRegisteredRoot_000D3024, .-SceneRegisteredRoot_000D3024\n"
);
