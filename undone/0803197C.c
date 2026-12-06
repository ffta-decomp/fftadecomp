#include "abi/interfaces/0803197c_bindings.h"

/* Shared-frame transfers in retail are joins, never extra function calls.
 * The public r0 input is unused. Retail returns via POP r0/BX r0, so its
 * incidental saved-LR value is not a business result. */
void AdvanceMissionEventController(u32 unused, u8 *state)
{
    u32 context, node, value, counter, selected, record, index, prior, selector;
    u32 mode, row, packed, source_record, derived_selection, menu_active, pending_kind;
    u8 motion_offsets[10];
    volatile u8 lookup_kind;
    u16 fill;
    (void)unused;

    selector = *state;
    switch (selector) {
    case 0: goto state_0;
    case 1: goto state_1;
    case 2: goto state_2;
    case 3: goto state_3;
    case 5: goto state_5;
    case 7: goto state_7;
    case 8: goto state_8;
    case 9: goto state_9;
    case 10: goto state_10;
    case 11: goto state_11;
    case 12: goto state_12;
    case 13: goto state_13;
    case 14: goto state_14;
    case 15: goto state_15;
    case 16: goto state_16;
    case 18: goto state_18;
    case 19: goto state_19;
    case 20: goto state_20;
    case 21: goto state_21;
    case 22: goto state_22;
    case 23: goto state_23;
    case 24: goto state_24;
    case 27: goto state_27;
    case 30: goto state_30;
    case 31: goto state_31;
    case 32: goto state_32;
    case 33: goto state_33;
    case 34: goto state_34;
    case 35: goto state_35;
    case 36: goto state_36;
    case 37: goto state_37;
    case 38: goto state_38;
    case 40: goto state_40;
    case 41: goto state_41;
    case 43: goto state_43;
    case 44: goto state_44;
    case 45: goto state_45;
    case 46: goto state_46;
    case 47: goto state_47;
    case 48: goto state_48;
    case 49: goto state_49;
    case 50: goto state_50;
    case 51: goto state_51;
    case 52: goto state_52;
    case 53: goto state_53;
    case 54: goto state_54;
    case 55: goto state_55;
    case 56: goto state_56;
    case 57: goto state_57;
    case 62: goto state_62;
    case 63: goto state_63;
    case 65: goto state_65;
    case 66: goto state_66;
    case 67: goto state_67;
    case 68: goto state_68;
    case 69: goto state_69;
    case 70: goto state_70;
    case 252: goto state_252;
    case 254: goto state_254;
    case 255: goto state_255;
    default: goto common_tail;
    }

state_0:
        EventHalf(0x03000e30, 0) = 64;
        EventByte(EventContext(), 0x674) = 0;
        EventByte(EventContext(), 0xf3d) = 0;
        EventByte(EventNode(), 142) &= ~64;
        EventByte(EventContext(), 0xf3f) = 0;
        EventByte(EventNode(), 142) &= ~16;
        EventByte(EventContext(), 0x7bd) = 0;
        EventCall_0804C834(EventWord(0x03000e30, 4), 64);
        EventByte(0x0201f463, 0) = 0;
        EventCall_080318E8();
        EventCall_08035844(0);
        EventByte(EventWord(0x03002720, 12), 1) = 4;
        EventByte(EventNode(), 0) &= ~32;
        EventByte(EventNode(), 0) &= ~64;
        EventByte(EventNode(), 25) = 240;
        EventCall_0804C4D4(EventWord(0x03000e30, 4), 1, 0, 4,
                           24, 0, 0, 0x0895030c, 0x089511f8, 64);
        EventByte(EventNode(), 24) = 240;
        EventCall_0804C4D4(EventWord(0x03000e30, 4), 2, 0, 212,
                           24, 0, 0, 0x0895030c, 0x089511f8, 70);
        EventCall_08038324();
        EventByte(EventContext(), 0x7b8) |= 1;
        EventByte(EventContext(), 0x7bb) = (EventByte(0x02000000, 0x2e54) & 31) - 1;
        EventCall_08045390(0);
        for (row = 0; row < 5; ++row) {
            index = row + 1;
            EventByte(EventContext() + 52 * index, 0x7b8) |= 4;
            EventByte(EventContext() + 52 * index, 0x7b8) &= ~1;
            source_record = 0x02000000 + 6 * row + 0x2e34;
            selected = EventByte(source_record, 0) & 7;
            if (selected == 0 || !(EventByte(source_record, 2) & 16) ||
                (EventByte(source_record, 2) & 32) ||
                (EventByte(source_record, 1) & 128)) continue;
            EventByte(EventContext() + 52 * selected, 0x7b8) |= 1;
            EventByte(EventContext() + 52 * selected, 0x7b8) &= ~2;
            EventByte(EventContext() + 52 * selected, 0x7e9) &= 0xf0;
            EventByte(EventContext() + 52 * selected, 0x7e9) =
                (EventByte(EventContext() + 52 * selected, 0x7e9) & 15) | 16;
            EventByte(EventContext() + 52 * selected, 0x7bb) =
                (EventByte(source_record, 2) & 31) - 1;
            value = (((EventByte(source_record, 0) >> 4) & 3) + 1) << 3;
            record = EventContext() + 52 * selected;
            EventByte(record, 0x7b8) = (EventByte(record, 0x7b8) & ~56) | value;
            packed = EventByte(source_record, 0) >> 6;
            packed |= (EventByte(source_record, 1) & 3) << 2;
            record = EventContext() + 52 * selected;
            EventHalf(record, 0x7b8) = (EventHalf(record, 0x7b8) & 0xfc3f) | (packed << 6);
            EventCall_080376F4(selected, 0);
        }
        EventCall_08035C48();
        EventCall_08035D00(1);
        EventCall_08035E04();
        EventCall_08006ADC(0x03002720, 2, 0x08034e89);
        EventCall_08006ADC(0x03002720, 3, 0x0804c045);
        *state = 1;
        goto common_tail;
state_1:
        context = EventContext();
        node = EventWord(context, 4);
        mode = EventByte(node, 169);
        value = EventByte(node, 172);
        derived_selection = 0;
        if (value != 0 || EventHalf(node, 164) != 0 || mode == 2 ||
            EventByte(context, 132) != 0) {
            EventByte(node, 0) &= ~32;
            EventByte(EventNode(), 0) &= ~64;
            EventByte(0x030009e0, 230) = (EventByte(0x030009e0, 230) & 0xf8) | 6;
            EventByte(0x030009e0, 154) = (EventByte(0x030009e0, 154) & 0xf8) | 6;
        } else {
            if (EventCall_08044158(mode > 1) == 0) {
                EventHalf(EventNode(), 32) = 0;
                EventCall_08044038();
                EventHalf(EventContext(), 158) = 8;
                EventResumeState = 5;
                EventContinuation = 65;
                *state = 44;
                if ((u16)EventCall_081417E8() != 12) EventCall_081416DC(12);
                goto common_tail;
            }
            derived_selection = 1;
        }
        EventHalf(EventNode(), 164) = 0;
        EventCall_08044038();
        EventByte(EventNode(), 0) |= 2;
        node = EventNode();
        if (derived_selection) {
            value = (EventByte(node, 102) & 7) << 2;
            EventByte(node, 0) = (EventByte(node, 0) & ~28) | value;
        } else {
            EventByte(node, 0) &= ~28;
        }
        EventCall_08037428();
        EventCall_08038B58();
        EventByte(EventContext(), 0xf3e) = 30;
        EventHalf(EventContext(), 158) = 8;
        EventResumeState = 47;
        EventContinuation = 47;
        *state = 43;
        goto common_tail;
state_2:
state_3:
        *state = EventContinuation;
        goto common_tail;
state_5:
        context = EventContext();
        value = EventByte(context, 128);
        if (value != 0) {
            EventByte(EventWord(context, 4), 0) &= ~1;
            context = EventContext();
            EventHalf(context, 158) = 0;
            EventResumeState = 254;
            EventRequestedState = EventByte(context, 128);
            EventContinuation = 254;
            *state = 45;
            goto common_tail;
        }
        node = EventWord(context, 4);
        value = EventByte(node, 142);
        if (value & 64) {
            EventHalf(0x03000000, 0) = 0;
            EventHalf(0x03000000, 2) = 0;
            EventCall_08035844(0);
            EventByte(EventContext(), 0xf3e) = 30;
            *state = 49;
            goto common_tail;
        }
        if (value & 128) {
            EventHalf(0x03000000, 0) = 0;
            EventHalf(0x03000000, 2) = 0;
            EventCall_08035844(0);
            EventByte(EventContext(), 0xf3e) = 30;
            *state = 51;
            goto common_tail;
        }
        if (!(EventByte(node, 0) & 1)) goto common_tail;
        value = EventByte(node, 140);
        if (value != 0) {
            EventByte(node, 0) &= ~32;
            EventByte(EventNode(), 0) &= ~64;
            EventByte(0x030009e0, 230) = (EventByte(0x030009e0, 230) & 0xf8) | 6;
            EventByte(0x030009e0, 154) = (EventByte(0x030009e0, 154) & 0xf8) | 6;
            EventCall_08035844(0);
            EventByte(EventContext(), 0xa52) = 0;
            EventCall_080359E4(1, 19);
            *state = 7;
            goto common_tail;
        }
        if (EventByte(node, 139) != 0) {
            EventByte(node, 0) &= ~32;
            EventByte(EventNode(), 0) &= ~64;
            EventByte(0x030009e0, 230) = (EventByte(0x030009e0, 230) & 0xf8) | 6;
            EventByte(0x030009e0, 154) = (EventByte(0x030009e0, 154) & 0xf8) | 6;
            EventByte(EventContext(), 0x910) = 0;
            EventByte(EventNode(), 0) &= ~2;
            EventCall_0804413C();
            EventCall_08035844(0);
            *state = 13;
            goto common_tail;
        }
        if (EventByte(context, 0xf3d) != 0) {
            EventByte(context, 0xf3d) = 0;
            EventCall_08031658();
            context = EventContext();
            node = EventWord(context, 4);
            value = EventByte(node, 26);
            if (value != 0 && EventByte(context, 0x7bb) == value - 1 &&
                EventByte(node, 27) != 0) {
                EventByte(node, 28) = value;
                node = EventNode();
                EventByte(node, 29) = EventByte(node, 27);
                EventByte(EventNode(), 142) |= 8;
                EventCall_080359E4(0, 3);
                goto common_tail;
            }
        }
        context = EventContext();
        if (EventByte(context, 0xf3e) == 0) {
            if (EventHalf(0x03000000, 0) & 2) goto update_selection_visibility;
        } else {
            EventHalf(0x03000000, 4) = 0;
            EventHalf(0x03000000, 2) = 0;
            EventHalf(0x03000000, 0) = 0;
        }
        value = EventHalf(0x03000000, 2);
        if (value == 1) {
            EventCall_08031658();
            context = EventContext();
            node = EventWord(context, 4);
            if (EventByte(node, 26) == 0) {
                EventCall_08141540(109);
                EventByte(EventNode(), 0) |= 2;
                EventByte(EventNode(), 0) &= ~28;
                EventCall_08037428();
                EventCall_08038B58();
                EventContinuation = *state;
                *state = 54;
                goto update_selection_visibility;
            }
            EventByte(0x02000000, 0x3c2b) = 0;
            node = EventWord(context, 4);
            value = EventByte(node, 26);
            if (EventByte(context, 0x7bb) == value - 1) {
                if (EventByte(node, 27) != 0) {
                    EventByte(node, 28) = value;
                    node = EventNode();
                    EventByte(node, 29) = EventByte(node, 27);
                    EventByte(EventNode(), 142) &= ~8;
                    EventCall_080359E4(0, 3);
                } else {
                    EventCall_08141540(106);
                }
                goto update_selection_visibility;
            }
            /* D1A18 stores this one-byte OUT before every nonzero return. */
            selected = EventCall_080D1A18((u32)&lookup_kind);
            if (selected == 0) {
                EventCall_08141540(103);
                EventByte(EventNode(), 0) &= ~32;
                EventByte(EventNode(), 0) &= ~64;
                EventByte(EventNode(), 0) |= 2;
                EventByte(EventNode(), 0) &= ~28;
                EventByte(EventContext(), 157) = selected;
                node = EventNode();
                EventByte(node, 142) = (EventByte(node, 142) & 0xf8) | 2;
                *state = 46;
                goto common_tail;
            }
            EventCall_08141540(100);
            EventByte(EventNode(), 170) = 0;
            if (lookup_kind == 1) {
                EventCall_08035844(0);
                EventByte(EventNode(), 169) = lookup_kind;
                context = EventContext();
                EventHalf(EventWord(context, 4), 32) = selected;
                EventHalf(EventWord(context, 4), 34) = 0xffff;
                EventHalf(EventWord(context, 4), 164) = 211;
                EventByte(context, 0x7e9) &= 0xf0;
                EventByte(EventContext(), 128) = 24;
                EventByte(EventNode(), 0) |= 2;
                EventByte(EventNode(), 0) &= ~28;
                EventCall_08037428();
                EventCall_08038B58();
                EventContinuation = 5;
                *state = 53;
                goto common_tail;
            }
            EventCounter = 180;
            EventCall_08035844(0);
            EventByte(EventNode(), 169) = lookup_kind;
            context = EventContext();
            EventHalf(EventWord(context, 4), 32) = selected;
            EventHalf(0x02000000, 0x3c28) = selected;
            node = EventWord(context, 4);
            index = EventHalf(node, 32);
            EventHalf(node, 164) = EventByte(0x0855ae4c + 70 * index, 69);
            EventHalf(EventWord(context, 4), 34) = 0xffff;
            EventByte(EventWord(context, 4), 0) |= 2;
            EventByte(EventNode(), 0) &= ~28;
            EventCall_08037428();
            EventCall_08038B58();
            node = EventNode();
            EventHalf(node, 0) &= 0xfe7f;
            EventContinuation = 57;
            *state = 55;
            goto common_tail;
        }
        if (value == 8) {
            EventCall_08031658();
            EventCall_08035844(0);
            EventCall_080359E4(0, 1);
        } else if (value == 256) {
            EventCall_08031658();
            node = EventNode();
            if (EventByte(node, 0) & 32) {
                value = EventByte(node, 26);
                if (value == 0) goto clear_selection_visibility;
                EventByte(node, 28) = value;
                node = EventNode();
                EventByte(node, 29) = EventByte(node, 27);
                EventCall_08035844(0);
                EventCall_080359E4(0, 4);
            }
        } else if (value == 4) {
            node = EventNode();
            if (EventByte(node, 27) != 0) {
                EventByte(node, 0) &= ~32;
                EventByte(EventNode(), 0) &= ~64;
                EventCall_08035844(0);
                EventByte(EventContext(), 0x4b5) = EventByte(0x030027a4, 0);
                EventCall_08031708(63);
                index = EventByte(EventNode(), 27);
                EventCall_08019A8C(0x02003cb0, EventHalf(0x0839191c + 2 * index, 0),
                                   0x03000990, 0x030008b0);
                *state = 62;
            }
        } else if (value == 512) {
            EventCall_08031674();
            EventCall_08035844(0);
            EventCall_080359E4(0, 5);
        }
        goto update_selection_visibility;
state_7:
        context = EventContext();
        if (EventByte(context, 0xa52) != 3) goto common_tail;
        value = (EventByte(EventWord(context, 4), 140) - 1) & 127;
        EventCall_0803591C(1, value);
        *state = 8;
        goto common_tail;
state_8:
        context = EventContext();
        node = EventWord(context, 4);
        if (EventByte(context, 0xa52) != 255) {
            EventByte(node, 18) = EventByte(node, 26) != 0 ? 2 : 1;
            goto refresh_then_tail;
        }
        if (EventByte(node, 26) == 0) goto refresh_then_tail;
        value = EventByte(node, 27);
        if (value != 0) {
            EventCall_08141540(106);
            EventByte(EventContext(), 0xa52) = 1;
            EventCall_080359E4(1, 19);
            *state = 7;
            goto common_tail;
        }
        EventCall_08141520(166);
        context = EventContext();
        node = EventWord(context, 4);
        index = (EventByte(node, 140) - 1) & 127;
        EventByte(EventWord(context, 0) + 12 * index, 179) = EventByte(node, 26);
        context = EventContext();
        index = (EventByte(EventWord(context, 4), 140) - 1) & 127;
        EventByte(EventWord(context, 0) + 12 * index, 177) = 1;
        context = EventContext();
        index = (EventByte(EventWord(context, 4), 140) - 1) & 127;
        EventByte(EventWord(context, 0) + 12 * index, 178) = value;
        EventByte(EventNode(), 18) = value;
        index = (EventByte(EventNode(), 140) - 1) & 127;
        EventCall_0803A958(index, 2);
        node = EventNode();
        EventByte(node, 27) = (EventByte(node, 140) - 1) & 127;
        EventByte(EventNode(), 140) = value;
        EventCall_08035844(0);
        EventByte(EventContext(), 0x684) = value;
        *state = 9;
        goto common_tail;
state_9:
        EventByte(EventContext(), 0x685) = 1;
        EventByte(EventContext(), 0x687) = 70;
        EventByte(EventContext(), 0x688) = 0;
        context = EventContext();
        EventByte(context, 0x686) = EventByte(EventWord(context, 4), 27);
        EventCall_0800543C(0x02003cb0, 0x083aec28);
        EventCall_0814186C(0x02003cb0, 0x060124c0, 1248);
        EventCall_08036CA8();
        *state = 10;
        goto common_tail;
state_10:
        value = EventByte(EventContext(), 0x685);
        if (value != 0) goto common_tail;
        EventCall_0804C7A0(EventWord(0x03000e30, 4), 3);
        EventByte(EventContext(), 0x684) = value;
        *state = 18;
        goto common_tail;
state_11:
state_12:
        selected = *state;
        EventCall_08141520(166);
        EventByte(0x02000000, 0x2e58) |= selected == 11 ? 2 : 1;
        if (selected == 11) {
            EventCall_08038B2C();
            EventCall_08030044(0, 27, 1);
        } else {
            EventCall_08038B00();
            EventCall_08030044(29, 8, 1);
        }
        EventByte(EventNode(), 18) = 0;
        value = (EventByte(EventNode(), 140) - 1) & 127;
        EventCall_0803A958(value, 2);
        node = EventNode();
        EventByte(node, 27) = (EventByte(node, 140) - 1) & 127;
        EventByte(EventNode(), 140) = 0;
        EventCall_08035844(0);
        EventByte(EventContext(), 0x684) = 0;
        *state = 9;
        goto common_tail;
state_18:
        value = (u8)EventCall_080376AC(EventByte(EventContext(), 0x684));
        if (value == 0) {
            *state = 20;
            goto common_tail;
        }
        EventCall_08141520(163);
        EventByte(EventContext(), 0x684) = value;
        EventByte(EventContext(), 0x686) = value - 1;
        EventByte(EventContext(), 0x685) = 2;
        EventByte(EventContext(), 0x687) = 30;
        *state = 19;
        goto common_tail;
state_19:
        if (EventByte(EventContext(), 0x685) == 0) *state = 18;
        goto common_tail;
state_20:
        EventByte(EventContext(), 0x674) = 0;
        context = EventContext();
        EventHalf(EventWord(context, 4), 20) = 0;
        EventHalf(EventWord(context, 4), 22) = 240;
        EventByte(EventWord(context, 4), 19) &= ~1;
        EventByte(EventNode(), 19) &= ~2;
        EventCall_08035844(0);
        EventByte(EventContext(), 0x987) = 78;
        node = EventNode();
        if (!(EventByte(node, 142) & 32)) {
            *state = EventContinuation;
            goto common_tail;
        }
        EventByte(node, 0) |= 32;
        EventByte(EventNode(), 0) |= 64;
        EventByte(0x030009e0, 230) = (EventByte(0x030009e0, 230) & 0xf8) | 5;
        EventByte(0x030009e0, 154) = (EventByte(0x030009e0, 154) & 0xf8) | 5;
        *state = 5;
        EventCall_080358B0(1);
        goto common_tail;
state_46:
        context = EventContext();
        prior = EventByte(context, 157);
        EventByte(context, 157) = prior + 1;
        if (prior <= 30) goto common_tail;
        EventByte(EventNode(), 0) &= ~1;
        EventByte(EventContext(), 0x674) = 0;
        EventByte(EventContext(), 0xf3f) = 0;
        context = EventContext();
        EventByte(context, 0x7bd) = EventByte(EventWord(context, 4), 26) - 1;
        EventCall_08006ADC(0x03002720, 1, 0x080447b5);
        EventContinuation = 5;
        *state = 47;
        goto common_tail;
state_49:
        EventCall_080359E4(0, 9);
        *state = 50;
        goto common_tail;
state_50:
        if (EventByte(EventContext(), 0x987) == 255) {
            EventByte(EventNode(), 142) &= ~64;
            EventByte(EventNode(), 0) |= 32;
            EventByte(EventNode(), 0) |= 64;
            EventByte(0x030009e0, 230) = (EventByte(0x030009e0, 230) & 0xf8) | 5;
            EventByte(0x030009e0, 154) = (EventByte(0x030009e0, 154) & 0xf8) | 5;
            EventCall_080358B0(1);
            EventByte(EventContext(), 0xf3e) = 30;
            *state = 5;
        }
        EventCall_08038B58();
        goto common_tail;
state_51:
        EventCall_08035844(0);
        context = EventContext();
        node = EventWord(context, 4);
        value = EventByte(node, 143);
        if (value & 1) {
            EventByte(node, 143) = value & ~1;
            EventByte(EventNode(), 142) &= 127;
            EventCall_08031708(128);
            EventCall_0801174C(0x02003cb0, 1, 35, 0x03000990,
                               0x030008b0, 2, 6, 24, 4, 0x30d);
            EventCall_08013428((u32)-288);
            *state = 69;
        } else {
            EventCall_08008818(EventWord(context, 0xc08), 0x03000990,
                               0x030008b0, 193, (u32)-288);
            *state = 52;
        }
        goto common_tail;
state_52:
        if ((u8)EventCall_08008880() == 0) goto common_tail;
        EventByte(EventNode(), 142) &= 127;
        EventByte(EventNode(), 0) |= 32;
        EventByte(EventNode(), 0) |= 64;
        EventByte(0x030009e0, 230) = (EventByte(0x030009e0, 230) & 0xf8) | 5;
        EventByte(0x030009e0, 154) = (EventByte(0x030009e0, 154) & 0xf8) | 5;
        EventCall_080358B0(1);
        EventCall_080314C8(1);
        EventCall_08009920((EventByte(0x02000000, 0x2fc0) >> 1) & 3);
        EventByte(EventContext(), 0xf3e) = 30;
        *state = 5;
        goto common_tail;
state_13:
        context = EventContext();
        index = EventByte(context, 0x910);
        value = EventByte(EventWord(context, 4), 108 + index);
        if (index <= 30 && value != 0) {
            EventCall_08141570(1, 163);
            selected = value & 127;
            index = (u8)(EventCall_08036330(selected) - 1);
            packed = EventCall_08035A20(index);
            EventHalf(EventNode(), 6) = packed + 6;
            packed = EventCall_08035A44(index);
            context = EventContext();
            EventHalf(EventWord(context, 4), 8) = packed + 4;
            EventByte(context, 0x686) = selected - 1;
            EventByte(EventContext(), 0x687) = 120;
            EventByte(EventContext(), 0x688) = 0;
            EventByte(EventContext(), 0x685) = 2;
            EventContinuation = (s8)value < 0 ? 16 : 14;
            *state = 53;
            goto refresh_then_tail;
        }
        EventByte(EventNode(), 139) = 0;
        EventByte(EventNode(), 0) |= 2;
        EventByte(EventNode(), 0) &= ~28;
        EventByte(EventNode(), 0) |= 32;
        EventByte(EventNode(), 0) |= 64;
        EventByte(0x030009e0, 230) = (EventByte(0x030009e0, 230) & 0xf8) | 5;
        EventByte(0x030009e0, 154) = (EventByte(0x030009e0, 154) & 0xf8) | 5;
        EventContinuation = 47;
        *state = 53;
        goto refresh_then_tail;
state_21:
        EventCall_080C9574(75, 0);
        EventByte(EventNode(), 143) &= ~1;
        EventByte(EventNode(), 142) &= 127;
        EventCall_08031708(128);
        EventCall_0801174C(0x02003cb0, 1, 41, 0x03000990,
                           0x030008b0, 2, 6, 24, 4, 0x30d);
        EventCall_08013428((u32)-288);
        *state = 22;
        goto common_tail;
state_23:
        EventCall_080358B0(1);
        EventByte(EventNode(), 0) &= ~2;
        EventByte(EventContext(), 128) = 25;
        *state = 5;
        goto common_tail;
state_40:
state_41:
        mode = *state;
        context = EventContext();
        value = EventByte(context, 0x987);
        if (value == 80) {
            EventByte(context, 128) = 23;
            *state = 5;
            goto common_tail;
        }
        if (value == 77) {
            node = EventWord(context, 4);
            if (EventByte(node, 140) == 0) goto common_tail;
            EventByte(node, 0) &= ~32;
            EventByte(EventNode(), 0) &= ~64;
            EventByte(0x030009e0, 230) = (EventByte(0x030009e0, 230) & 0xf8) | 6;
            EventByte(0x030009e0, 154) = (EventByte(0x030009e0, 154) & 0xf8) | 6;
            EventByte(EventNode(), 0) &= ~2;
            EventCall_08035844(0);
            EventByte(EventContext(), 0xa52) = 0;
            value = EventByte(EventNode(), 140);
            if (value == 1 || value == 30) {
                index = value == 1 ? 27 : 8;
                packed = EventCall_08035A20(index);
                EventHalf(EventNode(), 6) = packed + 6;
                packed = EventCall_08035A44(index);
                EventHalf(EventNode(), 8) = packed + 4;
                EventContinuation = value == 1 ? 11 : 12;
                *state = 53;
            } else {
                EventCall_080359E4(1, 19);
                EventContinuation = mode;
                *state = 7;
            }
            goto common_tail;
        }
        if (value != 255) goto common_tail;
        if (EventCall_08044158(0) != 0) {
            *state = 47;
            goto common_tail;
        }
        EventByte(EventNode(), 0) &= ~2;
        EventContinuation = 5;
        *state = 48;
        goto common_tail;
state_14:
state_16:
        value = *state == 14 ? 10 : 11;
        EventByte(EventContext(), 0x986) = 0;
        EventCall_080359E4(0, value);
        EventContinuation = 13;
        *state = 15;
        goto common_tail;
state_15:
        context = EventContext();
        if (EventByte(context, 0x987) != 255) goto common_tail;
        EventByte(context, 0x910) = EventByte(context, 0x910) + 1;
        *state = EventContinuation;
        goto common_tail;
state_24:
state_27:
        mode = *state;
        context = EventContext();
        prior = EventByte(context, 0x7b4);
        EventByte(context, 0x7b4) = prior + 1;
        if (prior <= (mode == 24 ? 60 : 50)) goto animate_pending_record;
        context = EventContext();
        source_record = EventWord(context, 0) + 548;
        selected = EventByte(EventWord(context, 4), 102);
        record = source_record + 6 * selected - 6;
        if (mode == 24) {
            EventCall_080D2E6C(record);
            EventCall_0804409C();
            context = EventContext();
            selected = EventByte(EventWord(context, 4), 102);
            EventByte(context + 52 * selected, 0x7e9) &= 0xf0;
            context = EventContext();
            selected = EventByte(EventWord(context, 4), 102);
            EventByte(context + 52 * selected, 0x7b9) &= ~4;
        } else {
            value = EventByte(record, 4) | ((EventByte(record, 5) & 1) << 8);
            if (value != 0) {
                packed = EventByte(0x0855ae4c + 70 * value, 69);
                derived_selection = 1;
                if (packed != 0) {
                    packed = EventByte(0x08563a70 + 12 * packed, 6);
                    if (packed != 0)
                        derived_selection = ((EventByte(0x08564670 + 27 * packed, 13) >> 2) & 3) != 2;
                }
                selected = EventByte(EventNode(), 102);
                record = source_record + 6 * selected - 6;
                if (derived_selection) {
                    value = EventByte(record, 4) | ((EventByte(record, 5) & 1) << 8);
                    value = EventCall_080D2DE0(value);
                    EventCall_080D1E70(value, 0);
                } else {
                    EventCall_080D2EB4(record, 0);
                }
            }
            selected = EventByte(EventNode(), 102);
            EventCall_080D0F74(source_record + 6 * selected - 6);
        }
        EventByte(EventNode(), 103) = 0;
        EventByte(EventNode(), 142) &= 0xf8;
        if (mode == 27) {
            fill = 0;
            context = EventContext();
            selected = EventByte(EventWord(context, 4), 102);
            EventCall_0814186C((u32)&fill, context + 52 * selected + 0x7b8, 0x0100001a);
            EventCall_0804409C();
        }
        value = EventCall_08044158(0);
        if (value != 0) {
            EventByte(EventNode(), 0) |= 2;
            node = EventNode();
            packed = (EventByte(node, 102) & 7) << 2;
            EventByte(node, 0) = (EventByte(node, 0) & ~28) | packed;
            EventCall_08037428();
            EventCall_08038B58();
            EventContinuation = 47;
            *state = 53;
            goto common_tail;
        }
        EventByte(EventNode(), 0) |= 2;
        EventByte(EventNode(), 0) &= ~28;
        EventCall_08037428();
        EventCall_08038B58();
        if (EventByte(EventWord(0x03002720, 12), 1) != 4) {
            *state = 47;
            goto common_tail;
        }
        if (mode == 27) {
            EventContinuation = 47;
            *state = 53;
            goto common_tail;
        }
        EventByte(0x030009e0, 154) = (EventByte(0x030009e0, 154) & 0xf8) | 5;
        EventByte(0x030009e0, 230) = (EventByte(0x030009e0, 230) & 0xf8) | 5;
        context = EventContext();
        selected = EventByte(EventWord(context, 4), 102);
        record = source_record + 6 * selected - 6;
        value = EventByte(record, 4) | ((EventByte(record, 5) & 1) << 8);
        EventByte(context, 0xf3d) = value == 0;
        EventResumeState = 5;
        EventContinuation = 48;
        *state = 54;
        goto common_tail;
state_30:
        EventCounter = 0;
        context = EventContext();
        selected = EventByte(EventWord(context, 4), 170);
        if (selected != 0) {
            EventHalf(context, 0x7e2) += 8;
            selected = EventByte(EventWord(context, 4), 170);
            EventHalf(context + 52 * selected, 0x7e2) -= 8;
            selected = EventByte(EventWord(context, 4), 170);
            EventByte(context + 52 * selected, 0x7e9) =
                (EventByte(context + 52 * selected, 0x7e9) & 0xf0) | 7;
            EventByte(EventContext(), 0x7e9) =
                (EventByte(EventContext(), 0x7e9) & 0xf0) | 1;
        } else {
            EventByte(context, 0x7e9) &= 0xf0;
        }
        *state = 31;
        goto common_tail;
state_31:
        EventCall_081443FC((u32)motion_offsets, 0x08149998, 10);
        prior = EventCounter;
        EventCounter = prior + 1;
        if (prior > 120) {
            EventCounter = 0;
            *state = EventResumeState;
            goto common_tail;
        }
        goto move_paired_records;
state_32:
        if (!(EventHalf(0x03000000, 2) & 1)) {
            prior = EventCounter;
            EventCounter = prior + 1;
            if (prior <= 60) goto common_tail;
        }
        EventHalf(0x02000000, 0x3c28) = 0;
        goto start_selected_definition;
state_33:
        selected = EventByte(EventNode(), 170);
        if (selected != 0) {
            record = 0x02000000 + 6 * (selected - 1);
            value = EventByte(record, 0x2e38);
            value |= (EventByte(record, 0x2e39) & 1) << 8;
            EventHalf(0x02000000, 0x3c28) = value;
        } else {
            EventHalf(0x02000000, 0x3c28) = 0;
        }
        goto start_selected_definition;
state_34:
        EventByte(EventNode(), 102) = 0;
        selected = EventByte(EventNode(), 170);
        if (selected != 0) {
            record = 0x02000000 + 6 * (selected - 1);
            value = EventByte(record, 0x2e38);
            value |= (EventByte(record, 0x2e39) & 1) << 8;
            EventHalf(0x02000000, 0x3c28) = value;
        }
        context = EventContext();
        EventByte(0x02000000, 0x3c2a) = EventHalf(EventWord(context, 4), 164);
        node = EventWord(context, 4);
        EventHalf(node, 32) = EventHalf(node, 164);
        EventHalf(EventWord(context, 4), 34) = 0xffff;
        goto launch_selected_definition;
state_35:
        EventByte(EventNode(), 169) = 4;
        EventCounter = 0;
        EventByte(EventNode(), 174) = 0;
        node = EventNode();
        EventHalf(node, 0) = (EventHalf(node, 0) & 0xfe7f) | 128;
        EventCall_081416DC(10);
        context = EventContext();
        node = EventWord(context, 4);
        EventHalf(node, 164) = EventHalf(node, 166);
        EventHalf(EventWord(context, 4), 166) = 0;
        EventResumeState = 33;
        *state = 30;
        goto common_tail;
state_36:
        EventCall_081443FC((u32)motion_offsets, 0x081499a2, 10);
        prior = EventCounter + 1;
        EventCounter = prior;
        counter = (u8)prior;
        if (counter == 1) {
            context = EventContext();
            EventHalf(context, 0x7e2) += 8;
            EventByte(context, 0x7e9) = (EventByte(context, 0x7e9) & 0xf0) | 1;
            context = EventContext();
            selected = EventByte(EventWord(context, 4), 170);
            EventHalf(context + 52 * selected, 0x7e2) -= 8;
            selected = EventByte(EventWord(context, 4), 170);
            EventByte(context + 52 * selected, 0x7e9) =
                (EventByte(context + 52 * selected, 0x7e9) & 0xf0) | 7;
            goto common_tail;
        }
        /* This arm intentionally advances the byte twice on ordinary calls. */
        EventCounter = prior + 1;
        if (counter > 60) {
            EventCounter = 0;
            *state = 37;
            goto common_tail;
        }
        goto move_paired_records;
state_37:
        EventByte(EventNode(), 0) &= ~32;
        EventByte(EventNode(), 0) &= ~64;
        EventByte(0x030009e0, 230) = (EventByte(0x030009e0, 230) & 0xf8) | 6;
        EventCall_08035844(0);
        EventCall_080359E4(0, 7);
        *state = 38;
        goto common_tail;
state_38:
        context = EventContext();
        if (EventByte(context, 0x987) != 255) goto common_tail;
        node = EventWord(context, 4);
        value = EventByte(node, 169);
        if (value == 6 || value == 7) {
            EventByte(node, 174) = value;
        } else if (value == 4 || value == 5) {
            EventByte(node, 174) = 0;
            node = EventNode();
            EventHalf(node, 0) = (EventHalf(node, 0) & 0xfe7f) | 128;
            EventCall_081416DC(10);
            EventCounter = 0;
            EventByte(EventContext(), 0x7e9) = (EventByte(EventContext(), 0x7e9) & 0xf0) | 1;
            context = EventContext();
            selected = EventByte(EventWord(context, 4), 170);
            EventByte(context + 52 * selected, 0x7e9) =
                (EventByte(context + 52 * selected, 0x7e9) & 0xf0) | 7;
            context = EventContext();
            node = EventWord(context, 4);
            EventHalf(node, 164) = EventHalf(node, 166);
            EventHalf(EventWord(context, 4), 166) = 0;
            EventResumeState = 33;
            *state = 31;
            goto common_tail;
        }
        *state = 47;
        goto common_tail;
state_47:
        context = EventContext();
        node = EventWord(context, 4);
        if (EventByte(node, 1) & 2) {
            *state = 21;
            goto common_tail;
        }
        menu_active = EventByte(EventWord(0x03002720, 12), 1) == 4;
        if (!menu_active) {
            if ((EventHalf(0x03000000, 0) & 2) && !(EventByte(node, 142) & 16)) {
                EventByte(node, 142) |= 16;
                EventCall_08141540(104);
            }
            context = EventContext();
            node = EventWord(context, 4);
        }
        if (EventHalf(node, 164) != 0) {
            EventCall_0804413C();
            EventByte(EventWord(0x03002720, 12), 1) = 4;
            EventByte(EventNode(), 0) |= 2;
            EventByte(EventNode(), 0) &= ~28;
            EventCall_08037428();
            EventCall_08038B58();
            EventCounter = 0;
            context = EventContext();
            node = EventWord(context, 4);
            index = EventHalf(node, 164);
            EventByte(node, 168) = EventByte(0x08563a70 + 12 * index, 6);
            context = EventContext();
            node = EventWord(context, 4);
            record = 0x08564670 + 27 * EventByte(node, 168);
            if ((EventByte(record, 1) & 1) && EventHalf(node, 166) == 0) {
                EventHalf(node, 166) = EventHalf(node, 164);
                EventHalf(EventWord(context, 4), 164) = 0;
                value = (EventByte(record, 3) >> 5) | ((EventByte(record, 4) & 15) << 3);
                EventContinuation = value != 0 ? 36 : 35;
                *state = 53;
                goto common_tail;
            }
            context = EventContext();
            node = EventWord(context, 4);
            value = EventByte(node, 169);
            if (value == 1) {
                EventContinuation = 32;
                *state = 53;
                goto common_tail;
            }
            if (value == 2) {
                EventCounter = 180;
                EventCall_08035844(0);
                node = EventNode();
                EventHalf(node, 0) = (EventHalf(node, 0) & 0xfe7f) | 0x100;
                EventCall_081416DC(10);
                EventResumeState = 34;
            } else {
                EventHalf(node, 166) = 0;
                node = EventWord(context, 4);
                EventHalf(node, 0) = (EventHalf(node, 0) & 0xfe7f) | 128;
                EventCall_081416DC(10);
                EventResumeState = 32;
            }
            EventContinuation = 30;
            *state = 53;
            goto common_tail;
        }
        if (EventByte(node, 174) != 0 || (menu_active && EventByte(node, 173) != 0)) {
            derived_selection = 40;
            goto start_submenu;
        }
        if (EventByte(node, 172) != 0) {
            derived_selection = 41;
            goto start_submenu;
        }
        pending_kind = EventByte(node, 103);
        if (pending_kind == 1) {
            for (row = 1; row <= 5; ++row) {
                context = EventContext();
                record = context + 52 * row;
                if (EventByte(record, 0x7b8) & 1) EventByte(record, 0x7b9) &= ~32;
            }
            goto emit_pending_record;
        }
        if (pending_kind == 2) {
            selected = EventByte(node, 102);
            if (!(EventByte(context + 52 * selected, 0x7b8) & 1)) {
                EventByte(context, 0x7b4) = 100;
                *state = 27;
                goto common_tail;
            }
            goto emit_pending_record;
        }
        if (EventByte(node, 139) != 0) {
            EventByte(node, 0) &= ~32;
            EventByte(EventNode(), 0) &= ~64;
            EventByte(0x030009e0, 230) = (EventByte(0x030009e0, 230) & 0xf8) | 6;
            EventByte(0x030009e0, 154) = (EventByte(0x030009e0, 154) & 0xf8) | 6;
            EventByte(EventContext(), 0x910) = 0;
            EventByte(EventNode(), 0) &= ~2;
            EventCall_0804413C();
            EventCall_08035844(0);
            *state = 13;
            if (!menu_active) goto common_tail;
        } else if (!menu_active) {
            goto refresh_then_tail;
        }
        /* The active-menu path deliberately continues after writing state13. */
        context = EventContext();
        if (EventByte(EventWord(context, 4), 170) == 0) EventByte(context, 0xf3d) = 1;
        EventByte(EventNode(), 0) &= ~2;
        EventContinuation = 5;
        *state = 48;
        goto common_tail;
state_48:
        if (EventByte(EventContext(), 0x987) != 77 &&
            (u16)EventCall_081417E8() != 12) EventCall_081416DC(12);
        EventByte(EventNode(), 0) |= 32;
        EventByte(EventNode(), 0) |= 64;
        EventCall_080358B0(1);
        *state = EventContinuation;
        goto common_tail;
state_43:
        context = EventContext();
        counter = (u16)(EventHalf(context, 158) - 1);
        EventHalf(context, 158) = counter;
        if (counter == 0) {
            EventCall_0814186C(context + 160, 0x03003860, 256);
            goto resume_continuation;
        }
        goto update_transition_counter;
state_44:
        context = EventContext();
        counter = (u16)(EventHalf(context, 158) - 1);
        EventHalf(context, 158) = counter;
        if (counter != 0) goto update_transition_counter;
        EventCall_080358B0(1);
        EventByte(EventContext(), 0xf3e) = 30;
        EventCall_0814186C(EventContext() + 160, 0x03003860, 256);
        goto resume_continuation;
state_45:
        context = EventContext();
        counter = (u16)(EventHalf(context, 158) + 1);
        EventHalf(context, 158) = counter;
        if (counter <= 7) goto update_transition_counter;
        fill = 0;
        EventCall_0814186C((u32)&fill, 0x03003860, 0x01000200);
        goto resume_continuation;
state_53:
        if (EventByte(EventNode(), 17) != 0) goto common_tail;
        goto resume_continuation;
state_54:
        node = EventNode();
        if (EventByte(node, 17) != 0) goto common_tail;
        EventByte(node, 0) &= ~2;
        goto resume_continuation;
state_55:
        node = EventNode();
        if (EventByte(node, 17) != 0) goto common_tail;
        EventHalf(node, 0) = (EventHalf(node, 0) & 0xfe7f) | 0x100;
        EventCall_081416DC(10);
        goto resume_continuation;
state_56:
state_57:
        value = EventCounter;
        if (value != 0) EventCounter = value - 1;
        else *state = 34;
        goto common_tail;
state_62:
        EventByte(EventNode(), 0) &= ~32;
        EventByte(EventNode(), 0) &= ~64;
        EventCall_08035844(0);
        *state = 63;
        goto common_tail;
state_63:
        if ((u16)EventCall_08011860() == 0) goto common_tail;
        EventByte(EventNode(), 0) |= 32;
        EventByte(EventNode(), 0) |= 64;
        EventCall_080358B0(1);
        EventCall_08031708(EventByte(EventContext(), 0x4b5));
        EventByte(EventContext(), 0xf3e) = 30;
        *state = 5;
        goto common_tail;
state_65:
        value = (u8)EventCall_080C9540(51);
        if (value != 0) {
            EventByte(EventNode(), 0) |= 64;
            *state = EventResumeState;
            goto common_tail;
        }
        EventCall_08035844(0);
        EventByte(EventNode(), 0) &= ~32;
        EventCall_0801174C(EventWord(0x03002740, 48), 2, 3, 0x03000990,
                           0x030008b0, 2, 2, 24, value, 304);
        EventCall_0801339C(2);
        EventCall_08013428((u32)-288);
        EventCall_08013404(0x080318d1, 0x080318dd);
        *state = 66;
        goto common_tail;
state_66:
        if ((u16)EventCall_08011860() != 0) *state = 67;
        if (EventHalf(0x03000000, 2) & 3) EventCall_08038B58();
        EventCall_08036D44();
        EventCall_0803701C(0);
        goto common_tail;
state_67:
        EventCall_08141540(105);
        EventByte(EventNode(), 0) |= 64;
        EventByte(EventNode(), 0) |= 32;
        EventCall_080358B0(1);
        EventCall_080C9574(51, 1);
        *state = EventResumeState;
        goto common_tail;
state_68:
        EventCall_08031714();
        EventByte(0x03000ed0, 0) = 163;
        EventByte(0x03000ed0, 1) = 93;
        for (;;) EventCall_08003398();
state_22:
state_69:
        mode = *state;
        if ((u16)EventCall_08011860() == 0) goto common_tail;
        EventCall_08013364();
        if ((u8)EventCall_08013380() == 0) {
            *state = mode == 22 ? 23 : 70;
            goto common_tail;
        }
        EventCall_08031714();
        EventByte(EventNode(), 0) |= 32;
        EventByte(EventNode(), 0) |= 64;
        EventByte(0x030009e0, 230) = (EventByte(0x030009e0, 230) & ~7) | 5;
        EventByte(0x030009e0, 154) = (EventByte(0x030009e0, 154) & ~7) | 5;
        EventHalf(0x03000000, 2) = 0;
        EventHalf(0x03000000, 0) = 0;
        EventCall_080358B0(1);
        EventByte(EventContext(), 0xf3e) = 30;
        if (mode == 22) {
            EventByte(EventNode(), 1) &= ~2;
            *state = 47;
        } else {
            *state = 5;
        }
        goto common_tail;
state_70:
        EventCall_08141748(2);
        EventByte(EventNode(), 0) &= ~1;
        EventHalf(EventContext(), 158) = 0;
        EventResumeState = 68;
        EventRequestedState = 68;
        EventContinuation = 68;
        *state = 45;
        goto common_tail;
state_252:
        if (EventByte(EventWord(0x03002720, 12), 2) == 255)
            *state = EventContinuation;
        goto common_tail;
state_254:
        EventCall_08031978();
        EventByte(EventContext(), 129) = EventRequestedState;
        goto common_tail;
state_255:
        EventCall_08031978();
        EventByte(EventContext(), 129) = 253;
        goto common_tail;

animate_pending_record:
    context = EventContext();
    if (EventByte(context, 0x7b4) & 1) {
        selected = EventByte(EventWord(context, 4), 102);
        record = context + 52 * selected;
        value = EventByte(record, 0x7e9);
        EventByte(record, 0x7e9) = (value & 0xf0) | ((value + 1) & 7);
    }
    context = EventContext();
    counter = EventByte(context, 0x7b4);
    if (mode == 24) {
        if ((counter & 3) == 0) {
            selected = EventByte(EventWord(context, 4), 102);
            record = context + 52 * selected;
            value = EventByte(record, 0x7b9);
            EventByte(record, 0x7b9) = (value & ~24) | ((((value >> 3) & 3) ^ 2) << 3);
        }
    } else if (counter <= 15) {
        selected = EventByte(EventWord(context, 4), 102);
        EventByte(context + 52 * selected, 0x7b9) &= ~24;
    } else if (counter <= 30 || (counter & 3) == 0) {
        selected = EventByte(EventWord(context, 4), 102);
        record = context + 52 * selected;
        value = EventByte(record, 0x7b9);
        EventByte(record, 0x7b9) = (value & ~24) | ((((value >> 3) & 3) ^ 1) << 3);
    }
    if (!(EventHalf(0x03000000, 2) & 2)) goto common_tail;
    record = EventWord(0x03002720, 12);
    if (EventByte(record, 1) == 4) goto common_tail;
    EventByte(record, 1) = 4;
    EventByte(EventNode(), 142) &= ~16;
    EventCall_08141540(104);
    goto common_tail;
move_paired_records:
    /* Keep this context snapshot across both arithmetic helpers. */
    context = EventContext();
    index = (u8)EventCall_08142B28(EventCounter, 10);
    EventHalf(context, 0x7e2) += (s8)motion_offsets[index];
    selected = EventByte(EventWord(context, 4), 170);
    record = context + 52 * selected;
    index = (u8)EventCall_08142B28(EventCounter, 10);
    EventHalf(record, 0x7e2) -= (s8)motion_offsets[index];
    goto common_tail;
start_selected_definition:
    EventByte(0x02000000, 0x3c2a) = EventHalf(EventNode(), 164);
launch_selected_definition:
    index = EventHalf(EventNode(), 164);
    EventCall_0800A040(0x08563a70 + 12 * index);
    EventByte(EventContext(), 128) = 24;
    *state = 5;
    goto common_tail;
start_submenu:
    EventCall_0804413C();
    EventByte(EventNode(), 0) &= ~32;
    EventByte(EventNode(), 0) &= ~64;
    EventCall_08035844(0);
    EventCall_080359E4(0, 8);
    *state = derived_selection;
    goto common_tail;
emit_pending_record:
    EventByte(EventNode(), 0) |= 2;
    node = EventNode();
    value = (EventByte(node, 102) & 7) << 2;
    EventByte(node, 0) = (EventByte(node, 0) & ~28) | value;
    context = EventContext();
    selected = EventByte(EventWord(context, 4), 102);
    EventByte(context + 52 * selected, 0x7b9) |= 4;
    context = EventContext();
    selected = EventByte(EventWord(context, 4), 102);
    EventByte(context + 52 * selected, 0x7b9) &= ~24;
    EventCall_08037428();
    EventCall_08038B58();
    EventCall_08141520(pending_kind == 1 ? 157 : 158);
    EventContinuation = pending_kind == 1 ? 24 : 27;
    *state = 53;
    goto common_tail;
update_selection_visibility:
    node = EventNode();
    if (EventByte(node, 26) != 0) {
        EventByte(node, 0) |= 32;
        goto refresh_then_tail;
    }
clear_selection_visibility:
    EventByte(EventNode(), 0) &= ~32;
    goto refresh_then_tail;
refresh_then_tail:
    EventCall_08037428();
    goto common_tail;
update_transition_counter:
    EventCall_0804BDDC(8, (u8)counter);
    goto common_tail;
resume_continuation:
    *state = EventContinuation;
    EventContinuation = EventResumeState;
common_tail:
    EventCall_08038B58();
    node = EventNode();
    EventByte(node, 3) = EventByte(node, 3) + 1;
    EventCall_080365B8();
    EventCall_08036D44();
    EventCall_0803701C(0);
}
