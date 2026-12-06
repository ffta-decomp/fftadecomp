// Target 0x080DF14C, 462 bytes:
// 0847 (literal pool: 08149B77 08149B7B 084FF654 08395624)
#include "abi/upstream/shubshub/headers-6765b013491ac075-raw/ffta.h" /* Source reuse: shubshub/fftadecomp f6df61ff17768901c47265fab4b261ca541e802c, Parked/080DF14C/080DF14C.c; original notices retained, no additional license grant. */

typedef struct {
    u16 phase;
    u16 unknown_02;
    void *object;
    u32 resource_height;
    u32 resource_mode;
    u8 unknown_10[4];
    u16 x;
    u16 y;
    u16 delay;
} Descriptor080DF14C;

typedef struct {
    u8 x;
    u8 y;
    s8 saved_direction;
    u8 record_signal;
    u8 resource_mode;
    u8 unknown_05;
    u16 resource_height;
    u16 timer;
    u16 delay;
    void *object;
    void *state;
    void *marker;
    void *child;
    void *effect;
} Payload080DF14C;

extern const s8 data_08149B77[];
extern const s8 data_08149B7B[];
extern const u8 data_084FF654[];
extern const u8 data_08395624[];

extern void *CopyBytesForward(void *destination, const void *source, u32 bytes) __asm__("func_081443FC");
extern void *ReadOptionalDefinitionObjectCell(void *) __asm__("func_080DD4C4");
extern void ReadDefinitionRecordTileCoordinates(void *, s16 *, s16 *, s16 *) __asm__("func_080DBD78");
extern void ProjectDefinitionRecordPosition(void *, u16 *, u16 *) __asm__("func_080DBDC8");
extern s8 ReadActorSignedDirection(void *) __asm__("func_080DBC88");
extern s32 ChooseBattleDisplacementDirection(s8 x, s8 y) __asm__("func_0809D6BC");
extern void ApplyDefinitionRecordSignedValue(void *, u16, s8) __asm__("func_080DE12C");
extern void SetPendingHandleFlag1000(void *, u8) __asm__("func_080DE464");
extern void *CreateDefinitionRecordTask(void *object, u8 *result, u8 mode, s8 event,
                           s8 repeat_count, u8 delay, u16 initial_delay, void *parent) __asm__("func_080DE4B0");
extern void *CreateDefinitionResourceObject(const void *, int, int, int, int, int, int, int) __asm__("func_080D5CC0");
extern void RequestRecordCoordinateCommand(void *, u8) __asm__("func_080DD2C8");
extern void *CreateDefinitionStageTask(const void *, u8, u16, u16, void *) __asm__("func_080DFD8C");
extern void *PollAndReleaseDefinitionObject(void *) __asm__("func_08011484");
extern void *ReleaseTaskIfStateTwo(void *) __asm__("func_080DBA5C");
extern void ApplyRecordActorActionOverride(void *, s8) __asm__("func_080DDDA0");

enum TemporaryFacingMarkerPhase {
    FACING_MARKER_INITIALIZE = 0,
    FACING_MARKER_IDLE = 1,
    FACING_MARKER_COMPLETE = 2,
    FACING_MARKER_WAIT_INITIAL_DELAY = 0x100,
    FACING_MARKER_WAIT_RECORD_SIGNAL = 0x101,
    FACING_MARKER_WAIT_OBJECTS = 0x102,
    FACING_MARKER_WAIT_RESTORE_DELAY = 0x103,
};

u32 StepTemporaryFacingMarkerEffect(void *task, Descriptor080DF14C *descriptor,
                                    Payload080DF14C *payload) __asm__("func_080DF14C");
u32 StepTemporaryFacingMarkerEffect(void *task, Descriptor080DF14C *descriptor, Payload080DF14C *payload)
{

    switch (descriptor->phase) {
    case FACING_MARKER_INITIALIZE: {
        void *object = descriptor->object;

        payload->object = object;
        payload->resource_height = descriptor->resource_height;
        payload->resource_mode = descriptor->resource_mode;
        payload->x = descriptor->x;
        payload->y = descriptor->y;
        payload->delay = descriptor->delay + 1;
        payload->state = ReadOptionalDefinitionObjectCell(object);
        break;
    }
    case FACING_MARKER_IDLE:
        break;
    case FACING_MARKER_WAIT_INITIAL_DELAY:
        {
            s16 tile_x, tile_y, tile_z;
            s32 direction;

            payload->delay--;
            if (payload->delay != 0)
                break;
            ReadDefinitionRecordTileCoordinates(payload->state, &tile_x, &tile_y, &tile_z);
            payload->saved_direction = ReadActorSignedDirection(payload->state);
            direction = ChooseBattleDisplacementDirection((s8)(payload->x - (u8)tile_x),
                                      (s8)(payload->y - (u8)tile_z));
            ApplyDefinitionRecordSignedValue(payload->state, 0x3c, direction);
            SetPendingHandleFlag1000(payload->state, 1);
            payload->child = CreateDefinitionRecordTask(payload->state, &payload->record_signal, 1, -1,
                                           0, 0x3c, 0, task);
            descriptor->phase++;
        }
        break;
    case FACING_MARKER_WAIT_RECORD_SIGNAL:
        {
            s8 dx[4];
            s8 dy[4];
            u16 sx, sy;
            s8 direction;

            CopyBytesForward(dx, data_08149B77, 4);
            CopyBytesForward(dy, data_08149B7B, 4);
            if (payload->record_signal == 0)
                break;
            ProjectDefinitionRecordPosition(payload->state, &sx, &sy);
            direction = ReadActorSignedDirection(payload->state);
            payload->marker = CreateDefinitionResourceObject(data_084FF654, 0,
                                            (s16)(dx[direction] + sx),
                                            (s16)(dy[direction] + sy),
                                            payload->resource_height, payload->resource_mode, 0, 1);
            RequestRecordCoordinateCommand(payload->state, 0x11);
            payload->effect = CreateDefinitionStageTask(data_08395624, 1, 4, 0, task);
            descriptor->phase++;
        }
        break;
    case FACING_MARKER_WAIT_OBJECTS:
        payload->marker = PollAndReleaseDefinitionObject(payload->marker);
        if (payload->marker != 0)
            break;
        payload->child = ReleaseTaskIfStateTwo(payload->child);
        if (payload->child != 0)
            break;
        ApplyRecordActorActionOverride(payload->object, payload->saved_direction);
        payload->timer = 10;
        descriptor->phase++;
        break;
    case FACING_MARKER_WAIT_RESTORE_DELAY:
        payload->timer--;
        if (payload->timer == 0)
            descriptor->phase = FACING_MARKER_COMPLETE;
        break;
    }
    return 0;
}
