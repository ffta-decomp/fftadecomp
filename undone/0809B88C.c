#include "abi/interfaces/0809b88c_bindings.h"

enum RecordOffsets {
    RecordSpeed = 28,
    RecordDirection = 39,
    RecordAnimation = 40,
    RecordFlags = 41,
    RecordState = 220,
    RecordDepth = 222,
    RecordContinuations = 224
};

static void PushRecordState(void *record, record_u16 next);
static void PopRecordState(void *record);
static void SynchronizeRecordNode(void *record);
static void NormalizeRecordAnimation(void *record);
static record_u32 FinishRecordNode(void *record);
static void SelectRecordSpeed(void *record, void *workspace);
static record_u32 DirectionForDelta(record_s32 x, record_s32 y);

record_u32 AdvanceBattleSceneRecordProgression(void *record)
{
    record_u32 command, value, index;
    record_s32 step, accumulated, decoded_x, decoded_y;
    record_s32 saved_position, saved_height, start_position, start_height;
    record_s32 route_index, remainder, x, y, dx, dy, old_limit, result;
    void *node, *workspace, *interpolation, *pair_base;
    record_u8 *route;

    if (RecordHalf(record, RecordState) == 28)
        return 0;
    for (;;) {
        switch (RecordHalf(record, RecordState)) {
        case 0:
            command = RetailCall_0809b470(record);
            if (command == 1) {
                RetailCall_0809a570(RecordNode(record), 0, 256);
                value = RetailCall_0809a53c(RecordNode(record));
                RecordByte(record, RecordAnimation) = value;
                if ((record_u8)value != 0)
                    RecordByte(record, RecordAnimation) = value - 1;
                SynchronizeRecordNode(record);
                PushRecordState(record, 5);
                continue;
            }
            if (command == 2 || command == 3) {
                RecordHalf(record, RecordSpeed) = RecordHalf(record, 36);
                RetailCall_0809b218(record);
                PushRecordState(record, command == 2 ? 6 : 7);
                PushRecordState(record, 23);
                if (command == 3)
                    return 1;
                continue;
            }
            if (command >= 4 && command <= 7) {
                RecordHalf(record, RecordSpeed) = RecordHalf(record,
                    command == 4 || command == 5 ? 34 : 36);
                RetailCall_0809b218(record);
                if (command != 7 && RecordByte(record, 38) != 3) {
                    PushRecordState(record, 8);
                    if (command == 5) {
                        PushRecordState(record, 26);
                        PushRecordState(record, 8);
                    }
                    PushRecordState(record, 24);
                }
                PushRecordState(record, 6);
                if (RecordByte(record, 38) == 3) {
                    RetailCall_0809836c(RecordNode(record), 1,
                        (record_s8)RecordByte(record, RecordDirection), 0);
                } else {
                    PushRecordState(record, 27);
                    PushRecordState(record, 8);
                    PushRecordState(record, 24);
                }
                continue;
            }
            if (RecordByte(record, RecordFlags) & 1)
                return FinishRecordNode(record);
            node = RecordNode(record);
            RetailCall_0809836c(node, 0, (record_s8)RecordByte(node, 31), 0);
            NormalizeRecordAnimation(record);
            RetailCall_0809a570(RecordNode(record), 256, 2);
            FinishRecordNode(record);
            RecordHalf(record, RecordState) = 28;
            return 0;
        case 1:
            RecordHalf(record, RecordSpeed) = RecordHalf(record, 32);
            RecordWorkspace = RetailCall_08022840(0x1494);
            workspace = RecordWorkspace;
            ((RecordClearFunction)*(volatile record_u32 *)0x0836d4b8)(workspace, 0x1494);
            RetailCall_0809aef8(RecordWorkspace, RecordRoute(record),
                RecordSignedHalf(record, 24), RecordSignedHalf(record, RecordSpeed));
            RecordHalf(record, RecordState) = 2;
            return 1;
        case 2:
            workspace = RecordWorkspace;
            if (RetailCall_08007c84((record_u8 *)workspace + 328,
                    (record_u8 *)workspace + 0x464,
                    (record_u8 *)workspace + 0xc64) != 0)
                return 1;
            workspace = RecordWorkspace;
            interpolation = (record_u8 *)workspace + 0x1464;
            pair_base = (record_u8 *)workspace + RecordWord(workspace, 0x1484) * 8;
            decoded_x = (record_s16)RetailCall_081438bc(
                RecordWord(pair_base, 0x464), RecordWord(pair_base, 0x468));
            decoded_y = (record_s16)RetailCall_081438bc(
                RecordWord(pair_base, 0xc64), RecordWord(pair_base, 0xc68));
            RetailCall_0809adec(interpolation, 0, 0, decoded_x, decoded_y,
                RecordSignedHalf(record, 30));
            workspace = RecordWorkspace;
            RecordWord(workspace, 0x1490) = 8;
            SelectRecordSpeed(record, workspace);
            route = RecordRoute(record);
            dx = route[4] - route[0];
            dy = route[5] - route[1];
            RecordByte(record, RecordDirection) = DirectionForDelta(dx, dy);
            PushRecordState(record, 3);
            PushRecordState(record, 8);
            PushRecordState(record, 27);
            PushRecordState(record, 8);
            PushRecordState(record, 24);
            return 1;
        case 3:
            workspace = RecordWorkspace;
            value = RecordWord(workspace, 0x1490);
            if (value != 0) {
                value -= 1;
                RecordWord(workspace, 0x1490) = value;
                if (value == 0) {
                    node = RecordNode(record);
                    if (RecordHalf(node, 54) != 64)
                        RetailCall_0809836c(node, 2,
                            (record_s8)RecordByte(record, RecordDirection), 0);
                    return 1;
                }
            }
            saved_position = RecordSignedHalf(RecordWorkspace, 0x1464);
            saved_height = RecordSignedHalf(RecordWorkspace, 0x1466);
            accumulated = 0;
            while (accumulated < RecordSignedHalf(record, RecordSpeed)) {
                step = RetailCall_0809ae84((record_u8 *)RecordWorkspace + 0x1464);
                workspace = RecordWorkspace;
                if (step >= RecordSignedHalf(workspace, 0x1478))
                    break;
                RecordWord(workspace, 0x1484) += 1;
                if (step == 0) {
                    RecordHalf(workspace, 0x1464) = saved_position;
                    RecordHalf(workspace, 0x1466) = saved_height;
                }
                workspace = RecordWorkspace;
                value = RecordWord(workspace, 0x1484);
                if (RecordSignedHalf(workspace, 324) < (record_s32)value)
                    break;
                interpolation = (record_u8 *)workspace + 0x1464;
                start_position = RecordSignedHalf(workspace, 0x1464);
                start_height = RecordSignedHalf(workspace, 0x1466);
                pair_base = (record_u8 *)workspace + value * 8;
                decoded_x = (record_s16)RetailCall_081438bc(
                    RecordWord(pair_base, 0x464), RecordWord(pair_base, 0x468));
                decoded_y = (record_s16)RetailCall_081438bc(
                    RecordWord(pair_base, 0xc64), RecordWord(pair_base, 0xc68));
                RetailCall_0809adec(interpolation, start_position, start_height,
                    decoded_x, decoded_y, RecordSignedHalf(record, RecordSpeed));
                SelectRecordSpeed(record, RecordWorkspace);
                if (step == 0)
                    break;
                workspace = RecordWorkspace;
                old_limit = RecordSignedHalf(workspace, 0x1478);
                RecordHalf(workspace, 0x1478) = step;
                result = RetailCall_0809ae84((record_u8 *)workspace + 0x1464);
                RecordHalf(RecordWorkspace, 0x1478) = old_limit;
                /* GBA word additions wrap before the signed comparisons. */
                accumulated = (record_s32)((record_u32)accumulated + (record_u32)result);
                if (result >= step)
                    break;
                accumulated = (record_s32)((record_u32)accumulated + (record_u32)step);
            }
            route = RecordRoute(record);
            result = RecordSignedHalf(record, 24);
            value = (record_u32)RecordSignedHalf(RecordWorkspace, 0x1464);
            route_index = (record_s32)value >> 5;
            remainder = (record_s32)((value - (record_u32)(((record_s32)value / 32) * 32)) & ~1u);
            route = (record_u8 *)((record_u32)route + (record_u32)route_index * 4);
            x = route[0] * 32 + 16;
            y = route[1] * 32 + 16;
            if (route_index < result) {
                dx = route[4] - route[0];
                dy = route[5] - route[1];
                if (dx != 0)
                    dx = RetailCall_081426b8(dx, dx >= 0 ? dx : -dx);
                if (dy != 0)
                    dy = RetailCall_081426b8(dy, dy >= 0 ? dy : -dy);
                x = (record_s32)((record_u32)x + (record_u32)remainder * (record_u32)dx);
                y = (record_s32)((record_u32)y + (record_u32)remainder * (record_u32)dy);
            }
            node = RecordNode(record);
            workspace = RecordWorkspace;
            RecordHalf(node, 10) = RecordWord(workspace, 0x1480) + RecordHalf(workspace, 0x1466);
            RecordHalf(record, 26) = RecordSignedHalf(workspace, 0x1464) >> 5;
            route_index = RecordSignedHalf(record, 26);
            if (route_index < RecordSignedHalf(record, 24) - 1) {
                route = (record_u8 *)((record_u32)RecordRoute(record) + (record_u32)route_index * 4);
                dx = route[4] - route[0];
                dy = route[5] - route[1];
                value = DirectionForDelta(dx, dy);
                RecordByte(record, RecordDirection) = value;
                node = RecordNode(record);
                if ((record_s32)value != (record_s8)RecordByte(node, 31)) {
                    RetailCall_0809836c(node, 2, value, 0);
                    RetailCall_0809a530(RecordNode(record), RecordByte(record, RecordAnimation));
                    RetailCall_0809a570(RecordNode(record), 2, 256);
                }
            }
            RecordHalf(RecordNode(record), 8) = x;
            RecordHalf(RecordNode(record), 12) = y;
            if (RecordWord(RecordWorkspace, 0x1490) == 0 && RetailCall_0809b120(record) != 0) {
                RetailCall_0809a530(RecordNode(record), RecordByte(record, RecordAnimation));
                RetailCall_0809a570(RecordNode(record), 2, 256);
            }
            workspace = RecordWorkspace;
            if (RecordSignedHalf(workspace, 324) >= RecordSignedWord(workspace, 0x1484))
                return 1;
            PushRecordState(record, 4);
            PushRecordState(record, 8);
            PushRecordState(record, 24);
            PushRecordState(record, 8);
            PushRecordState(record, 27);
            return 1;
        case 4:
            RetailCall_08022854(RecordWorkspace);
            RecordWorkspace = 0;
            if (RecordByte(record, RecordFlags) & 1)
                return FinishRecordNode(record);
            RetailCall_0809836c(RecordNode(record), 0,
                (record_s8)RecordByte(record, RecordDirection), 0);
            NormalizeRecordAnimation(record);
            RetailCall_0809a570(RecordNode(record), 256, 2);
            FinishRecordNode(record);
            RecordHalf(record, RecordState) = 28;
            return 0;
        case 5:
            SynchronizeRecordNode(record);
            if (RetailCall_0809b6d0(record) != 0)
                return 1;
            PopRecordState(record);
            continue;
        case 6:
        case 7:
            value = RecordWord(record, 208) + (record_u32)RecordSignedHalf(record, RecordSpeed);
            RecordWord(record, 208) = value;
            if ((record_s32)value > RecordSignedWord(record, 212))
                RecordWord(record, 208) = RecordWord(record, 212);
            node = RecordNode(record);
            result = RetailCall_081426b8(RecordSignedWord(record, 208),
                RecordSignedHalf(record, RecordSpeed));
            RecordHalf(node, 10) = RecordHalf((void *)((record_u32)record + (record_u32)result * 2), 144);
            if (RetailCall_0809b6d0(record) != 0)
                return 1;
            RecordHalf(RecordNode(record), 10) = RecordHalf(record, 18);
            RecordHalf(record, RecordSpeed) = RecordHalf(record, 30);
            PopRecordState(record);
            continue;
        case 8:
            RecordWord(record, 216) = 8;
            RecordHalf(record, RecordState) = 9;
            /* The first countdown decrement occurs in this same invocation. */
        case 9:
            value = RecordWord(record, 216);
            if ((record_s32)value > 0)
                RecordWord(record, 216) = value - 1;
            if (RecordWord(record, 216) == 0)
                PopRecordState(record);
            return 1;
        case 10:
            RetailCall_080d376c();
            RecordHalf(record, RecordState) = 11;
            return 1;
        case 11:
            if ((record_u8)RetailCall_080d37f8() == 0)
                return 1;
            if ((record_u8)RetailCall_080d39b0() == 0)
                return 1;
            RecordHalf(record, RecordState) = 12;
            return 1;
        case 12:
            node = RecordNode(record);
            RecordWord(node, 48) &= ~8u;
            RecordWord(record, 44) = (record_u32)RetailCall_080d3508(356, 0, node);
            RecordHalf(record, RecordState) = 13;
            PushRecordState(record, 19);
            return 1;
        case 13:
            RecordWord(record, 44) = 0;
            RecordHalf(RecordNode(record), 8) = RecordHalf(record, 16);
            RecordHalf(RecordNode(record), 10) = RecordHalf(record, 18);
            RecordHalf(RecordNode(record), 12) = RecordHalf(record, 20);
            RecordHalf(record, RecordState) = 21;
            node = RecordNode(record);
            RetailCall_08096f3c(RecordSignedHalf(node, 8),
                RecordSignedHalf(node, 10), RecordSignedHalf(node, 12));
            PushRecordState(record, 8);
            PushRecordState(record, 8);
            PushRecordState(record, 22);
            return 1;
        case 14:
        case 15:
            return 1;
        case 16:
            if ((record_u8)RetailCall_080d3878((void *)RecordWord(record, 44)) == 0)
                return 1;
            RetailCall_080d3864((void *)RecordWord(record, 44));
            RecordHalf(record, RecordState) = 17;
            return 1;
        case 17:
            RetailCall_080d37ac();
            RecordHalf(record, RecordState) = 18;
            return 1;
        case 18:
            if ((record_u8)RetailCall_080d37c4() == 0)
                return 1;
            node = RecordNode(record);
            RetailCall_0809836c(node, 10, (record_s8)RecordByte(node, 31), 0);
            RecordHalf(record, RecordState) = 28;
            return 0;
        case 19:
            if ((record_u8)RetailCall_080d3878((void *)RecordWord(record, 44)) == 0)
                return 1;
            RetailCall_080d3864((void *)RecordWord(record, 44));
            RecordWord(record, 44) = 0;
            PopRecordState(record);
            return 1;
        case 20:
            if (*(volatile record_u8 *)0x0300098c <= 15) {
                if (*(volatile record_u8 *)0x0300098c == 0)
                    RetailCall_08141520(144);
                value = *(volatile record_u8 *)0x0300098c;
                RecordByte((void *)0x0300098c, 0) = value + 1;
            } else {
                RecordHalf(record, RecordState) = 21;
            }
            return 1;
        case 21:
            RecordWord(record, 44) = (record_u32)RetailCall_080d3508(357, 0, RecordNode(record));
            RecordHalf(record, RecordState) = 16;
            return 1;
        case 22:
            if (RetailCall_08096f7c() != 0)
                return 1;
            PopRecordState(record);
            return 1;
        case 23:
            node = RecordNode(record);
            if (RecordHalf(node, 54) != 4 ||
                (record_s8)RecordByte(node, 31) != (record_s8)RecordByte(record, RecordDirection))
                RetailCall_0809836c(node, 1, (record_s8)RecordByte(record, RecordDirection), 0);
            RetailCall_0809a570(RecordNode(record), 0, 256);
            RetailCall_0809b7c0(record);
            PopRecordState(record);
            continue;
        case 24:
            RetailCall_0809836c(RecordNode(record), 4,
                (record_s8)RecordByte(record, RecordDirection), 0);
            RetailCall_0809a570(RecordNode(record), 258, 0);
            PopRecordState(record);
            continue;
        case 25:
            node = RecordNode(record);
            if (RecordHalf(node, 54) != 4)
                RetailCall_0809836c(node, 11, (record_s8)RecordByte(record, RecordDirection), 0);
            RetailCall_0809a570(RecordNode(record), 0, 256);
            PopRecordState(record);
            return 1;
        case 26:
            node = RecordNode(record);
            if (RecordHalf(node, 54) != 4)
                RetailCall_0809836c(node, 1, (record_s8)RecordByte(record, RecordDirection), 0);
            NormalizeRecordAnimation(record);
            RetailCall_0809a570(RecordNode(record), 0, 256);
            PopRecordState(record);
            continue;
        case 27:
            RetailCall_0809836c(RecordNode(record), 3,
                (record_s8)RecordByte(record, RecordDirection), 0);
            PopRecordState(record);
            return 1;
        default:
            return 0;
        }
    }
}

static void PushRecordState(void *record, record_u16 next)
{
    record_u16 depth = RecordHalf(record, RecordDepth);
    RecordHalf(record, RecordDepth) = depth + 1;
    RecordHalf(record, RecordContinuations + (record_u32)depth * 2) =
        RecordHalf(record, RecordState);
    RecordHalf(record, RecordState) = next;
}

static void PopRecordState(void *record)
{
    record_u16 depth = (record_u16)(RecordHalf(record, RecordDepth) - 1);
    RecordHalf(record, RecordDepth) = depth;
    RecordHalf(record, RecordState) =
        RecordHalf(record, RecordContinuations + (record_u32)depth * 2);
}

static void SynchronizeRecordNode(void *record)
{
    void *node = RecordNode(record);
    record_u32 kind;
    if ((record_s8)RecordByte(node, 31) == (record_s8)RecordByte(record, RecordDirection)) {
        kind = RetailCall_0809a398(RecordNode(node));
        if (RecordHalf(node, 54) == (record_u16)kind)
            goto synchronized;
    }
    RetailCall_0809836c(RecordNode(record), 11,
        (record_s8)RecordByte(record, RecordDirection), 0);
    RetailCall_0809a570(RecordNode(record), 0, 256);
synchronized:
    if (RetailCall_0809b120(record) != 0)
        RetailCall_0809a530(RecordNode(record), RecordByte(record, RecordAnimation));
}

static void NormalizeRecordAnimation(void *record)
{
    record_u8 value = RecordByte(record, RecordAnimation);
    if (value <= 1)
        RecordByte(record, RecordAnimation) = 1;
    else if (value <= 3)
        RecordByte(record, RecordAnimation) = 3;
    RetailCall_0809a530(RecordNode(record), RecordByte(record, RecordAnimation));
}

static record_u32 FinishRecordNode(void *record)
{
    void *node = RecordNode(record);
    RecordByte(node, 28) &= 251;
    RetailCall_0809a570(RecordNode(record), 0, 2);
    return 0;
}

static void SelectRecordSpeed(void *record, void *workspace)
{
    RecordHalf(record, RecordSpeed) = RecordHalf(record,
        RecordSignedHalf(workspace, 0x1472) > RecordSignedHalf(workspace, 0x1470) ? 34 : 32);
}

static record_u32 DirectionForDelta(record_s32 x, record_s32 y)
{
    if (x > 0) return 3;
    if (x < 0) return 1;
    if (y > 0) return 0;
    return y < 0 ? 2 : 0;
}
